#!/usr/bin/env python3
"""Dump and reinsert text in Homeland's code modules (main.dol and the RELs).

Strings in the RELs' .rodata/.data are reached through relocations
(pointer tables, struct pointer fields, and @ha/@l pairs in code). To
replace a string with text of any length, the new text is appended to the
end of the module's .data section and every relocation that pointed at the
old string is retargeted to the new copy. Code is not touched. The old bytes
stay where they are, unreferenced.

A string is only offered for translation when it is safe to repoint:
  - it is referenced by at least one relocation pointing exactly at it,
  - no relocation points inside it,
  - after its NUL there are at most 16 zero bytes before the next
    relocation target or the next string (so it is not the first field of a
    fixed-size struct slot).
Japanese (Shift-JIS) strings are listed, plus ASCII sentences, which are
mostly r3's in-place English.

Japanese strings that can't be repointed (for example the network error
messages, which sit in fixed 260-byte slots found by index) are listed too,
with "=N" after their location: they are overwritten in place, so the
encoded translation must be shorter than N bytes. N is the string plus the
zero padding up to the next string.

main.dol has no relocations. Its references are found by scanning (see
tools/translation/dol.py): pointer words in data sections and lis/addi pairs in code.
Translations go into a new DOL data section placed at the old __ArenaLo, and
OSInit's __ArenaLo constant is raised past it so the heap starts after the
strings. Strings that code reaches through r13/r2 small-data addressing can't
move and are not listed. The new section also carries a patch that lets the
bitmap font used by speech balloons draw plain ASCII, and lower-case
letters for the soft keyboard (see dol.py), so
main.dol is always rebuilt by insert.

Text uses the same encoding as tools/cndy.py: Shift-JIS decoded to Unicode,
{FE:xx}/{FD:xx} control codes, {xx} for other bytes, \\n for newlines in the
TSV.

Usage:
  tools/translation/relstr.py dump OUT.tsv [--iso ISO | --rel-dir DIR --dol DOL]
      One row per distinct string: text, translation (empty), where.
  tools/translation/relstr.py insert TSV OUTDIR [--add TSV ...] [--iso ISO | --rel-dir DIR --dol DOL]
      Writes OUTDIR/<module>.rel (and OUTDIR/main.dol) for every module with
      a translated string, and prints the build-iso --file arguments.
"""

import argparse
import bisect
import collections
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))  # tools/
from cndy import decode, encode, tsv_escape, tsv_unescape  # noqa: E402
from dol import ARENA_LO, Dol, ascii_font_patch, keyboard_patch, patch_pair  # noqa: E402
from rel import DATA_RELOCS, Rel  # noqa: E402

MODULES = ("start", "alone", "client", "server")
STRING_SECTIONS = (4, 5)   # .rodata, .data
DATA_SECTION = 5
MAX_PAD = 16
KEYBOARD_TABLES = (0x800E2B80, 0x800E2D10)  # main.dol soft-keyboard key tables


def load_rels(args):
    """{module: bytes} for the four RELs plus "main" (main.dol)."""
    if args.rel_dir:
        out = {}
        for m in MODULES:
            with open(os.path.join(args.rel_dir, f"{m}.rel"), "rb") as fh:
                out[m] = fh.read()
        if args.dol:
            with open(args.dol, "rb") as fh:
                out["main"] = fh.read()
        return out
    from allbin import DEFAULT_ISO, Source
    src = Source(iso=args.iso or DEFAULT_ISO)
    files = src.fst_files()
    out = {}
    for m in MODULES:
        _, off, size = files[f"{m}.rel"]
        out[m] = src._read(off, size)
    out["main"] = bytes(src.dol)
    return out


def c_string(b, o):
    e = b.find(b"\0", o)
    return None if e < 0 else b[o:e]


def is_sjis_text(s):
    i = dbl = 0
    while i < len(s):
        c = s[i]
        if 0x81 <= c <= 0x9F or 0xE0 <= c <= 0xFC:
            if i + 1 >= len(s) or not (0x40 <= s[i + 1] <= 0xFC and s[i + 1] != 0x7F):
                return False
            dbl += 1
            i += 2
        elif c == 0x0A or 0x20 <= c < 0x7F or 0xA1 <= c <= 0xDF:
            i += 1
        elif c in (0xFD, 0xFE) and i + 1 < len(s):
            i += 2
        else:
            return False
    return dbl > 0


def is_ascii_sentence(s):
    """Player-facing English (mostly r3's), not C++ type names or debug output."""
    return (all(0x20 <= c < 0x7F or c == 0x0A for c in s) and b" " in s
            and any(0x61 <= c <= 0x7A for c in s)
            and not any(t in s for t in (b"<", b">", b"_", b"::", b"[", b"SDKVER")))


