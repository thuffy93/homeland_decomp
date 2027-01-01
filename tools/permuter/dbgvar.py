#!/usr/bin/env python3
# dbgvar.py <variants.py> <variant-name|-> <mangled-fn> [N]: apply one vrun.py variant
# ('-' = the file as is), run tools/permuter/mwcc_debug.sh on it and print the GPR
# allocation order compactly (vreg -> reg, neighbour count, and the first
# PCode line defining the vreg). Restores the file. Env FPR=1 for floats.
import sys, subprocess, runpy, re, os
v = runpy.run_path(sys.argv[1])
name, fn = sys.argv[2], sys.argv[3]
path = os.path.abspath(v['PATH'])
orig = open(path, 'rb').read().decode('latin-1')
s = orig.replace('\r\n', '\n')
crlf = '\r\n' in orig
W = lambda t: t.replace('\n', '\r\n') if crlf else t
ROOT = os.environ.get('HOMELAND_ROOT') or subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
os.chdir(ROOT)
os.makedirs('build/permuter', exist_ok=True)
out = 'build/permuter/dbg_' + fn[:40]
try:
    if name != '-':
        i = s.index(v['START']); j = s.index(v['END'], i) + len(v['END'])
        text = dict(v['VARIANTS'])[name]
        open(path, 'wb').write(W(s[:i] + text + s[j:]).encode('latin-1'))
    unit = v.get('DBGUNIT', '%s/%s' % (v['MOD'], v['UNIT']))
    r = subprocess.run(['tools/permuter/mwcc_debug.sh', unit, fn, out], capture_output=True, text=True)
    if r.returncode:
        print(r.stdout[-2000:], r.stderr[-2000:])
finally:
    open(path, 'wb').write(orig.encode('latin-1'))
kind = 'fpr' if os.environ.get('FPR') else 'gpr'
files = sorted(f for f in os.listdir(out) if f.startswith('regalloc-%s-pass-' % kind) and f.endswith('assigned.txt'))
pc = open(out + '/' + [f for f in os.listdir(out) if 'before-regalloc' in f][0]).read().splitlines()
pre = 'f' if kind == 'fpr' else 'r'
def defline(vr):
    for l in pc:
        m = re.match(r'\s*(\d*)\s+(\S+)\s+(\S+?)[,\s]', l)
        if m and re.match(r'%s%s\b' % (pre, vr[1:]), m.group(3)):
            return l.strip()
    return ''
for f in files[-1:]:
    txt = open(out + '/' + f).read()
    for m in re.finditer(r'^(%s\d+) -> (\S+)(.*)\n(?:.*\n)*?\s+neighbors: (\d+)' % pre, txt, re.M):
        vr, reg, extra, n = m.groups()
        if reg in ('r0',) and int(n) < 6:
            continue
        print('%-5s -> %-4s n=%-3s %-14s %s' % (vr, reg, n, extra.strip()[:14], defline(vr)[:60]))
