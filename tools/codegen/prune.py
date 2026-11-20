#!/usr/bin/env python3
"""prune.py <alone unit> <server unit> <inc file>: drop functions below 100%.

Removes each function in the .m2c.inc that matches in neither module and
restores its symbols (both modules) to their names at HEAD.
"""
import json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
au, su, inc = sys.argv[1:4]
INC = ROOT / inc
subprocess.run(['ninja'], cwd=ROOT, capture_output=True)
r = json.load(open(ROOT / 'build/GHEE91/report.json'))
best = {}
for u in r['units']:
    if u['name'] in (f'alone/alone/{au}', f'server/server/{su}'):
        for f in u.get('functions', []):
            b = f['name'].split('__')[0]
            best[b] = max(best.get(b, 0), f.get('fuzzy_match_percent', 0))
text = INC.read_text()
blocks = re.split(r'(?m)^(?=\S[^\n]*\) \{$)', text)
keep = [blocks[0]]
dropped = []
for b in blocks[1:]:
    m = re.match(r'\S[^\n]* (\w+)\(', b)
    if m and best.get(m.group(1), 0) < 100:
        dropped.append(m.group(1))
    else:
        keep.append(b)
INC.write_text(''.join(keep))
for mod in ('alone', 'server'):
    path = ROOT / f'config/GHEE91/{mod}/symbols.txt'
    head = subprocess.run(['git', 'show', f'HEAD:config/GHEE91/{mod}/symbols.txt'], cwd=ROOT, capture_output=True, text=True).stdout
    byaddr = {}
    for l in head.splitlines():
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
        if m:
            byaddr[m.group(2)] = m.group(1)
    t = path.read_text()
    for n in dropped:
        m = re.search(r'^(%s__\S*) = \.text:0x([0-9A-F]+);' % re.escape(n), t, re.M)
        if m and m.group(2) in byaddr:
            t = t.replace(m.group(1) + ' = ', byaddr[m.group(2)] + ' = ', 1)
    path.write_text(t)
print('dropped', len(dropped), dropped)
