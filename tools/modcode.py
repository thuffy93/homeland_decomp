"""Adds compiled C++ to a .rel of the disc.

The code is compiled with the compiler and the flags of the module's own sources, and
linked here: it becomes one new section of the .rel, in an unused place of its section
table, with relocations for OSLink like any other. The code can use what symbols.txt
names, in its own module and in main.dol. Nothing of the original moves; the new
functions are called by pointing vtable entries at them (redirect) or calls (recall).
"""

import os
import re
import struct
import subprocess
import tempfile

import rel

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
CONFIG = os.path.join(ROOT, "config", "GHEJ91")
SECTIONS = {"text": 1, "ctors": 2, "dtors": 3, "rodata": 4, "data": 5, "bss": 6}
ADDR32, REL24 = 1, 10
KINDS = {ADDR32, 4, 5, 6, REL24}  # R_PPC_ADDR32, ADDR16_LO, _HI, _HA and REL24: the same numbers in both formats
EXECUTABLE = 1
SHF_ALLOC, SHT_NOBITS, SHN_COMMON, SHN_ABS = 2, 8, 0xFFF2, 0xFFF1


def compile_source(source, module):
    """The object file of a C++ source, built like the module's own ones."""
    ninja = open(os.path.join(ROOT, "build.ninja")).read().replace("$\n", " ")
    unit = "GameObject" if module == "server" else "AppearanceCPlayer"  # one with the usual flags
    like = re.search(rf"^build build/GHE[EJ]91/src/{module}/{unit}\.o: mwcc_sjis .*?\n  mw_version = (\S+)\n"
                     r"  cflags = (.*?)\n", ninja, re.M | re.S)
    if not like:
        raise SystemExit("run configure.py and ninja first")
    flags = re.findall(r'"[^"]*"|\S+', like[2])
    prefix = os.path.join(ROOT, flags[flags.index("-prefix") + 1])
    if not os.path.exists(prefix):
        raise SystemExit("run ninja first: the code is compiled with the project's precompiled header")
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, "code.o")
        command = ["build/tools/wibo", "build/tools/sjiswrap.exe", f"build/compilers/{like[1]}/mwcceppc.exe",
                   *(f.strip('"') for f in flags), "-c", os.path.relpath(source, ROOT), "-o", out]
        done = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, errors="replace")
        if done.returncode or not os.path.exists(out):
            raise SystemExit(f"{source} does not compile:\n{done.stdout}{done.stderr}")
        return open(out, "rb").read()


def addresses(module):
    """name: (module id, section, offset) of a module's symbols and main.dol's, for relocations."""
    found, twice = {}, set()
    with open(os.path.join(CONFIG, "symbols.txt")) as f:
        for m in re.finditer(r"^(\S+) = \.\w+:0x(\w+);(.*)", f.read(), re.M):
            if m[1] in found:
                twice.add(m[1])
            found[m[1]] = (0, 0, int(m[2], 16))
    own = {}
    with open(os.path.join(CONFIG, module, "symbols.txt")) as f:
        for m in re.finditer(r"^(\S+) = \.(\w+):0x(\w+);(.*)", f.read(), re.M):
            if m[2] not in SECTIONS or "scope:local" in m[4]:
                continue
            if m[1] in own:
                twice.add(m[1])
            own[m[1]] = (None, SECTIONS[m[2]], int(m[3], 16))
    return {k: v for k, v in {**found, **own}.items() if k not in twice}


