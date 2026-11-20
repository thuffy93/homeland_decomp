#!/usr/bin/env python3
"""Change parameter types of drafted functions and follow the symbol renames.

usage: retype.py <alone unit> <server unit> <source file> <from>=<to>[,...] <name>...

Rewrites the parameter types in each named function's definition line (e.g.
s8=int,s16=int), rebuilds the alone object, reads the new mangled names
from it, renames the old ones in both modules' symbols.txt, rebuilds, and
prints each function's match before and after. Changes that make a function
worse are reverted.
"""
import json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
au, su, src = sys.argv[1:4]
subst = dict(x.split('=') for x in sys.argv[4].split(','))
names = sys.argv[5:]
SRC = ROOT / src
SYMS = [ROOT / f'config/GHEE91/{m}/symbols.txt' for m in ('alone', 'server')]


def report():
    subprocess.run(['ninja'], cwd=ROOT, capture_output=True)
    r = json.load(open(ROOT / 'build/GHEE91/report.json'))
    out = {}
    for u in r['units']:
        if u['name'] in (f'alone/alone/{au}', f'server/server/{su}'):
            for f in u.get('functions', []):
                out.setdefault(f['name'].split('__')[0], {})[u['name'][0]] = (f['name'], f.get('fuzzy_match_percent', 0))
    return out


def mangled():
    r = subprocess.run([str(ROOT / 'build/binutils/powerpc-eabi-nm'), str(ROOT / f'build/GHEE91/src/alone/{au}.o')],
                       capture_output=True, text=True)
    return {l.split()[2].split('__F')[0]: l.split()[2] for l in r.stdout.splitlines() if len(l.split()) == 3}


before = report()
text0 = SRC.read_text()
syms0 = [p.read_text() for p in SYMS]
text = text0
for n in names:
    m = re.search(r'^(\S[^\n]* %s\()([^)]*)(\) \{)' % re.escape(n), text, re.M)
    if not m:
        print('not found', n)
        continue
    ps = ', '.join(' '.join(subst.get(w, w) for w in p.split(' ')) for p in m.group(2).split(', ')) if m.group(2) else ''
    text = text[:m.start(2)] + ps + text[m.end(2):]
SRC.write_text(text)
subprocess.run(['ninja', f'build/GHEE91/src/alone/{au}.o'], cwd=ROOT, capture_output=True)
new = mangled()
for p, s0 in zip(SYMS, syms0):
    s = s0
    for n in names:
        old = before.get(n, {}).get('a', (None,))[0]
        if old and n in new and new[n] != old:
            s = re.sub(r'^%s = ' % re.escape(old), new[n] + ' = ', s, flags=re.M)
    p.write_text(s)
after = report()
worse = []
for n in names:
    b = max(v[1] for v in before.get(n, {}).values()) if n in before else 0
    a = max(v[1] for v in after.get(n, {}).values()) if n in after else 0
    print(f'{n}: {b:.1f} -> {a:.1f}  ' + ' '.join(f'{k}={v[1]:.1f}' for k, v in after.get(n, {}).items()))
    if a < b:
        worse.append(n)
if worse:
    print('reverting all (worse:', worse, ')')
    SRC.write_text(text0)
    for p, s0 in zip(SYMS, syms0):
        p.write_text(s0)
    subprocess.run(['ninja'], cwd=ROOT, capture_output=True)
