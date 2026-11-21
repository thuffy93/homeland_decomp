#!/usr/bin/env python3
"""posrename.py <module> <unit> <start> <end>

Renames a unit's functions in config/GHEE91/<module>/symbols.txt, by
position, to the names in our built object (build/GHEE91/src/<module>/
<unit>.o; rebuild it first). <start>/<end> are the unit's .text range (hex).
Use it after hand-writing a unit whose twin has a different function count
(handrename.py needs equal counts). __sinit gets __sinit_<unit>_cpp.
"""
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
mod, unit, a0, a1 = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4], 16)
nm = subprocess.run([str(ROOT / 'build/binutils/powerpc-eabi-nm'), '-n', str(ROOT / f'build/GHEE91/src/{mod}/{unit}.o')],
                    capture_output=True, text=True).stdout
ours = [l.split()[2] for l in nm.splitlines() if len(l.split()) == 3 and l.split()[1] in 'Tt']
p = ROOT / f'config/GHEE91/{mod}/symbols.txt'
t = p.read_text()
cur = sorted((int(m.group(2), 16), m.group(1))
             for m in re.finditer(r'^(\S+) = \.text:0x([0-9A-F]+); // type:function', t, re.M)
             if a0 <= int(m.group(2), 16) < a1)
if len(cur) != len(ours):
    sys.exit(f'function counts differ: symbols {len(cur)}, object {len(ours)}')
for (_, old), new in zip(cur, ours):
    if new.startswith('__sinit'):
        new = f'__sinit_{unit}_cpp'
    if old != new:
        t, k = re.subn(r'^%s = ' % re.escape(old), new + ' = ', t, flags=re.M)
        if k != 1:
            sys.exit(f'not renamed: {old}')
p.write_text(t)