def find_strings(rel: Rel):
    """{(section, offset): [reloc, ...]} for strings that are safe to repoint."""
    targets = collections.defaultdict(list)
    for r in rel.self_relocs():
        if r.type in DATA_RELOCS and r.target_sec in STRING_SECTIONS:
            targets[(r.target_sec, r.addend)].append(r)
    by_sec = collections.defaultdict(list)
    for sec, a in targets:
        by_sec[sec].append(a)
    for sec in by_sec:
        by_sec[sec].sort()

    out = {}
    for (sec, a), refs in targets.items():
        b = rel.section_bytes(sec)
        s = c_string(b, a)
        if not s or not (is_sjis_text(s) or is_ascii_sentence(s)):
            continue
        end = a + len(s)  # NUL position
        # no relocation may point inside the string
        lst = by_sec[sec]
        j = bisect.bisect_right(lst, a)
        if j < len(lst) and lst[j] <= end:
            continue
        # what follows: zero padding, then a reloc target, a string or the end
        k = end + 1
        while k < len(b) and b[k] == 0 and (sec, k) not in targets:
            k += 1
        pad = k - ((end + 1 + 3) & ~3)
        if pad > MAX_PAD:
            continue
        if not ((sec, k) in targets or k >= len(b)
                or ((nxt := c_string(b, k)) and (is_sjis_text(nxt) or is_ascii_sentence(nxt)))):
            continue
        out[(sec, a)] = (s, refs)
    return out


def count_double(s):
    i = n = 0
    while i < len(s):
        if 0x81 <= s[i] <= 0x9F or 0xE0 <= s[i] <= 0xFC:
            n += 1
            i += 2
        else:
            i += 1
    return n


def find_inplace(b, skip):
    """{offset: (bytes, capacity)} for Japanese strings in section bytes b
    that start at a NUL boundary and aren't in skip (the repointable ones).
    capacity counts the string, its NUL and the zero padding up to the next
    string; without a following string it is just the string and its NUL."""
    out = {}
    i = 0
    n = len(b)
    while i < n:
        if b[i] == 0 or (i and b[i - 1] != 0):
            i += 1
            continue
        s = c_string(b, i)
        if s is None:
            break
        if i not in skip and is_sjis_text(s) and count_double(s) >= 2:
            k = i + len(s) + 1
            while k < n and b[k] == 0:
                k += 1
            nxt = c_string(b, k) if k < n else None
            cap = k - i if nxt and (is_sjis_text(nxt) or is_ascii_sentence(nxt)) else len(s) + 1
            out[i] = (s, cap)
        i += len(s) + 1
    return out


def rel_inplace(rel: Rel, strings):
    out = {}
    for sec in STRING_SECTIONS:
        skip = {a for (sc, a) in strings if sc == sec}
        for a, v in find_inplace(rel.section_bytes(sec), skip).items():
            out[(sec, a)] = v
    return out


def dol_inplace(dol: Dol, strings):
    from dol import DATA_SLOTS
    out = {}
    # never touch the soft-keyboard key cycles (2-byte units, not text)
    keys = {dol.u32(w) for w in range(KEYBOARD_TABLES[0], KEYBOARD_TABLES[1], 4)}
    for _, o, a, size in dol.sections(DATA_SLOTS):
        skip = {x - a for x in strings if a <= x < a + size} | {x - a for x in keys if a <= x < a + size}
        for off, v in find_inplace(bytes(dol.data[o:o + size]), skip).items():
            out[a + off] = v
    return out


def write_inplace(buf, file_off, new, cap, where):
    if len(new) + 1 > cap:
        raise SystemExit(f"{where}: translation is {len(new)} bytes but only "
                         f"{cap - 1} fit in place; shorten it")
    buf[file_off:file_off + cap] = new + b"\0" * (cap - len(new))


