#!/usr/bin/env python3
"""Rename data labels (lbl_...) everywhere the build, the sources and the docs name them.

    python3 tools/codegen/rename_lbl.py map.tsv [--allow NAME,...] [--dry-run]

map.tsv has one "old<TAB>new" pair a line. The same new name may be given to the same object in
several modules (lbl_2_, lbl_3_, lbl_4_): the "#define lbl_3_x lbl_2_x" lines between them are then
dropped. It stops without writing when a new name is already used somewhere (unless allowed: a name
that so far was a #define alias or a comment for the label), or would name two symbols of a module.
Build and run the gate afterwards.
"""
import argparse
import collections
import re
import subprocess
import sys
from pathlib import Path

EXT = (".c", ".cpp", ".h", ".inc", ".s", ".md", ".py", ".txt", ".yml", ".lcf")

ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
ap.add_argument("map")
ap.add_argument("--allow", default="")
ap.add_argument("--dry-run", action="store_true")
a = ap.parse_args()

names = dict(l.split("\t") for l in Path(a.map).read_text().splitlines() if l.strip())
allow = set(a.allow.split(","))
root = Path(__file__).resolve().parents[2] if "tools" in Path(__file__).parts else Path.cwd()
listed = subprocess.run(["git", "ls-files", "-z", "src", "include", "config", "docs", "tools"],
                        cwd=root, capture_output=True, text=True, check=True).stdout.split("\0")
files = [root / f for f in listed if f.endswith(EXT)]
text = {f: f.read_bytes() for f in files if f.exists()}

errors = []
seen = collections.defaultdict(list)
for old, new in names.items():
    if not re.fullmatch(r"[A-Za-z_]\w*", new):
        errors.append(f"bad name {new}")
    seen[(re.match(r"lbl_(\d_)?", old)[1], new)].append(old)
errors += [f"{n}: given to {v}" for (m, n), v in seen.items() if len(v) > 1]
mains = {n for (m, n) in seen if m is None}
errors += [f"{n}: in main.dol and a module" for (m, n) in seen if m and n in mains]
word = re.compile(rb"\b[A-Za-z_]\w*\b")
wanted = {n.encode() for n in names.values()} - {n.encode() for n in allow}
for f, t in text.items():
    for w in sorted(wanted & set(word.findall(t))):
        errors.append(f"{w.decode()} already used in {f.relative_to(root)}")
if errors:
    print("\n".join(errors[:60]), file=sys.stderr)
    sys.exit(f"{len(errors)} problems, nothing written")

table = {o.encode(): n.encode() for o, n in names.items()}
label = re.compile(rb"\blbl_\w+")
own = re.compile(rb"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+\1[ \t]*(?://[^\n]*)?\r?\n", re.M)
count = changed = 0
found = set()
for f, t in text.items():
    def sub(m):
        global count
        n = table.get(m[0])
        if n is None:
            return m[0]
        count += 1
        found.add(m[0])
        return n
    u = label.sub(sub, t)
    if u != t:
        if f.suffix in (".c", ".cpp", ".h", ".inc"):
            u = own.sub(lambda m: b"" if m[1] in set(table.values()) else m[0], u)
        changed += 1
        if not a.dry_run:
            f.write_bytes(u)
print(f"{len(names)} labels, {count} uses, {changed} files{' (dry run)' if a.dry_run else ''}")
missing = [o for o in table if o not in found]
if missing:
    print("never seen:", b" ".join(missing[:20]).decode())
