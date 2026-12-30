#!/usr/bin/env python3
"""Adds a creature to Homeland beside the original ones, as a patch to a disc.

    tools/newcreature.py [--iso ISO] build MOD.json OUT.iso
    tools/newcreature.py [--iso ISO] verify MOD.json OUT.iso    compare OUT.iso with ISO

The mod.json has:

    id       a creature id no script places; its name and stats are replaced
    like     the creature it is made from: body, animations, behaviour, stats
    module   the first of the unused module ids for its model and animations
    pack     ENTRY.comp, `like`'s pack with the new model (mods/gloop/build.py)
    name     at most as long as the name of `id` on the disc
    stats    hp, mp, level, exp, money, force, agility, mind; the rest are `like`'s
    zones    {zone: weight}: in these areas' spawn lists it is added wherever `like`
             is; weight null means `like`'s own weight

The creature gets a body of its own, number 229: the body tables are copied to the
end of each .rel with a row added, and the .rel's references are pointed there.

All the zones must have the same creature packs. They get one list with the new
pack added, in the place of a list that the disc holds twice (SPARE).
"""

import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import allbin  # noqa: E402
import cndy  # noqa: E402
import rel  # noqa: E402
import tfh  # noqa: E402
import tfh_mesh  # noqa: E402
from comp import compress, decompress  # noqa: E402

CONFIG = os.path.join(HERE, "..", "config", "GHEE91")
SECTION = {"rodata": 4, "data": 5}
SPARE = 12, 221  # zones whose 12 creature packs are the same; the second's become free
BODIES = 229  # rows of the body tables; the new one's number
MODEL_HEAP, MODELS, ARAM, ANIMATIONS = 0x13B000, 12, 0x24C000, 192  # AppearanceCCreature.cpp
# The two global scripts: a zone has a script for each, the solo story's and the other
# modes', which name the global's functions by their offsets in its names.
GLOBALS = 14753, 14754
STATS = {"exp": (4, "i"), "money": (8, "i"), "hp": (12, "h"), "mp": (14, "h"), "level": (16, "B"),
         "force": (17, "B"), "agility": (18, "B"), "mind": (19, "B")}


class Module:
    """A .rel of the disc whose tables can be changed in place."""

    def __init__(self, disc, name):
        files = disc.src.fst_files()
        self.path = next(k for k in files if k.endswith(name + ".rel"))
        _, off, size = files[self.path]
        self.data = bytearray(disc.src._read(off, size))
        self.sections = rel.Rel(bytes(self.data)).sections
        self.added = bytearray()
        self.symbols = {}
        for line in open(os.path.join(CONFIG, name, "symbols.txt")):
            m = re.match(r"(\w+) = \.(\w+):0x(\w+);.*size:0x(\w+)", line)
            if m and m[2] in SECTION:
                self.symbols[m[1]] = SECTION[m[2]], int(m[3], 16), int(m[4], 16)
        if name == "alone":  # its symbol is the split's start
            self.symbols["gCreatureKindInfo"] = SECTION["rodata"], 0x18258, 0xBA10

    def row(self, table, size, i):
        """File offset of a table's row."""
        sec, off, total = self.symbols[table]
        if not 0 <= i * size < total:
            raise SystemExit(f"{table} has no row {i}")
        return self.sections[sec][0] + off + i * size

    def get(self, table, size, i):
        o = self.row(table, size, i)
        return bytes(self.data[o:o + size])

    def put(self, table, size, i, row):
        if len(row) != size:
            raise SystemExit(f"{table}: a row is {size} bytes")
        o = self.row(table, size, i)
        self.data[o:o + size] = row

    def move(self, table, data):
        """Puts new contents of a table at the end of the module, and points its users there."""
        sec, off, total = self.symbols[table]
        r = rel.Rel(bytes(self.data))
        mine = [x for x in r.relocs if x.module == r.id and x.target_sec == sec and off <= x.addend < off + total]
        if not mine or any(x.addend != off for x in mine):
            raise SystemExit(f"{table} is not only used by its start")
        if any(x.src_sec == sec and off <= x.src_off < off + total for x in r.relocs):
            raise SystemExit(f"{table} holds pointers")
        self.added += bytes(-len(self.added) % 32)
        for x in mine:
            struct.pack_into(">BI", self.data, x.pos + 3, SECTION["data"], self.sections[SECTION["data"]][1]
                             + len(self.added))
        self.added += data

    def finish(self):
        """Adds what was moved to the last section, .data."""
        longer, _, _ = rel.Rel(bytes(self.data)).append_to_section(SECTION["data"], bytes(self.added))
        self.data = bytearray(longer)
        self.added = bytearray()

    def set_name(self, i, name):
        sec, off, _ = self.symbols["gCitizenNames"]
        r = rel.Rel(bytes(self.data))
        mine = [x for x in r.relocs if x.type == rel.R_PPC_ADDR32 and (x.src_sec, x.src_off) == (sec, off + 4 * i)]
        x = mine[0]
        if x.module != r.id or sum((y.module, y.target_sec, y.addend) == (x.module, x.target_sec, x.addend)
                                   for y in r.relocs) != 1:
            raise SystemExit(f"the name of {i:#x} is shared")
        o = self.sections[x.target_sec][0] + x.addend
        room = self.data.index(0, o) - o
        if len(name) > room:
            raise SystemExit(f"the name can be at most {room} bytes")
        self.data[o:o + room] = name.ljust(room, b"\0")


