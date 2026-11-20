#!/usr/bin/env python3
"""nearlist.py <alone unit> <server unit> <inc>: functions of the inc below 100%."""
import json, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
au, su, inc = sys.argv[1:4]
names = set(re.findall(r'^\S[^\n]* (\w+)\(', (ROOT / inc).read_text(), re.M))
r = json.load(open(ROOT / 'build/GHEE91/report.json'))
res = {}
for u in r['units']:
    if u['name'] in (f'alone/alone/{au}', f'server/server/{su}'):
        for f in u.get('functions', []):
            b = f['name'].split('__')[0]
            if b in names:
                res.setdefault(f['name'], {})[u['name'][0]] = f.get('fuzzy_match_percent', 0)
for n, v in sorted(res.items(), key=lambda kv: -max(kv[1].values())):
    if min(v.values()) < 100:
        print(n, ' '.join(f'{k}={x:.1f}' for k, x in sorted(v.items())))
