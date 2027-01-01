#!/usr/bin/env python3
# Name a shared unit's alone functions after the client ones.
#
# Pairs the unit's functions (tools/units/alone_pairs.py: by position, or by
# aligned sizes with --align) and renames each alone function to the client
# name, except address names (fn_3_*, which tools/units/alone_aliases.py maps
# instead) and the static initializer (named __sinit_<Unit>_cpp, local).
# Warns where a pair's sizes differ.
#
# usage: tools/units/alone_pair_names.py CControllablePlayer [--align] [--prefix]
#            [--skip-client N] [--extra alone_name=client_name ...]
#            [--client-unit U --alone-unit V]  (units named differently)
import argparse, re

from alone_pairs import ROOT, pairs

ap = argparse.ArgumentParser()
ap.add_argument('unit')
ap.add_argument('--client-unit')  # when the two modules' unit names differ
ap.add_argument('--alone-unit')
ap.add_argument('--align', action='store_true')
ap.add_argument('--prefix', action='store_true')
ap.add_argument('--skip-client', type=int, default=0)
ap.add_argument('--extra', nargs='*', default=[])
a = ap.parse_args()
ps = []
for (cn, cs, _), (an, as_, _) in pairs(a.client_unit or a.unit, a.alone_unit or a.unit, a.align, a.skip_client, a.prefix):
    if cs != as_:
        print(f'warning: {cn} is {cs} in client but {as_} in alone (check the pairing)')
    ps.append((an, cn))
ps += [tuple(e.split('=')) for e in a.extra]
path = ROOT / 'config/GHEJ91/alone/symbols.txt'
text = path.read_text()
n = 0
for an, cn in ps:
    if an == cn or cn.startswith('fn_3_'):
        continue
    new = f'__sinit_{a.unit}_cpp' if cn.startswith('__sinit') else cn
    m = re.search(r'^%s = (.*)$' % re.escape(an), text, re.M)
    if not m:
        print(f'not found: {an}')
        continue
    rest = m.group(1)
    if new.startswith('__sinit') and 'scope:local' not in rest:
        rest += ' scope:local'
    text = text[:m.start()] + f'{new} = {rest}' + text[m.end():]
    n += 1
path.write_text(text)
print(f'{a.unit}: renamed {n} alone functions')
