#!/usr/bin/env python3
# repdiff.py <old report.json> <new report.json>: list functions (and units' .text) whose
# fuzzy match went up or down, then "up N down M".
import json, sys


def load(p):
    r = json.load(open(p))
    d = {}
    for u in r['units']:
        for s in u.get('sections', []):
            if s.get('name') == '.text':
                d[(u['name'], '[.text]')] = s.get('fuzzy_match_percent', 0)
        for f in u.get('functions', []):
            d[(u['name'], f['name'])] = f.get('fuzzy_match_percent', 0)
    return d


a, b = load(sys.argv[1]), load(sys.argv[2])
up = down = 0
for k in sorted(b):
    if k not in a:
        continue
    x, y = a[k], b[k]
    if abs(x - y) < 1e-3:
        continue
    tag = 'UP  ' if y > x else 'DOWN'
    if y > x:
        up += 1
    else:
        down += 1
    print('%s %s %s %s -> %s %s' % (tag, k[0], k[1][:60], round(x, 3), round(y, 3), '(EXACT)' if y >= 100 else ''))
print('up %d down %d' % (up, down))