def find_dol_strings(dol: Dol):
    """{address: (bytes, [pointer word addresses], [code pairs])} for main.dol
    strings that are safe to repoint."""
    words = dol.pointer_words()
    code = dol.code_refs()
    targets = set(words) | {a for a, refs in code.items()
                            if any(r[0] == "pair" for r in refs)}
    sorted_t = sorted(targets)
    out = {}
    for a in words:
        rng = dol.data_range(a)
        b = dol.read(rng[0], rng[1] - rng[0])
        o = a - rng[0]
        if o and b[o - 1] != 0:
            continue
        s = c_string(b, o)
        if not s or not (is_sjis_text(s) or is_ascii_sentence(s)):
            continue
        end = a + len(s)
        j = bisect.bisect_right(sorted_t, a)
        if j < len(sorted_t) and sorted_t[j] <= end:
            continue
        if any(r[0] == "sda" for r in code.get(a, [])):
            continue  # small-data addressing can't reach a new section
        k = o + len(s) + 1
        while k < len(b) and b[k] == 0 and (rng[0] + k) not in targets:
            k += 1
        if k - ((o + len(s) + 1 + 3) & ~3) > MAX_PAD:
            continue
        if not ((rng[0] + k) in targets or k >= len(b)
                or ((nxt := c_string(b, k)) and (is_sjis_text(nxt) or is_ascii_sentence(nxt)))):
            continue
        pairs = [r for r in code.get(a, []) if r[0] == "pair"]
        # The soft-keyboard tables point at key cycles made of 2-byte units;
        # repointing a key to translated (ASCII) text would make it type junk.
        ptrs = [w for w in words[a] if not KEYBOARD_TABLES[0] <= w < KEYBOARD_TABLES[1]]
        if not ptrs and not pairs:
            continue
        out[a] = (s, ptrs, pairs)
    return out


def patch_main(data: bytes, tr: dict):
    dol = Dol(data)
    if dol.arena_lo() != ARENA_LO:
        raise SystemExit("main.dol already has a string section (arena moved); "
                         "start from the original main.dol")
    strings = find_dol_strings(dol)
    nfixed = 0
    for a, (s, cap) in dol_inplace(dol, strings).items():
        if s in tr:
            write_inplace(dol.data, dol.file_offset(a), tr[s], cap, f"main:{a:#x}")
            nfixed += 1
    todo = {a: tr[s] for a, (s, _, _) in strings.items() if s in tr}
    # The new section always starts with the bitmap-font ASCII patch, so
    # plain-English text shows up in speech balloons.
    payload = bytearray(ascii_font_patch(dol, ARENA_LO))
    payload += keyboard_patch(dol, ARENA_LO + len(payload))
    placed = {}
    for a in sorted(todo):
        t = todo[a]
        if t not in placed:
            while len(payload) % 4:
                payload.append(0)
            placed[t] = ARENA_LO + len(payload)
            payload += t + b"\0"
    _, size = dol.add_data_section(ARENA_LO, bytes(payload))
    dol.set_arena_lo((ARENA_LO + size + 31) & ~31)
    nrefs = 0
    for a, t in todo.items():
        _, ptrs, pairs = strings[a]
        for w in ptrs:
            dol.write_u32(w, placed[t])
            nrefs += 1
        for _, lis_addr, lo_addr, op in pairs:
            patch_pair(dol, lis_addr, lo_addr, op, placed[t])
            nrefs += 1
    # verify: every pointer word now reaches the translation
    for a, t in todo.items():
        for w in strings[a][1]:
            v = dol.u32(w)
            if dol.read(v, len(t) + 1) != t + b"\0":
                raise SystemExit(f"verification failed for pointer at {w:#x}")
    return bytes(dol.data), len(todo), nrefs, size, nfixed


def cmd_dump(args):
    rels = load_rels(args)
    rows = collections.OrderedDict()  # raw bytes -> [locations]
    for m in ("alone", "client", "server", "start"):
        rel = Rel(rels[m])
        strings = find_strings(rel)
        for (sec, a), (s, _) in sorted(strings.items()):
            rows.setdefault(s, []).append(f"{m}:{sec}:{a:#x}")
        for (sec, a), (s, cap) in sorted(rel_inplace(rel, strings).items()):
            rows.setdefault(s, []).append(f"{m}:{sec}:{a:#x}={cap - 1}")
    if "main" in rels:
        dol = Dol(rels["main"])
        strings = find_dol_strings(dol)
        for a, (s, _, _) in sorted(strings.items()):
            rows.setdefault(s, []).append(f"main:{a:#x}")
        for a, (s, cap) in sorted(dol_inplace(dol, strings).items()):
            rows.setdefault(s, []).append(f"main:{a:#x}={cap - 1}")
    with open(args.out, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n", quoting=csv.QUOTE_NONE,
                       escapechar=None, quotechar=None)
        w.writerow(["text", "translation", "where"])
        for s, where in rows.items():
            w.writerow([tsv_escape(decode(s)), "", " ".join(where)])
    print(f"dumped {len(rows)} distinct strings "
          f"({sum(len(v) for v in rows.values())} locations) to {args.out}")


