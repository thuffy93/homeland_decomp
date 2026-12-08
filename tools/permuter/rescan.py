#!/usr/bin/env python3
# rescan.py <spec.py> [baseline.json]: try one source rewrite at every match, keeping each only
# when the full build still passes and the report has at least one function up and none down.
# The spec defines:
#   PATTERN  regex (re.M) over a source file (CRLF kept as is: use \r?\n)
#   REPL(m)  -> replacement text, or None to skip this match
#   FILES    optional list of files (default: every .c/.cpp under src)
#   ALL      optional: try matches in exact functions too (default: only non-exact ones)
# The baseline defaults to build/rb_base.json and is advanced after each kept change.
# Matches are tried bottom-up per file, so earlier offsets stay valid.
import json, os, re, runpy, shutil, subprocess, sys
spec = runpy.run_path(sys.argv[1])
base = sys.argv[2] if len(sys.argv) > 2 else 'build/rb_base.json'
os.chdir(subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip())
P = re.compile(spec['PATTERN'], re.M)
HDR = re.compile(r'(?m)^[A-Za-z].*?([\w:~]+)\([^;]*\)\s*(const\s*)?\{\s*$')
rep = json.load(open(base))
pct = {}
for u in rep['units']:
    for f in u.get('functions', []):
        pct.setdefault(f['name'], []).append(f.get('fuzzy_match_percent', 0))


def exact(fn):
    if '::' in fn:
        cls, meth = fn.rsplit('::', 1)
        cls = cls.split('::')[-1]
        pre = '%s__%d%s' % (meth, len(cls), cls)
    else:
        pre = fn + '__F'
    ps = [v for k, vs in pct.items() if k.startswith(pre) or k == fn for v in vs]
    return bool(ps) and min(ps) >= 100 and not fn.startswith('fn_')


files = spec.get('FILES') or [os.path.join(d, f) for d, _, fs in os.walk('src') for f in fs if f.endswith(('.c', '.cpp'))]
cands = []
for p in sorted(files):
    s = open(p, encoding='latin-1', newline='').read()
    heads = [(m.start(), m.group(1)) for m in HDR.finditer(s)]
    for m in P.finditer(s):
        if spec['REPL'](m) is None:
            continue
        fn = None
        for pos, name in heads:
            if pos < m.start():
                fn = name
        if not spec.get('ALL') and fn and exact(fn):
            continue
        cands.append((p, m.start()))
cands.sort(key=lambda t: (t[0], -t[1]))
print(len(cands), 'candidates', flush=True)
kept = 0
for p, pos in cands:
    s = open(p, encoding='latin-1', newline='').read()
    m = P.match(s, pos)
    if not m:
        print('MISS', p, pos, flush=True)
        continue
    open(p, 'w', encoding='latin-1', newline='').write(s[:m.start()] + spec['REPL'](m) + s[m.end():])
    subprocess.run('rm -f build/GHEE91/ok', shell=True)
    rc = subprocess.run('ninja >/dev/null 2>&1', shell=True).returncode
    out = subprocess.run(['python3', 'tools/permuter/repdiff.py', base, 'build/GHEE91/report.json'], capture_output=True, text=True).stdout
    ups = [l for l in out.split('\n') if l.startswith('UP') and '[.text]' not in l]
    downs = [l for l in out.split('\n') if l.startswith('DOWN')]
    keep = rc == 0 and ups and not downs
    print(p, s[:pos].count('\n') + 1, 'KEEP' if keep else 'drop', len(ups), len(downs), flush=True)
    for l in ups + downs:
        print('   ', l, flush=True)
    if keep:
        kept += 1
        shutil.copy('build/GHEE91/report.json', base)
    else:
        open(p, 'w', encoding='latin-1', newline='').write(s)
subprocess.run('ninja >/dev/null 2>&1', shell=True)
print('kept', kept, flush=True)
