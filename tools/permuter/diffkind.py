#!/usr/bin/env python3
# diffkind.py <tsv>: classify each listed function's diff. The TSV has unit, symbol, percent, size
# per line (as build/scratch/lanefns.py prints). Prints unit, symbol, percent, number of differing
# instructions and the kinds: 'slot' (only r1 offsets differ), 'reg' (only registers), 'other'.
# Pure 'slot' functions are stack-layout misses (see docs/guides/permuter.md); pure 'reg' ones suit the permuter.
import json, subprocess, sys, tempfile, re, os, collections
rows_path = os.path.abspath(sys.argv[1])
os.chdir(os.environ.get('HOMELAND_ROOT') or subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip())
rows = [l.rstrip('\n').split('\t') for l in open(rows_path) if l.strip()]
byunit = collections.defaultdict(list)
for u, f, p, s in rows:
    byunit[u].append(f)
for u, fs in byunit.items():
    out = tempfile.mkstemp(suffix='.json')[1]
    subprocess.run(['build/tools/objdiff-cli', 'diff', '-c', 'functionRelocDiffs=none', '-p', '.', '-u', u, '-o', out], capture_output=True)
    try:
        d = json.load(open(out))
    except Exception:
        continue
    rs = {s['name']: s for s in d['right']['symbols'] if s.get('name')}
    for s in d['left']['symbols']:
        n = s.get('name')
        if n not in fs:
            continue
        o = rs.get(n, {})
        kinds = set()
        cnt = 0
        for a, b in zip(s.get('instructions', []), o.get('instructions', [])):
            k = a.get('diff_kind') or b.get('diff_kind')
            if not k:
                continue
            cnt += 1
            fa = a.get('instruction', {}).get('formatted', '') or ''
            fb = b.get('instruction', {}).get('formatted', '') or ''
            if k != 'DIFF_ARG_MISMATCH':
                kinds.add('other')
                continue
            ta = re.split(r'[ ,()]+', fa)
            tb = re.split(r'[ ,()]+', fb)
            if len(ta) != len(tb):
                kinds.add('other')
                continue
            dif = [(x, y) for x, y in zip(ta, tb) if x != y]
            if all(re.fullmatch(r'[rf]\d+', x) and re.fullmatch(r'[rf]\d+', y) for x, y in dif):
                kinds.add('reg')
            elif 'r1' in ta and all(re.fullmatch(r'-?0x[0-9a-f]+|\d+', x) for x, y in dif):
                kinds.add('slot')
            else:
                kinds.add('other')
        print('%s\t%s\t%s\t%d\t%s' % (u, n, s.get('match_percent'), cnt, ','.join(sorted(kinds))))
    os.remove(out)
