#!/usr/bin/env python3
# newsize.py [unit-substring ...]: find operator-new calls whose size argument
# (the `li r3, N` just before a `bl __nw__*`) differs between the original and
# our object. A wrong size is a memory bug in the full-source build even when
# objdiff scores the function well (e.g. a local class declaration missing
# members). Run after a normal build, from anywhere in the repo.
# Prints: unit  function  [original sizes]  [our sizes]
# An empty list on one side usually means the size was not loaded right
# before the call (scheduling); check those by hand.
import json, os, re, subprocess, sys, concurrent.futures as cf

ROOT = os.environ.get('HOMELAND_ROOT') or subprocess.run(
    ['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
os.chdir(ROOT)
OUT = 'build/newsize'
os.makedirs(OUT, exist_ok=True)
filters = sys.argv[1:]
report = json.load(open('build/GHEE91/report.json'))
units = [u['name'] for u in report['units']
         if any(f.get('fuzzy_match_percent', 100) < 100 for f in u.get('functions', []))
         and (not filters or any(f in u['name'] for f in filters))]


def sizes(sym, syms):
    res, last = [], None
    for x in sym['instructions']:
        ins = x.get('instruction')
        if not ins:
            continue
        t = ins.get('formatted', '')
        m = re.match(r'li r3, (-?0x[0-9a-f]+|-?\d+)$', t)
        if m:
            last = int(m.group(1), 0)
            continue
        if t.startswith('bl '):
            rel = ins.get('relocation')
            name = syms[rel['target_symbol']].get('name', '') if rel else ''
            if name.startswith('__nw__'):
                res.append(last)
            last = None
        elif re.match(r'\S+ r3,', t):
            last = None
    return res


def one(name):
    o = os.path.join(OUT, name.replace('/', '__') + '.json')
    subprocess.run(['build/tools/objdiff-cli', 'diff', '-p', '.', '-u', name, '-o', o], capture_output=True)
    try:
        d = json.load(open(o))
    except Exception:
        return []
    if 'left' not in d or 'right' not in d:
        return []
    L, R = d['left']['symbols'], d['right']['symbols']
    rs = {s['name']: s for s in R if s.get('name')}
    out = []
    for a in L:
        if 'instructions' not in a or (a.get('match_percent') or 0) >= 100:
            continue
        b = rs.get(a.get('name'))
        if not b or 'instructions' not in b:
            continue
        sa, sb = sizes(a, L), sizes(b, R)
        if sa != sb:
            out.append((name, a['name'], sa, sb))
    return out


with cf.ThreadPoolExecutor(8) as ex:
    for rows in ex.map(one, units):
        for row in rows:
            print(*row, flush=True)