class Object:
    """An ELF object's contents, laid out as one block."""

    def __init__(self, data):
        if data[:6] != b"\x7fELF\x01\x02":
            raise SystemExit("not a PowerPC object file")
        table, = struct.unpack_from(">I", data, 0x20)
        count, names = struct.unpack_from(">HH", data, 0x30)
        heads = [struct.unpack_from(">10I", data, table + 40 * i) for i in range(count)]
        body = lambda h: data[h[4]:h[4] + h[5]]  # noqa: E731
        text = lambda d, at: d[at:d.index(0, at)].decode()  # noqa: E731
        self.block, place = bytearray(), {}
        for i, h in enumerate(heads):
            if h[2] & SHF_ALLOC and h[5]:
                self.block += bytes(-len(self.block) % max(h[8], 4))
                place[i] = len(self.block)
                self.block += bytes(h[5]) if h[1] == SHT_NOBITS else body(h)
        self.symbols, table = {}, []
        for h in heads:
            if h[1] != 2:  # SHT_SYMTAB
                continue
            strings, d = body(heads[h[6]]), body(h)
            for at in range(0, len(d), 16):
                name, value, size, info, _, section = struct.unpack_from(">IIIBBH", d, at)
                name = text(strings, name)
                if section == SHN_COMMON:
                    self.block += bytes(-len(self.block) % 32)
                    here = len(self.block)
                    self.block += bytes(size)
                elif section in (0, SHN_ABS):
                    here = None
                else:
                    here = place[section] + value if section in place else None
                table.append((name, here))
                if here is not None and info >> 4:  # not local
                    self.symbols[name] = here
        self.relocs = []  # (offset, kind, symbol's name, its offset in the block or None, addend)
        for h in heads:
            if h[1] == 4 and h[7] in place:  # SHT_RELA
                for at in range(0, h[5], 12):
                    where, info, addend = struct.unpack_from(">IIi", data, h[4] + at)
                    if info & 0xFF not in KINDS:
                        raise SystemExit(f"relocation type {info & 0xFF} is not supported")
                    self.relocs.append((place[h[7]] + where, info & 0xFF, *table[info >> 8], addend))


def relist(r, new):
    """Import table and relocation lists of a .rel with new relocations at the end of the lists.

    new: {module id: [(section, offset, kind, target section, addend)]}. Returns a function
    that makes them for a place in the file.
    """
    if not set(new) <= {m for m, _ in r.imports}:
        raise SystemExit("the .rel has no relocations to a module the code uses")

    def make(imports):
        table, lists = bytearray(), bytearray()
        for m, pos in r.imports:
            table += struct.pack(">II", m, imports + 8 * len(r.imports) + len(lists))
            end = pos
            while r.data[end + 2] != rel.R_DOLPHIN_END:
                end += 8
            lists += r.data[pos:end]
            section, last = None, 0
            for source, where, kind, sec, addend in sorted(new.get(m, [])):
                if source != section:
                    lists += struct.pack(">HBBI", 0, rel.R_DOLPHIN_SECTION, source, 0)
                    section, last = source, 0
                while where - last > 0xFFFF:
                    lists += struct.pack(">HBBI", 0xFFFF, rel.R_DOLPHIN_NOP, 0, 0)
                    last += 0xFFFF
                lists += struct.pack(">HBBI", where - last, kind, sec, addend & 0xFFFFFFFF)
                last = where
            lists += r.data[end:end + 8]
        return table + lists
    return make


def with_lists(r, out, new):
    """Puts the tables behind out, which has everything before them, and corrects the header."""
    imports = len(out)
    out += relist(r, new)(imports)
    struct.pack_into(">II", out, 0x24, imports + 8 * len(r.imports), imports)
    if r.version >= 3:
        struct.pack_into(">I", out, 0x48, imports + (r.fix_size - r.imp_off))
    return out


def recall(data, module, changes):
    """Makes some calls go elsewhere. changes: [(function that calls, function it calls, (section, offset))].

    A call within the section has no relocation, so each gets a new one; that of a call
    to main.dol is emptied. The callee can be a name of main.dol or of the module.
    """
    known, sizes = addresses(module), {}
    with open(os.path.join(CONFIG, module, "symbols.txt")) as f:
        for m in re.finditer(r"^(\S+) = \.text:0x(\w+);.* size:0x(\w+)", f.read(), re.M):
            sizes[m[1]] = int(m[2], 16), int(m[3], 16)
    r = rel.Rel(bytes(data))
    text = r.sections[SECTIONS["text"]][0]
    by_place = {x.src_off: x for x in r.relocs if x.src_sec == SECTIONS["text"]}
    out, new = bytearray(r.data[:r.imp_off]), []
    emptied = bytearray(r.data)
    for caller, callee, target in changes:
        start, size = sizes[caller]
        whose, _, address = known[callee]
        found = 0
        for at in range(start, start + size, 4):
            word, = struct.unpack_from(">I", r.data, text + at)
            if word >> 26 != 18 or not word & 1:
                continue
            x = by_place.get(at)
            if x:
                same = x.type == REL24 and (x.module, x.addend) == (r.id if whose is None else whose, address)
            else:
                distance = (word & 0x3FFFFFC) - ((word & 0x2000000) << 1)
                same = whose is None and at + distance == address
            if same:
                if x:
                    emptied[x.pos + 2] = rel.R_DOLPHIN_NOP
                new.append((SECTIONS["text"], at, REL24, *target))
                found += 1
        if not found:
            raise SystemExit(f"{caller} does not call {callee}")
    r.data = bytes(emptied)
    return with_lists(r, out, {r.id: new})