def add_variant(m, lists, table, size, like):
    """Gives the new body `like`'s entry of each action, in a row put before the table.

    Actions list their rows as first and count; the code finds a row by its body and
    checks numbers only against the table's end (MotionPlayer.cpp, Variants114DA4.cpp).
    """
    new_lists = bytearray(m.get(lists, 0x700, 0))
    found = []
    for action in range(0xE0):
        first, count = struct.unpack_from(">ih", new_lists, 8 * action)
        for k in range(first, first + count):
            if m.get(table, size, k)[0] == like:
                found.append((action, first, count, m.get(table, size, k)))
    if len(found) != 1 or found[0][:2] != (0, 0):
        raise SystemExit(f"{table}: only a body with one entry, in the first action, can be copied")
    _, _, count, row = found[0]
    # The lists end where the table starts, so moving them makes room for the row.
    (sec, at, total), (tsec, tat, _) = m.symbols[lists], m.symbols[table]
    if (sec, at + total) != (tsec, tat):
        raise SystemExit(f"{lists} is not right before {table}")
    struct.pack_into(">ih", new_lists, 0, -1, count + 1)
    m.move(lists, bytes(new_lists))
    o = m.sections[tsec][0] + tat - size
    m.data[o:o + size] = bytes([BODIES]) + row[1:]


def patch_tables(m, spec, like, new, ids):
    """Gives `new` a body made of `like`'s with modules renumbered by ids."""
    t = m.symbols
    old = m.get("gCreatureKindTable", 1, like)[0]
    if BODIES in m.get("gCreatureKindTable", 620, 0):
        raise SystemExit("this disc already has an added body")
    if "gCreatureAnims" in t:
        anims = struct.unpack(">17i", m.get("gCreatureAnims", 68, old))
        row = struct.pack(">17i", *(ids[a] if a != -1 else -1 for a in anims))
        info = m.get("gCreatureKindInfo", 0xD0, old)
        m.put("gModelVariants", 1, new, m.get("gModelVariants", 1, like))
        add_variant(m, "gMotionDefRanges", "gMotionDefs", 128, old)
        m.move("gCreatureAnims", m.get("gCreatureAnims", 68 * BODIES, 0) + row)
        m.move("gCreatureKindInfo", m.get("gCreatureKindInfo", 0xD0 * BODIES, 0) + info)
    if "gVariants" in t:
        add_variant(m, "gVariantLists", "gVariants", 6, old)
    m.put("gCreatureKindTable", 1, new, bytes([BODIES]))
    m.put("gModelInfo", 24, new, m.get("gModelInfo", 24, like))
    stats = bytearray(m.get("gMonsterStats", 44, like - 0x27))
    for key, value in spec["stats"].items():
        at, kind = STATS[key]
        struct.pack_into(">" + kind, stats, at, value)
    m.put("gMonsterStats", 44, new - 0x27, bytes(stats))
    m.set_name(new, spec["name"].encode("cp932"))
    m.finish()


