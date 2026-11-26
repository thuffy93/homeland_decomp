# twinport.py <client unit> <shared source basename> <module> <target unit>:
# builds <module>/<target unit> from src/shared/<basename>.cpp. Writes the
# wrapper, include/<module>/<basename>.h (the client fn_3_/lbl_3_ names the
# source uses, paired operand by operand), and renames the target's symbols
# to the client's names by position (C++ names; address names stay).
import re, sys
sys.path.insert(0, 'tools')
from alone_pairs import functions
cu, base, mod, tu = sys.argv[1:5]
d = {'alone': '2', 'server': '4'}[mod]
c = functions('client', cu); t = functions(mod, tu)
assert [x[1] for x in c] == [x[1] for x in t], 'sizes differ'
SYM = re.compile(r'\b((?:fn|lbl|jumptable)_[3%s]_\w+)' % d)
m = {}
for (cn, _, ci), (tn, _, ti) in zip(c, t):
    m.setdefault(cn, tn)
    if len(ci) == len(ti):
        for x, y in zip(ci, ti):
            xs, ys = SYM.findall(x), SYM.findall(y)
            if len(xs) == len(ys):
                for p, q in zip(xs, ys):
                    m.setdefault(p, q)
src = open('src/shared/%s.cpp' % base).read()
used = sorted(set(re.findall(r'\b((?:fn|lbl)_3_[0-9A-F_]+)\b', src)))
out = ['// The %s names of the client names src/shared/%s.cpp uses' % (mod, base),
       '// (tools/twinport.py). Include under MODULE_%s.' % mod.upper()]
for u in used:
    out.append('#define %s %s' % (u, m[u]) if u in m else '// unmapped: %s' % u)
open('include/%s/%s.h' % (mod, base), 'w').write('\n'.join(out) + '\n')
open('src/%s/%s.cpp' % (mod, tu), 'w').write('// See src/shared/%s.cpp.\n#include "shared/%s.cpp"\n' % (base, base))
# rename: target symbol -> client name when the client name is not an address name
p = 'config/GHEE91/%s/symbols.txt' % mod
s = open(p).read()
n = 0
for (cn, _, _), (tn, _, _) in zip(c, t):
    if cn == tn or re.match(r'fn_3_', cn):
        continue
    new = cn.replace('_%s_cpp' % cu, '_%s_cpp' % tu)
    extra = ' scope:local' if new.startswith('__sinit') else ''
    s, k = re.subn(r'^%s = (.*)$' % re.escape(tn), lambda mm: new + ' = ' + mm.group(1) + extra, s, flags=re.M)
    n += k
open(p, 'w').write(s)
print('\n'.join(out)); print(n, 'renamed')
