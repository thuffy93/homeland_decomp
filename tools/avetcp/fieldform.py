#!/usr/bin/env python3
# fieldform.py <unit> <fn>...: switch the named functions' FIELD() uses to
# FIELD_B(), the byte-offset form (*(T *)((s8 *)p + off)), and make sure
# the unit defines both forms: FIELD indexes a typed pointer
# (p)[off / sizeof(T)], which compiles as base+displacement, and FIELD_B
# keeps m2c's pointer arithmetic for functions that score better with it.
import re, sys
unit, fns = sys.argv[1], sys.argv[2:]
p = 'src/avetcp/%s.c' % unit
s = open(p).read()
IDX = '#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])'
BYTE = '#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))'
s = re.sub(r'^#define FIELD\(expr, type_ptr, offset\) .*$', IDX, s, count=1, flags=re.M)
if BYTE not in s:
    s = s.replace(IDX, IDX + '\n' + BYTE, 1)
for fn in fns:
    m = re.search(r'^[A-Za-z_][^\n;=(]*\b%s\([^;{]*\)\s*\{' % re.escape(fn), s, re.M)
    if not m:
        print('not found:', fn); continue
    i = m.end(); depth = 1
    while depth:
        depth += {'{': 1, '}': -1}.get(s[i], 0); i += 1
    body = s[m.start():i].replace('FIELD(', 'FIELD_B(')
    s = s[:m.start()] + body + s[i:]
open(p, 'w').write(s)
print('ok')