def read_translations(path):
    tr = {}
    with open(path, encoding="utf-8", newline="") as fh:
        rows = csv.reader(fh, delimiter="\t", quoting=csv.QUOTE_NONE)
        header = next(rows)
        if header[:2] != ["text", "translation"]:
            raise SystemExit(f"{path}: expected header text/translation/where")
        for n, row in enumerate(rows, 2):
            if len(row) < 2 or not row[1]:
                continue
            try:
                old = encode(tsv_unescape(row[0]))
                new = encode(tsv_unescape(row[1]))
            except UnicodeEncodeError as e:
                raise SystemExit(f"{path}:{n}: can't encode as Shift-JIS: {e}")
            if b"\0" in new:
                raise SystemExit(f"{path}:{n}: translation contains a NUL")
            if new != old:
                tr[old] = new
    return tr


def patch_module(data: bytes, tr: dict, name="rel"):
    rel = Rel(data)
    strings = find_strings(rel)
    buf = bytearray(data)
    nfixed = 0
    for (sec, a), (s, cap) in rel_inplace(rel, strings).items():
        if s in tr:
            write_inplace(buf, rel.sections[sec][0] + a, tr[s], cap, f"{name}:{sec}:{a:#x}")
            nfixed += 1
    if nfixed:
        rel = Rel(bytes(buf))
    todo = {loc: tr[s] for loc, (s, _) in strings.items() if s in tr}
    if not todo:
        return (bytes(buf), 0, 0, 0, nfixed) if nfixed else (None,)
    base = rel.sections[DATA_SECTION][1]
    payload = bytearray()
    placed = {}  # new bytes -> offset in .data
    for loc in sorted(todo):
        t = todo[loc]
        if t not in placed:
            while (base + len(payload)) % 4:
                payload.append(0)
            placed[t] = base + len(payload)
            payload += t + b"\0"
    new, insert_at, delta = rel.append_to_section(DATA_SECTION, bytes(payload))
    new = bytearray(new)
    nrefs = 0
    for loc, t in todo.items():
        for r in strings[loc][1]:
            pos = r.pos + delta if r.pos >= insert_at else r.pos
            struct.pack_into(">BI", new, pos + 3, DATA_SECTION, placed[t])
            nrefs += 1
    new = bytes(new)

    # verify: every repointed relocation now reaches the translation
    check = Rel(new)
    got = {}
    for r in check.self_relocs():
        if r.target_sec == DATA_SECTION and r.addend >= base:
            got[r.pos] = c_string(check.section_bytes(DATA_SECTION), r.addend)
    for loc, t in todo.items():
        for r in strings[loc][1]:
            pos = r.pos + delta if r.pos >= insert_at else r.pos
            if got.get(pos) != t:
                raise SystemExit(f"verification failed for relocation at {pos:#x}")
    if len(check.self_relocs()) != len(rel.self_relocs()):
        raise SystemExit("relocation count changed")
    return new, len(todo), nrefs, len(payload), nfixed


def cmd_insert(args):
    tr = read_translations(args.tsv)
    for extra in args.add or []:
        tr.update(read_translations(extra))
    rels = load_rels(args)
    os.makedirs(args.outdir, exist_ok=True)
    files = []
    for m in MODULES:
        res = patch_module(rels[m], tr, m)
        if res[0] is None:
            continue
        new, nstr, nrefs, grow, nfixed = res
        path = os.path.join(args.outdir, f"{m}.rel")
        with open(path, "wb") as fh:
            fh.write(new)
        files.append(f"--file {m}.rel={path}")
        print(f"{m}: {nstr} strings, {nrefs} references repointed; .data +{grow:#x} bytes; "
              f"{nfixed} replaced in place")
    if "main" in rels:
        res = patch_main(rels["main"], tr)  # always: carries the font patch
        if res:
            new, nstr, nrefs, grow, nfixed = res
            path = os.path.join(args.outdir, "main.dol")
            with open(path, "wb") as fh:
                fh.write(new)
            files.append(f"--file main.dol={path}")
            print(f"main: {nstr} strings, {nrefs} references repointed; "
                  f"new section at {ARENA_LO:#x} +{grow:#x} bytes; {nfixed} replaced in place")
    if files:
        print("build-iso arguments: " + " ".join(files))
    else:
        print("no translated strings matched")


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    for name in ("dump", "insert"):
        sp = sub.add_parser(name)
        if name == "dump":
            sp.add_argument("out")
        else:
            sp.add_argument("tsv")
            sp.add_argument("outdir")
            sp.add_argument("--add", action="append", metavar="TSV",
                            help="more translation TSVs to apply (repeatable)")
        g = sp.add_mutually_exclusive_group()
        g.add_argument("--iso")
        g.add_argument("--rel-dir", help="directory holding start/alone/client/server.rel")
        sp.add_argument("--dol", help="main.dol to include (with --rel-dir)")
    args = p.parse_args()
    {"dump": cmd_dump, "insert": cmd_insert}[args.cmd](args)


if __name__ == "__main__":
    main()
