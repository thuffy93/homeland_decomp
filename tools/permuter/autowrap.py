#!/usr/bin/env python3
# autowrap.py <path> <signature-start> <score-prefix> <mod[,mod]> <unit> [--pairs] [--only k,k]
# Generic "getter inline" search: wraps each member read (a->b, a.b, chains)
# and each call in the function body in a tiny template inline, one at a
# time (and with --pairs, two at a time among the improving ones), and scores
# every variant with fs.py in each module. Inlines change how MWCC numbers the
# value's virtual register, which moves register allocation.
#   B58Rd(x): returns x read through a reference (lvalues only)
#   B58Id(x): returns x passed by value
# Restores the file. Prints: variant  score-per-module.
import re, subprocess, sys, os, itertools
B = os.path.dirname(os.path.abspath(__file__))
path, start, fnpre, mods, unit = sys.argv[1:6]
mods = mods.split(',')
pairs = '--pairs' in sys.argv
raw = open(path, 'rb').read().decode('latin-1')
crlf = '\r\n' in raw
src = raw.replace('\r\n', '\n')
i = src.index(start)
j = src.index('{', i)
depth = 0
k = j
while True:
    c = src[k]
    if c == '{':
        depth += 1
    elif c == '}':
        depth -= 1
        if depth == 0:
            break
    k += 1
body_start, body_end = j + 1, k
body = src[body_start:body_end]
HELP = 'template <class T> inline T B58Rd(T& v) { return v; }\ntemplate <class T> inline T B58Id(T v) { return v; }\ntemplate <class T> inline const T B58Cv(T v) { return v; }\ntemplate <class T> inline const T B58Cr(const T& v) { return v; }\n'
# candidates
FLAV = os.environ.get('FLAV', 'Rd,Id,Cv,Cr').split(',')
cands = []
for m in re.finditer(r'(?<![\w.>&])((?:this|[A-Za-z_]\w*)(?:(?:->|\.)[A-Za-z_]\w*(?:\([^()]*\))?)+)', body):
    expr = m.group(1)
    s, e = m.span(1)
    after = body[e:e + 4]
    if re.match(r'\s*(=[^=]|\+\+|--|\+=|-=|\|=|&=|\^=|<<=|>>=)', after):
        continue
    if body[s - 1:s] == '&':
        continue
    # also every proper prefix ending at a field
    parts = list(re.finditer(r'(->|\.)', expr))
    for p in parts:
        sub_end = s + p.start()
        sub = body[s:sub_end]
        if '->' in sub or '.' in sub:
            if not sub.endswith(')'):
                for f in FLAV:
                    cands.append((s, sub_end, f))
    if expr.endswith(')'):
        cands.append((s, e, 'Id'))
        cands.append((s, e, 'Cv'))
    else:
        cands.append((s, e, 'Rd'))
        cands.append((s, e, 'Id'))
for m in re.finditer(r'(?<![\w.>])(m[A-Z]\w*)\b(?!\s*\()', body):
    s, e = m.span(1)
    after = body[e:e + 4]
    if re.match(r'\s*(=[^=]|\+\+|--|\+=|-=|\|=|&=|\^=|<<=|>>=|\.|->|\[)', after) or body[s - 1:s] == '&':
        continue
    for f in FLAV:
        cands.append((s, e, f))
# every call argument (by value: Id / Cv) unless it is a plain literal or name
if os.environ.get('ARGS', '1') == '1':
    for m in re.finditer(r'[A-Za-z_]\w*\s*\(', body):
        name = m.group(0).rstrip('( ')
        if name in ('if', 'while', 'for', 'switch', 'return', 'sizeof') or name.startswith('B58'):
            continue
        p = m.end()
        depth, argstart = 1, p
        args = []
        while p < len(body) and depth:
            ch = body[p]
            if ch in '([':
                depth += 1
            elif ch in ')]':
                depth -= 1
                if depth == 0:
                    args.append((argstart, p))
            elif ch == ',' and depth == 1:
                args.append((argstart, p))
                argstart = p + 1
            p += 1
        for s, e in args:
            t = body[s:e]
            ls = len(t) - len(t.lstrip())
            s2, e2 = s + ls, s + len(t.rstrip())
            a = body[s2:e2]
            if not a or re.fullmatch(r'-?(0x[0-9A-Fa-f]+|\d+(\.\d*)?f?|\w+|"[^"]*")', a) or a.startswith('&'):
                continue
            cands.append((s2, e2, 'Id'))
            cands.append((s2, e2, 'Cv'))
cands = sorted(set(cands))
def make(sel):
    b = body
    for s, e, kind in sorted(sel, reverse=True):
        b = b[:s] + 'B58%s(%s)' % (kind, b[s:e]) + b[e:]
    return src[:i] + HELP + src[i:body_start] + b + src[body_end:]
def score(text):
    open(path, 'wb').write((text.replace('\n', '\r\n') if crlf else text).encode('latin-1'))
    out = []
    for mod in mods:
        r = subprocess.run(['python3', B + '/fs.py', mod, unit, fnpre], capture_output=True, text=True)
        l = r.stdout.splitlines()
        out.append(float(l[0].split()[-1]) if r.returncode == 0 and l and l[0].split()[-1] != 'None' else -1.0)
    return out
try:
    base = score(src)
    print('base', base, len(cands)); sys.stdout.flush()
    res = []
    for c in cands:
        sc = score(make([c]))
        tag = '%s:%s' % (c[2], body[c[0]:c[1]])
        res.append((sc, c, tag))
        mark = ' *' if all(a >= b for a, b in zip(sc, base)) and sc != base else ''
        if os.environ.get('V') or mark or all(x == 100.0 for x in sc):
            print('%-50s %s%s' % (tag[:50], sc, mark)); sys.stdout.flush()
    if pairs:
        good = [r for r in res if sum(r[0]) > sum(base)]
        good.sort(key=lambda r: -sum(r[0]))
        good = good[:10]
        for a, b in itertools.combinations(good, 2):
            if a[1][:2] == b[1][:2] or (a[1][0] < b[1][1] and b[1][0] < a[1][1]):
                continue
            sc = score(make([a[1], b[1]]))
            print('PAIR %-30s + %-30s %s' % (a[2][:30], b[2][:30], sc)); sys.stdout.flush()
finally:
    open(path, 'wb').write(raw.encode('latin-1'))
