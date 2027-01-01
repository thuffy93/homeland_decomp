# twindata.py <client unit> <basename> <module> <target unit>: adds to
# include/<module>/<basename>.h the client lbl_3_ names still unmapped,
# by their offset in the unit's section (the twin's layout must match).
import re, sys
from pathlib import Path
cu, base, mod, tu = sys.argv[1:5]
d = {'alone': '2', 'server': '4'}[mod]
def ranges(m, unit):
    t = open('config/GHEE91/%s/splits.txt' % m).read()
    blk = re.search(r'^%s/%s\.cpp:\n((?:\t.*\n)+)' % (m, unit), t, re.M).group(1)
    return {mm.group(1): (int(mm.group(2), 16), int(mm.group(3), 16))
            for mm in re.finditer(r'\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', blk)}
cr, tr = ranges('client', cu), ranges(mod, tu)
def syms(m):
    out = {}
    for l in open('config/GHEE91/%s/symbols.txt' % m):
        mm = re.match(r'^(\S+) = (\.\w+):0x([0-9A-F]+);', l)
        if mm: out.setdefault(mm.group(2), {})[int(mm.group(3), 16)] = mm.group(1)
    return out
cs, ts = syms('client'), syms(mod)
h = 'include/%s/%s.h' % (mod, base)
txt = open(h).read()
src = open(next(Path('src/shared').rglob(base + '.cpp')).as_posix()).read()
used = sorted(set(re.findall(r'\b(lbl_3_[0-9A-Za-z_]+)\b', src)))
add = []
for u in used:
    if re.search(r'#define %s ' % u, txt): continue
    for sec, (a, b) in cr.items():
        hit = [o for o, n in cs.get(sec, {}).items() if n == u and a <= o < b]
        if hit and sec in tr:
            off = hit[0] - a
            n = ts.get(sec, {}).get(tr[sec][0] + off)
            if n: add.append('#define %s %s' % (u, n))
            else: add.append('// unmapped: %s' % u)
txt = re.sub(r'// unmapped: (\S+)\n', lambda mm: '' if any(x.startswith('#define %s ' % mm.group(1)) for x in add) else mm.group(0), txt)
open(h, 'w').write(txt + '\n'.join(add) + '\n')
print(len(add), 'data names added')