def add(data, module, code, blobs, others=(), pointers=()):
    """The .rel with an object file's code and some data added.

    blobs: {name: bytes} the code refers to as extern; others: {name: (section, offset)}
    of what the module has that symbols.txt has no name for, or only a local one; pointers:
    {(blob, offset): a blob's name, or (that or a section, offset)} for addresses in the blobs.
    Returns the .rel, and {name: (section, offset)} of what was added.
    """
    r = rel.Rel(bytes(data))
    if any(o >= r.imp_off for o, _, _ in r.sections) or not r.imp_off < r.rel_off:
        raise SystemExit("the .rel has another layout than expected")
    section = next((i for i, (o, s, _) in enumerate(r.sections) if i > max(SECTIONS.values()) and not o and not s), None)
    if section is None:
        raise SystemExit("the .rel has no unused section")
    o = Object(code)
    block, here = bytearray(o.block), dict(o.symbols)
    for name, blob in blobs.items():
        block += bytes(-len(block) % 32)
        here[name] = len(block)
        block += blob
    block += bytes(-len(block) % 32)

    known, new = {**addresses(module), **{k: (None, *v) for k, v in dict(others).items()}}, {}
    for where, kind, name, at, addend in o.relocs:
        if at is not None or name in here:
            target = r.id, section, (at if at is not None else here[name]) + addend
        elif name in known:
            to = known[name]
            target = r.id if to[0] is None else 0, to[1], to[2] + addend
        else:
            raise SystemExit(f"the code uses {name}, which symbols.txt doesn't have")
        new.setdefault(target[0], []).append((section, where, kind, target[1], target[2]))
    for (blob, at), to in dict(pointers).items():
        to = (to, 0) if isinstance(to, str) else to
        to = (section, here[to[0]] + to[1]) if isinstance(to[0], str) else to
        new.setdefault(r.id, []).append((section, here[blob] + at, ADDR32, *to))

    # The new section goes behind the others, and behind it the import and relocation tables.
    start = max(o + s for o, s, _ in r.sections if o)
    start += -start % 32
    out = bytearray(r.data[:max(o + s for o, s, _ in r.sections if o)])
    out += bytes(start - len(out)) + block
    struct.pack_into(">II", out, r.section_info + 8 * section, start | EXECUTABLE, len(block))
    out = with_lists(r, out, new)
    return out, {name: (section, at) for name, at in here.items()}


def entry(data, table, offset):
    """The relocation of a vtable's entry; table is (section, offset)."""
    r = rel.Rel(bytes(data))
    found = [x for x in r.self_relocs() if (x.src_sec, x.src_off) == (table[0], table[1] + offset)]
    if len(found) != 1 or found[0].type != ADDR32:
        raise SystemExit("a vtable has no such entry")
    return found[0]


def redirect(data, table, offset, new):
    """Changes an entry of a vtable; new is (section, offset)."""
    struct.pack_into(">BI", data, entry(data, table, offset).pos + 3, *new)


def repoint(data, module, name, new):
    """Makes all tables of the module that have the address of a function have another's, and returns how many."""
    _, section, offset = addresses(module)[name]
    r = rel.Rel(bytes(data))
    found = [x for x in r.self_relocs() if x.type == ADDR32 and x.src_sec != SECTIONS["text"]
             and (x.target_sec, x.addend) == (section, offset)]
    if not found:
        raise SystemExit(f"no table has {name}")
    for x in found:
        struct.pack_into(">BI", data, x.pos + 3, *new)
    return len(found)
