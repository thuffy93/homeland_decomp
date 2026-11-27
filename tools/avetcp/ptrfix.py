#!/usr/bin/env python3
# ptrfix.py <unit>: on "cannot convert" lines of src/avetcp/<unit>.c that
# store a name (a function or a data label) through a pointer-typed field
# or into a local, make the field `void **` and cast the name `(void *)`
# (batch 9: m2c types function-pointer tables as s32 (**)() or s32 **).
import re, subprocess, sys
from pathlib import Path

unit = sys.argv[1]
ROOT = Path(__file__).resolve().parent.parent.parent
src = ROOT / 'src/avetcp' / (unit + '.c')
out = subprocess.run(['bash', str(ROOT / 'tools/avetcp/cc.sh'), unit], capture_output=True, text=True, cwd=ROOT).stdout
lines = set()
for m in re.finditer(r'#\s+(\d+): [^\n]*\n#\s+Error:[^\n]*\n#\s+cannot convert', out):
    lines.add(int(m.group(1)))
L = src.read_text().split('\n')
n = 0
for ln in sorted(lines):
    l = L[ln - 1]
    m = re.match(r'^(\s*)(.+?) = (&?(?:fn|lbl)_\w+);(.*)$', l)
    if not m:
        continue
    lhs = re.sub(r'FIELD\(([^,]+), s32 \(\*\*\)\(\), ', r'FIELD(\1, void **, ', m.group(2))
    lhs = re.sub(r'FIELD\(([^,]+), s32 \*\*, ', r'FIELD(\1, void **, ', lhs)
    L[ln - 1] = '%s%s = (void *)%s;%s' % (m.group(1), lhs, m.group(3), m.group(4))
    n += 1
src.write_text('\n'.join(L))
print('%d pointer stores fixed' % n)
