#!/usr/bin/env python3
# overlay.py <unit> [--align]: list a unit's FIELD(base, T *, off) accesses
# grouped by base expression (offset, type, count), to infer struct
# overlays. --align reports accesses whose offset isn't a multiple of the
# type's size (those can't use the indexed FIELD form).
import re, sys
from collections import defaultdict
unit = sys.argv[1]
src = open('src/avetcp/%s.c' % unit).read()
SIZES = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 's32': 4, 'u32': 4, 'f32': 4, 'f64': 8}
acc = defaultdict(lambda: defaultdict(int))
bad = []
# FIELD(base, T *, off): base may contain parentheses; parse by depth
for m in re.finditer(r'FIELD\(', src):
    i = m.end(); depth = 1; parts = []; cur = ''
    while depth and i < len(src):
        c = src[i]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if not depth:
                break
        if c == ',' and depth == 1:
            parts.append(cur); cur = ''
        else:
            cur += c
        i += 1
    parts.append(cur)
    if len(parts) != 3 or 'define' in src[max(0, m.start() - 20):m.start()]:
        continue
    base, typ, off = (p.strip() for p in parts)
    try:
        o = int(off, 0)
    except ValueError:
        continue
    t = typ.replace('*', '').strip()
    acc[base][(o, typ)] += 1
    sz = SIZES.get(t, 4 if typ.count('*') > 1 or t.endswith('*') else None)
    if sz and o % sz:
        bad.append((base, o, typ))
if '--align' in sys.argv:
    print(len(bad), 'unaligned')
    for b in bad[:40]:
        print('  ', b)
    sys.exit()
for base in sorted(acc, key=lambda b: -sum(acc[b].values())):
    print('%s  (%d uses)' % (base, sum(acc[base].values())))
    for (o, typ), n in sorted(acc[base].items()):
        print('    0x%-5X %-10s x%d' % (o, typ, n))
