#!/usr/bin/env python3
# vall.py <variants.py> [names...]: like vrun.py, but prints every function of the unit under 100%
# for each variant, with the summed loss: for changes that touch several functions (a shared
# inline helper). MODS = [...] scores several modules (UNITS = {mod: unit} if the names differ).
import sys, subprocess, runpy, os
v = runpy.run_path(sys.argv[1])
path = v['PATH']
orig = open(path, 'rb').read().decode('latin-1')
s = orig.replace('\r\n', '\n')
crlf = '\r\n' in orig
W = lambda t: t.replace('\n', '\r\n') if crlf else t
i = s.index(v['START']); j = s.index(v['END'], i) + len(v['END'])
only = sys.argv[2:]
FS = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fs.py')
try:
    for name, text in v['VARIANTS']:
        if only and name not in only:
            continue
        open(path, 'wb').write(W(s[:i] + text + s[j:]).encode('latin-1'))
        res = []
        for mod in v.get('MODS', [v['MOD']]):
            r = subprocess.run(['python3', FS, mod, v['UNIT'] if mod == v['MOD'] else v.get('UNITS', {}).get(mod, v['UNIT'])], capture_output=True, text=True)
            if r.returncode:
                res.append('ERR')
                continue
            miss = []
            for l in r.stdout.splitlines():
                p = l.split()
                try:
                    pct = float(p[-1])
                except Exception:
                    continue
                if pct < 100:
                    miss.append((p[0], pct))
            tot = sum(100 - p for _, p in miss)
            res.append('%s:n=%d loss=%.3f %s' % (mod, len(miss), tot, ' '.join('%s=%.2f' % (n[:14], p) for n, p in miss)))
        print('%-14s %s' % (name, ' | '.join(res)))
        sys.stdout.flush()
finally:
    open(path, 'wb').write(orig.encode('latin-1'))