def renumber(members, first):
    """The pack's modules with ids from `first` on, and {old id: new id}."""
    ids = {struct.unpack(">I", m[:4])[0]: first + k for k, m in enumerate(members)}
    out = []
    for data in members:
        m = tfh.parse(data)
        m["id"] = ids[m["id"]]
        for n in m["nodes"]:
            for c in n.get("curves", []):
                c["ref"] = (ids.get(c["ref"][0], c["ref"][0]), c["ref"][1])
        new = tfh.build(m)
        out.append(new + bytes(-len(new) % 4))
    return out, ids


def add_spawn_name(disc, script):
    """The number a zone's script calls addSpawn(event, class, creature, weight) by."""
    found = []
    for e in GLOBALS:
        names = cndy.Cndy(disc.entry(e)).sym_blob
        at = script.chunks[-1]["parent"]
        if at < len(names) and names[at - 1:at + 5] == b"\0Zone\0":
            found.append(names.index(b"\0addSpawn\0") + 1)
    if len(found) != 1:
        raise SystemExit("can't tell which global script a zone's script belongs to")
    return found[0]


def add_spawns(disc, data, like, new, weight):
    """A zone script whose spawn lists have `new` wherever they have `like`, and how many do."""
    s = cndy.Cndy(data)
    chunk = s.chunks[-1]
    name = add_spawn_name(disc, s)
    ops = list(s.walk(chunk))
    code = data[chunk["code"]:chunk["code"] + chunk["code_size"]]
    push = {0x3C: 0, 0x3D: 1}
    inserts = []  # (offset, bytes)
    for k, (at, op, args) in enumerate(ops):
        if op != 0x28 or args[0][2] != name or args[1][2] != 4:
            continue
        pushes = ops[k - 4:k]
        if any(p[1] not in (0x3C, 0x3D, 0x3E) for p in pushes) or ops[k + 1][1] != 0x16:
            raise SystemExit("an addSpawn call has an unexpected form")
        values = [push.get(p[1], p[2][0][2] if p[2] else None) for p in pushes]
        if values[2] != like:
            continue
        words = [values[0], values[1], new, values[3] if weight is None else weight]
        call = b"".join(bytes([0x3E, w]) for w in words) + code[at:ops[k + 1][0] + 1]
        inserts.append((ops[k + 1][0] + 1, call))
    if not inserts:
        return data, 0

    moved = lambda at: at + sum(len(c) for o, c in inserts if o <= at)  # noqa: E731
    for at, op, args in ops:
        if op in (0x25, 0x26, 0x27):
            end = at + 5
            to = end + struct.unpack(">i", struct.pack(">I", args[0][2]))[0]
            if moved(to) - moved(end) != to - end:
                raise SystemExit("a jump crosses a spawn list")
    out = bytearray()
    last = 0
    for at, call in inserts:
        out += code[last:at] + call
        last = at
    out += code[last:]
    out += bytes(-len(out) % 4)

    head = 12 + 4 + 4 * len(chunk["A"]) + 4 + 12 * len(chunk["B"]) + 4 + 4 + 12 * len(chunk["M"]) + 4
    if chunk["code"] + chunk["code_size"] != len(data):
        raise SystemExit("the zone's class is not the script's last")
    start = chunk["code"] - head
    h = struct.pack(">3I", chunk["name"], chunk["parent"], chunk["f0c"])
    h += struct.pack(f">{len(chunk['A']) + 1}I", len(chunk["A"]), *chunk["A"])
    methods = lambda l: struct.pack(">I", len(l)) + b"".join(  # noqa: E731
        struct.pack(">3I", n, argc, moved(at)) for n, argc, at in l)
    h += methods(chunk["B"]) + struct.pack(">I", chunk["mbase"]) + methods(chunk["M"]) + struct.pack(">I", len(out))
    size_at = s.str_start + len(s.str_blob) + 4 + 4 * (len(s.chunks) - 1)
    size = struct.unpack_from(">I", data, size_at)[0]
    if size & 0xFFFF != len(data) - start or head + len(out) > 0xFFFF:
        raise SystemExit("unexpected chunk size")
    size = size & 0xFFFF0000 | head + len(out)
    result = data[:size_at] + struct.pack(">I", size) + data[size_at + 4:start] + h + out
    cndy.Cndy(result)  # reads back
    return result, len(inserts)


