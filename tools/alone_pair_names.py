#!/usr/bin/env python3
# Name a shared unit's alone functions after the client ones, by position.
#
# For a unit whose alone and client asm have the same functions in the same
# order and sizes, renames each alone function to the client name, except
# address names (fn_3_*, which tools/alone_aliases.py maps instead) and the
# static initializer (named __sinit_<Unit>_cpp, local). Refuses when the
# counts differ and warns when a size does.
#
# usage: tools/alone_pair_names.py CControllablePlayer [--prefix]
#   --prefix: pair only the leading functions both modules have
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def fns(mod, unit):
    out = []
    for line in (ROOT / f'build/GHEE91/{mod}/asm/{mod}/{unit}.s').read_text().splitlines():
        m = re.match(r'# \.text:\S+ \| 0x[0-9A-F]+ \| size: (0x[0-9A-F]+)', line)
        if m:
            size = m.group(1)
        m = re.match(r'\.fn (\S+?),', line)
        if m:
            out.append((m.group(1), size))
    return out


unit = sys.argv[1]
a, c = fns('alone', unit), fns('client', unit)
if '--prefix' in sys.argv:  # one module has extra trailing (weak) functions
    n = min(len(a), len(c))
    print(f'pairing the first {n} of {len(a)} alone and {len(c)} client functions')
    a, c = a[:n], c[:n]
if len(a) != len(c):
    sys.exit(f'{unit}: {len(a)} alone vs {len(c)} client functions; pair by hand (or --prefix)')
for x, y in zip(a, c):
    if x[1] != y[1]:
        print(f'warning: {y[0]} is {y[1]} in client but {x[1]} in alone (check the pairing)')
path = ROOT / 'config/GHEE91/alone/symbols.txt'
text = path.read_text()
n = 0
for (an, _), (cn, _) in zip(a, c):
    if an == cn or cn.startswith('fn_3_'):
        continue
    new = f'__sinit_{unit}_cpp' if cn.startswith('__sinit') else cn
    pat = re.compile(r'^%s = (.*)$' % re.escape(an), re.M)
    m = pat.search(text)
    if not m:
        print(f'not found: {an}')
        continue
    rest = m.group(1)
    if new.startswith('__sinit') and 'scope:local' not in rest:
        rest += ' scope:local'
    text = text[:m.start()] + f'{new} = {rest}' + text[m.end():]
    n += 1
path.write_text(text)
print(f'{unit}: renamed {n} alone functions')
