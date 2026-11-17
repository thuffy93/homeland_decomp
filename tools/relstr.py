#!/usr/bin/env python3
"""Dump and reinsert text in Homeland's REL modules (start/alone/client/server).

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

Text uses the same encoding as tools/cndy.py: Shift-JIS decoded to Unicode,
{FE:xx}/{FD:xx} control codes, {xx} for other bytes, \\n for newlines in the
TSV.

Usage:
  tools/relstr.py dump OUT.tsv [--iso ISO | --rel-dir DIR]
      One row per distinct string: text, translation (empty), where.
  tools/relstr.py insert TSV OUTDIR [--iso ISO | --rel-dir DIR]
      Writes OUTDIR/<module>.rel for every module with a translated string,
      and prints the build-iso --file arguments for them.
"""

import argparse
import bisect
import collections
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cndy import decode, encode, tsv_escape, tsv_unescape  # noqa: E402
from rel import DATA_RELOCS, Rel  # noqa: E402

MODULES = ("start", "alone", "client", "server")
STRING_SECTIONS = (4, 5)   # .rodata, .data
DATA_SECTION = 5
MAX_PAD = 16


def load_rels(args):
    if args.rel_dir:
        out = {}
        for m in MODULES:
            with open(os.path.join(args.rel_dir, f"{m}.rel"), "rb") as fh:
                out[m] = fh.read()
        return out
    from allbin import DEFAULT_ISO, Source
    src = Source(iso=args.iso or DEFAULT_ISO)
    files = src.fst_files()
    out = {}
    for m in MODULES:
        _, off, size = files[f"{m}.rel"]
        out[m] = src._read(off, size)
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
    return (all(0x20 <= c < 0x7F or c == 0x0A for c in s) and b" " in s
            and any(0x61 <= c <= 0x7A for c in s))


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


def cmd_dump(args):
    rels = load_rels(args)
    rows = collections.OrderedDict()  # raw bytes -> [locations]
    for m in ("alone", "client", "server", "start"):
        strings = find_strings(Rel(rels[m]))
        for (sec, a), (s, _) in sorted(strings.items()):
            rows.setdefault(s, []).append(f"{m}:{sec}:{a:#x}")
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


def patch_module(data: bytes, tr: dict):
    rel = Rel(data)
    strings = find_strings(rel)
    todo = {loc: tr[s] for loc, (s, _) in strings.items() if s in tr}
    if not todo:
        return None, 0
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
    return new, len(todo), nrefs, len(payload)


def cmd_insert(args):
    tr = read_translations(args.tsv)
    rels = load_rels(args)
    os.makedirs(args.outdir, exist_ok=True)
    files = []
    for m in MODULES:
        res = patch_module(rels[m], tr)
        if res[0] is None:
            continue
        new, nstr, nrefs, grow = res
        path = os.path.join(args.outdir, f"{m}.rel")
        with open(path, "wb") as fh:
            fh.write(new)
        files.append(f"--file {m}.rel={path}")
        print(f"{m}: {nstr} strings, {nrefs} references repointed; .data +{grow:#x} bytes")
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
        g = sp.add_mutually_exclusive_group()
        g.add_argument("--iso")
        g.add_argument("--rel-dir", help="directory holding start/alone/client/server.rel")
    args = p.parse_args()
    {"dump": cmd_dump, "insert": cmd_insert}[args.cmd](args)


if __name__ == "__main__":
    main()
