# twinport.py <client unit> <shared source basename> <module> <target unit>:
# builds <module>/<target unit> from src/shared/<folder>/<basename>.cpp. Writes the
# wrapper, include/<module>/<basename>.h (the client fn_3_/lbl_3_ names the
# source uses, paired operand by operand), and renames the target's symbols
# to the client's names by position (C++ names; address names stay).
import re, sys
from pathlib import Path
from alone_pairs import functions
args = [a for a in sys.argv[1:] if not a.startswith('--from=')]
srcmod = next((a[7:] for a in sys.argv[1:] if a.startswith('--from=')), 'client')
cu, base, mod, tu = args[:4]
D = {'client': '3', 'alone': '2', 'server': '4'}
d = D[mod]; sd = D[srcmod]
c = functions(srcmod, cu); t = functions(mod, tu)
import difflib
pairs = []
sm = difflib.SequenceMatcher(None, [x[1] for x in c], [x[1] for x in t], autojunk=False)
for op, i1, i2, j1, j2 in sm.get_opcodes():
    if op == 'equal' or (op == 'replace' and i2 - i1 == j2 - j1):
        pairs += list(zip(c[i1:i2], t[j1:j2]))
    else:
        print('// unpaired (%s): %s / %s' % (op, [x[0] for x in c[i1:i2]], [x[0] for x in t[j1:j2]]))
SYM = re.compile(r'\b((?:fn|lbl|jumptable)_[%s%s]_\w+)' % (sd, d))
m = {}
for (cn, _, ci), (tn, _, ti) in pairs:
    m.setdefault(cn, tn)
    if len(ci) == len(ti):
        for x, y in zip(ci, ti):
            xs, ys = SYM.findall(x), SYM.findall(y)
            if len(xs) == len(ys):
                for p, q in zip(xs, ys):
                    m.setdefault(p, q)
path = next(Path('src/shared').rglob(base + '.cpp')).as_posix()  # src/shared/<folder>/<base>.cpp
src = open(path).read()
used = sorted(set(re.findall(r'\b((?:fn|lbl)_%s_[0-9A-F_]+)\b' % sd, src)))
out = ['// The %s names of the %s names %s uses' % (mod, srcmod, path),
       '// (tools/units/twinport.py). Include under MODULE_%s.' % mod.upper()]
for u in used:
    out.append('#define %s %s' % (u, m[u]) if u in m else '// unmapped: %s' % u)
open('include/%s/%s.h' % (mod, base), 'w').write('\n'.join(out) + '\n')
open('src/%s/%s.cpp' % (mod, tu), 'w').write('// See %s.\n#include "%s"\n' % (path, path[4:]))
# rename: target symbol -> client name when the client name is not an address name
p = 'config/GHEE91/%s/symbols.txt' % mod
s = open(p).read()
n = 0
for (cn, _, _), (tn, _, _) in pairs:
    if cn == tn or re.match(r'fn_%s_' % sd, cn):
        continue
    new = cn.replace('_%s_cpp' % cu, '_%s_cpp' % tu)
    extra = ' scope:local' if new.startswith('__sinit') else ''
    s, k = re.subn(r'^%s = (.*)$' % re.escape(tn), lambda mm: new + ' = ' + mm.group(1) + extra, s, flags=re.M)
    n += k
open(p, 'w').write(s)
print('\n'.join(out)); print(n, 'renamed')
