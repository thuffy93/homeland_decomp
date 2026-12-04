#!/usr/bin/env python3
# vrun.py <variants.py>: variants file defines MOD, UNIT, FN (score prefix), PATH,
# START/END (exact text delimiting the region to replace; region = START..END inclusive),
# and VARIANTS = [(name, text)] where text replaces the region. Restores the file.
import sys, subprocess, runpy
v = runpy.run_path(sys.argv[1])
path = v['PATH']
orig = open(path, 'rb').read().decode('latin-1')
s = orig.replace('\r\n', '\n')
crlf = '\r\n' in orig
W = lambda t: t.replace('\n', '\r\n') if crlf else t
i = s.index(v['START']); j = s.index(v['END'], i) + len(v['END'])
only = sys.argv[2:]
try:
    for name, text in v['VARIANTS']:
        if only and name not in only:
            continue
        open(path, 'wb').write(W(s[:i] + text + s[j:]).encode('latin-1'))
        r = subprocess.run(['python3', __import__('os').path.join(__import__('os').path.dirname(__import__('os').path.abspath(__file__)), 'fs.py'), v['MOD'], v['UNIT'], v['FN']], capture_output=True, text=True)
        lines = r.stdout.splitlines()
        if r.returncode or not lines:
            print('%-24s ERR %s' % (name, r.stdout[-600:].replace('\n', ' | ')))
            continue
        print('%-24s %s  ndiff=%d' % (name, lines[0].split()[-1], len(lines) - 1))
        if v.get("SHOW") or __import__("os").environ.get("SHOW"):
            print('\n'.join(lines[1:]))
        sys.stdout.flush()
finally:
    open(path, 'wb').write(orig.encode('latin-1'))