def zone_scripts(disc, group, zone):
    """The entries of a zone's scripts, first group of its seven."""
    first, count = group(zone * 7)
    return [e for e in range(first, first + count) if disc.entry(e)[:4] == b"CNDY"]


def make(disc, mod):
    spec = json.load(open(mod))
    new, like, first = (int(str(spec[k]), 0) for k in ("id", "like", "module"))
    zones = {int(k): v for k, v in spec["zones"].items()}
    raw = bytearray(disc.src.dol_bytes(allbin.GROUP_TABLE, 4 * allbin.GROUP_COUNT))
    group = lambda g: struct.unpack_from(">HH", raw, 4 * g)  # noqa: E731
    entries, files = {}, {}

    pack = open(os.path.join(os.path.dirname(mod), spec["pack"]), "rb").read()
    members, ids = renumber(tfh.split(decompress(pack)), first)
    for i in range(allbin.ENTRY_COUNT):  # raw modules start with their id
        if struct.unpack(">I", disc.src.entry(disc.offsets[i], 4))[0] in ids.values():
            raise SystemExit(f"entry {i} already uses one of the new module ids")
    offsets = [4 + 4 * (len(members) + 1)]
    for m in members:
        offsets.append(offsets[-1] + len(m))
    payload = struct.pack(f">{len(offsets) + 1}I", len(members), *offsets) + b"".join(members)
    packed = compress(payload)
    if decompress(packed) != payload:
        raise SystemExit("the compressed pack does not read back")

    # The areas' creature packs, and the new one, in the place of a duplicate list.
    span = lambda z: range(group(z * 7 + 4)[0], sum(group(z * 7 + 4)))  # noqa: E731
    content = lambda z: [disc.entry(e) for e in span(z)]  # noqa: E731
    lists = [content(z) for z in zones]
    if any(x != lists[0] for x in lists):
        raise SystemExit("the zones have different creature packs")
    keep, spare = SPARE
    room = span(spare)
    users = [g for g in range(allbin.GROUP_COUNT) if group(g)[0] != 0xFFFF and group(g)[1]
             and group(g)[0] < room.stop and sum(group(g)) > room.start]
    if content(keep) != content(spare) or users != [spare * 7 + 4]:
        raise SystemExit("the spare list is in use")
    packs = lists[0] + [packed]
    models = [tfh.split(decompress(p)) for p in packs]
    loaded = sum((tfh_mesh.memory(tfh.parse(m[0]))[0] + 31) & ~31 for m in models)
    anims = [len(x) + 31 & ~31 for m in models for x in m[1:]]
    print(f"{len(packs)} of {MODELS} models, {loaded} of {MODEL_HEAP} bytes; {len(anims)} of {ANIMATIONS} animations, "
          f"{sum(anims)} of {ARAM} bytes")
    if len(packs) > min(MODELS, len(room)) or loaded > MODEL_HEAP or len(anims) > ANIMATIONS or sum(anims) > ARAM:
        raise SystemExit("the area is full")
    entries.update(zip(room, packs))
    struct.pack_into(">HH", raw, 4 * (spare * 7 + 4), *group(keep * 7 + 4))
    for z in zones:
        struct.pack_into(">HH", raw, 4 * (z * 7 + 4), room.start, len(packs))

    for z, weight in zones.items():
        done = {}
        for e in zone_scripts(disc, group, z):
            new_script, done[e] = add_spawns(disc, disc.entry(e), like, new, weight)
            if done[e]:
                entries[e] = new_script
        print(f"zone {z}: spawn lists by script {done}")
        if not any(done.values()):
            raise SystemExit(f"{like:#x} is in none of the zone's spawn lists")

    for name in ("alone", "client", "server"):
        m = Module(disc, name)
        patch_tables(m, spec, like, new, ids)
        files[m.path] = bytes(m.data)
    dol = bytearray(disc.src.dol)
    at = disc.src.dol_offset(allbin.GROUP_TABLE, len(raw))
    dol[at:at + len(raw)] = raw
    files["main.dol"] = bytes(dol)
    return entries, files


