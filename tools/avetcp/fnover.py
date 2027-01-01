#!/usr/bin/env python3
# fnover.py <unit> <fn> [min_uses]: in one function of src/avetcp/<unit>.c,
# give each base expression with >= min_uses (default 4) FIELD()/FIELD_B()
# accesses a typed overlay struct (typedef'd just before the function,
# members mXX at their offsets, unkXX padding), and rewrite those accesses
# as ((Ov *)(base))->mXX. Real struct members address as base+displacement,
# where FIELD's pointer arithmetic makes the compiler hoist each field's
# address into its own saved register (docs/libraries/avetcp.md, polish pass 3).
# Offsets whose field would overlap another stay FIELD().
import re, sys
from collections import Counter, defaultdict
unit, fn = sys.argv[1], sys.argv[2]
minu = int(sys.argv[3]) if len(sys.argv) > 3 else 4
p = 'src/avetcp/%s.c' % unit
s = open(p).read()
m = re.search(r'^[A-Za-z_][^\n;=(]*\b%s\([^;{]*\)\s*\{' % re.escape(fn), s, re.M)
if not m:
    sys.exit('not found')
i = m.end(); d = 1
while d:
    d += {'{': 1, '}': -1}.get(s[i], 0); i += 1
start, end = m.start(), i
body = s[start:end]
SZ = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 's32': 4, 'u32': 4, 'f32': 4, 'f64': 8}
def accesses(text):
    out = []
    for mm in re.finditer(r'FIELD(_B)?\(', text):
        j = mm.end(); dep = 1; parts = []; cur = ''
        while dep and j < len(text):
            c = text[j]
            if c == '(':
                dep += 1
            elif c == ')':
                dep -= 1
                if not dep:
                    break
            if c == ',' and dep == 1:
                parts.append(cur); cur = ''
            else:
                cur += c
            j += 1
        parts.append(cur)
        if len(parts) == 3:
            try:
                out.append((mm.start(), j + 1, parts[0].strip(), parts[1].strip(), int(parts[2].strip(), 0)))
            except ValueError:
                pass
    return out
acc = accesses(body)
bybase = defaultdict(list)
for a in acc:
    bybase[a[2]].append(a)
typedefs = []; reps = []
k = 0
for base, lst in bybase.items():
    if len(lst) < minu or not re.match(r'^[A-Za-z_]\w*$', base):
        continue
    types = defaultdict(Counter)
    for a in lst:
        types[a[4]][a[3]] += 1
    pick = {o: c.most_common(1)[0][0] for o, c in types.items()}
    name = 'Ov_%s_%d' % (fn, k); k += 1
    fields = []; pos = 0; have = set()
    for o in sorted(pick):
        if '(' in pick[o]:
            continue  # function-pointer fields stay FIELD()
        t = pick[o][:pick[o].rindex('*')].strip()
        sz = 4 if '*' in t else SZ.get(t, 4)
        if o < pos:
            continue
        if o > pos:
            fields.append('    u8 unk%X[0x%X];' % (pos, o - pos))
        fields.append('    %s m%X;' % (t, o)); have.add(o); pos = o + sz
    typedefs.append('typedef struct %s {\n%s\n} %s;\n' % (name, '\n'.join(fields), name))
    for a in lst:
        if a[4] in have:
            f = '((%s *)(%s))->m%X' % (name, base, a[4])
            reps.append((a[0], a[1], f if a[3] == pick[a[4]] else '(*(%s)&%s)' % (a[3], f)))
for a0, a1, r in sorted(reps, reverse=True):
    body = body[:a0] + r + body[a1:]
s = s[:start] + ''.join(typedefs) + body + s[end:]
open(p, 'w').write(s)
print('%s: %d bases, %d accesses' % (fn, len(typedefs), len(reps)))
