#!/usr/bin/env python3
# apply1.py <spec.py> <variant>: write one var.py variant into the source (no build).
import os, runpy, subprocess, sys
root = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
sys.argv = [sys.argv[0], sys.argv[1], sys.argv[2]]
v = runpy.run_path(os.path.join(root, 'tools/permuter/var.py'), run_name='var')
spec, name = v['spec'], sys.argv[2]
new, err = v['apply'](v['base'], spec['VARIANTS'][name], name)
if err:
    print(err)
    sys.exit(1)
open(v['P'], 'w', encoding='latin-1', newline='').write(new)
print('applied', name)