def cmd_build(args):
    if os.path.exists(args.disc) and os.path.samefile(args.disc, args.iso):
        raise SystemExit("the new disc can't replace the one it is made from")
    entries, files = make(tfh.Disc(args.iso), args.mod)
    with tempfile.TemporaryDirectory() as tmp:
        repl = os.path.join(tmp, "entries")
        os.mkdir(repl)
        for e, data in entries.items():
            with open(os.path.join(repl, f"{e:05}.bin"), "wb") as f:
                f.write(data)
        command = [sys.executable, os.path.join(HERE, "allbin.py"), "--iso", args.iso, "build-iso", repl, args.disc]
        for k, (path, data) in enumerate(files.items()):
            local = os.path.join(tmp, str(k))
            with open(local, "wb") as f:
                f.write(data)
            command += ["--file", f"{path}={local}"]
        subprocess.run(command, check=True)


def cmd_verify(args):
    """Every entry and file of the new disc is either as before or as intended."""
    a, b = tfh.Disc(args.iso), tfh.Disc(args.disc)
    entries, files = make(a, args.mod)
    wrong = [e for e in range(allbin.ENTRY_COUNT)
             if b.entry(e) != (lambda d: d + bytes(-len(d) % 4))(entries.get(e, a.entry(e)))]
    fa, fb = a.src.fst_files(), b.src.fst_files()
    for name, (_, off, size) in fa.items():
        if name == "all.bin":
            continue
        want = files.get(name) or a.src._read(off, size)
        if name not in fb or b.src._read(*fb[name][1:]) != want:
            wrong.append(name)
    spans = sorted((o, o + s, n) for n, (_, o, s) in fb.items() if s)
    wrong += [f"{x[2]} overlaps {y[2]}" for x, y in zip(spans, spans[1:]) if x[1] > y[0]]
    dol = bytearray(b.src.dol)
    at = b.src.dol_offset(allbin.OFFSET_TABLE, 4 * (allbin.ENTRY_COUNT + 1))
    want = files["main.dol"]
    dol[at:at + 4 * (allbin.ENTRY_COUNT + 1)] = want[at:at + 4 * (allbin.ENTRY_COUNT + 1)]
    if bytes(dol) != want:
        wrong.append("main.dol")
    print(f"{len(entries)} entries and {len(files)} files changed as intended; wrong: {wrong or 'none'}")
    if wrong:
        raise SystemExit(1)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--iso", default=allbin.DEFAULT_ISO, help="disc image to start from")
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("build", "verify"):
        p = sub.add_parser(name)
        p.add_argument("mod")
        p.add_argument("disc")
    args = ap.parse_args()
    {"build": cmd_build, "verify": cmd_verify}[args.cmd](args)


if __name__ == "__main__":
    main()
