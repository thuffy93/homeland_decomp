#!/usr/bin/env python3
# structgen.py <size> [name=off ...]: read "/* 0xOO */ T mXX;" lines (as
# globover.py --print writes them) on stdin and print a struct body with
# unkXX padding up to <size>. name=off renames the field at that offset.
import re, sys
size = int(sys.argv[1], 0)
ren = {int(a.split('=')[1], 0): a.split('=')[0] for a in sys.argv[2:]}
SZ = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 's32': 4, 'u32': 4, 'f32': 4}
pos = 0
for l in sys.stdin:
    m = re.match(r'\s*/\* 0x([0-9A-F]+) \*/ (.+?) (m\w+);', l)
    if not m: continue
    o = int(m.group(1), 16); t = m.group(2); n = ren.get(o, m.group(3))
    if o < pos: continue
    if o > pos: print('    /* 0x%02X */ u8 unk%X[0x%X];' % (pos, pos, o - pos))
    print('    /* 0x%02X */ %s %s;' % (o, t, n))
    pos = o + (4 if '*' in t else SZ.get(t, 4))
if pos < size: print('    /* 0x%02X */ u8 unk%X[0x%X];' % (pos, pos, size - pos))
