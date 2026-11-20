#!/usr/bin/env python3
"""handrename.py <alone unit> <server unit> <alone addr>=<our base name> ...

Renames hand-written functions in both modules: the alone symbol at each
address and its server twin (same position in the unit) get the mangled
name the alone object has for <our base name> (Class::Name as Name__5Class).
"""
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
au, su = sys.argv[1:3]
want = {int(a, 16): n for a, n in (x.split('=') for x in sys.argv[3:])}
nm = subprocess.run([str(ROOT / 'build/binutils/powerpc-eabi-nm'), str(ROOT / f'build/GHEE91/src/alone/{au}.o')],
                    capture_output=True, text=True).stdout
ours = [l.split()[2] for l in nm.splitlines() if len(l.split()) == 3 and l.split()[1] in 'Tt']


def fns(mod, unit):
    return [l.split()[1].rstrip(',') for l in open(ROOT / f'build/GHEE91/{mod}/asm/{mod}/{unit}.s') if l.startswith('.fn ')]


a, s = fns('alone', au), fns('server', su)
if len(a) != len(s):
    sys.exit('function counts differ')
syms = {}
for l in open(ROOT / 'config/GHEE91/alone/symbols.txt'):
    m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
    if m:
        syms[m.group(1)] = int(m.group(2), 16)
ren = {'alone': {}, 'server': {}}
for an, sn in zip(a, s):
    addr = syms.get(an)
    if addr not in want:
        continue
    base = want[addr]
    match = [o for o in ours if o == base or o.startswith(base + '__')]
    if len(match) != 1:
        print('no unique symbol for', base, match)
        continue
    ren['alone'][an] = match[0]
    ren['server'][sn] = match[0]
for mod in ('alone', 'server'):
    p = ROOT / f'config/GHEE91/{mod}/symbols.txt'
    t = p.read_text()
    for old, new in ren[mod].items():
        t, n = re.subn(r'^%s = ' % re.escape(old), new + ' = ', t, flags=re.M)
        if n != 1:
            print('not renamed', mod, old)
    p.write_text(t)
print('renamed', len(ren['alone']))
