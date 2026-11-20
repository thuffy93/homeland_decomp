#!/usr/bin/env python3
# pairrename.py <unit> <mod> <origasm> : pair the compiled object's functions
# with the original's in order (first N), rename in that module's symbols.txt.
import re, subprocess, sys
from pathlib import Path as _Path
import os as _os
_ROOT = _Path(__file__).resolve().parents[2]
W = str(_ROOT)
S = _os.environ.get('CODEGEN_TMP', str(_ROOT / 'build' / 'codegen'))
_os.makedirs(S, exist_ok=True)

unit, mod, orig = sys.argv[1:4]
o = f'{W}/build/GHEE91/src/{mod}/{unit}.o'
out = subprocess.run([f'{W}/build/tools/dtk', 'elf', 'disasm', o, '/dev/stdout'], capture_output=True, text=True).stdout
mine = [m for m in re.findall(r'^\.fn (\S+), ', out, re.M) if not m.startswith('__sinit') and m != '__ct__11ScriptValueFv']
theirs = re.findall(r'^\.fn (\S+), ', open(orig).read(), re.M)
p = f'{W}/config/GHEE91/{mod}/symbols.txt'
t = open(p).read()
n = 0
for a, b in zip(theirs, mine):
    if a == b:
        continue
    if re.search(r'^' + re.escape(b) + r' = ', t, re.M):
        print('already named', b); continue
    t, c = re.subn(r'^' + re.escape(a) + r' = ', b + ' = ', t, flags=re.M)
    n += c
open(p, 'w').write(t)
print('renamed', n, 'of', len(mine))
