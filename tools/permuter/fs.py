#!/usr/bin/env python3
# Scores use functionRelocDiffs=none, the setting report.json is generated with (callee names ignored).
# fs.py <mod> <Unit> [symbol-prefix] (env OBJDIR=hvqm4 UMOD=start for lib units): rebuild one unit's object and print
# objdiff's per-function match (all functions, or the one starting with the
# prefix with its differing instructions).
import json, os, subprocess, sys, tempfile
mod, unit = sys.argv[1:3]
os.chdir(os.environ.get('HOMELAND_ROOT') or subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip())
import os
objdir = os.environ.get('OBJDIR', mod)
umod = os.environ.get('UMOD', mod)
pre = sys.argv[3] if len(sys.argv) > 3 else None
r = subprocess.run(['ninja', 'build/GHEE91/src/%s/%s.o' % (objdir, unit)], capture_output=True, text=True)
if r.returncode:
    print(r.stdout[-3000:]); sys.exit(1)
out = tempfile.mkstemp(suffix='.json')[1]  # per-run file: parallel runs don't race
subprocess.run(['build/tools/objdiff-cli', 'diff', '-c', 'functionRelocDiffs=none', '-p', '.', '-u', '%s/%s/%s' % (umod, objdir, unit), '-o', out] + ([] if pre is None else []),
               capture_output=True)
d = json.load(open(out))
rs = {s['name']: s for s in d['right']['symbols'] if s.get('name')}
for s in d['left']['symbols']:
    if s.get('kind') != 'SYMBOL_FUNCTION' and 'instructions' not in s:
        continue
    n = s.get('name', '')
    if pre and not n.startswith(pre):
        continue
    print('%-70s %s' % (n[:70], s.get('match_percent')))
    if pre:
        o = rs.get(n, {})
        for a, b in zip(s.get('instructions', []), o.get('instructions', [])):
            if a.get('diff_kind') or b.get('diff_kind'):
                print('   %-40s | %-40s %s' % (a.get('instruction', {}).get('formatted'), b.get('instruction', {}).get('formatted'), a.get('diff_kind') or b.get('diff_kind')))
os.remove(out)
