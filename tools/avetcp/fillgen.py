# fillgen.py <unit> <fn>...: C for straight-line "store constants into *arg0"
# functions, from the asm: each store becomes *(T*)(p + off) = value in the
# original order. Globals by their labels. Prints to stdout.
import re, sys
unit = sys.argv[1]
src = open('build/GHEE91/asm/avetcp/%s.s' % unit).read()
W = {'stw': 'u32', 'sth': 'u16', 'stb': 'u8', 'lwz': 'u32', 'lhz': 'u16', 'lha': 's16', 'lbz': 'u8'}
for fn in sys.argv[2:]:
    m = re.search(r'\.fn %s,.*?\n(.*?)\.endfn' % fn, src, re.S)
    L = [re.sub(r'^/\*.*?\*/\s*', '', l).strip() for l in m.group(1).splitlines() if l.strip()]
    reg = {'r3': 'p'}
    out = []
    ret = None
    for l in L:
        mm = re.match(r'li (r\d+), (-?0x[0-9a-f]+|-?\d+)$', l)
        if mm: reg[mm.group(1)] = str(int(mm.group(2), 0)) if not mm.group(2).startswith('0x') else mm.group(2); continue
        mm = re.match(r'li (r\d+), (\w+)@sda21$', l)
        if mm: reg[mm.group(1)] = '(u8*)%s' % mm.group(2); continue
        mm = re.match(r'lis (r\d+), (\w+)@ha$', l)
        if mm: reg[mm.group(1)] = ('ha', mm.group(2)); continue
        mm = re.match(r'lis (r\d+), (0x[0-9a-f]+)$', l)
        if mm: reg[mm.group(1)] = '(%s << 16)' % mm.group(2); continue
        mm = re.match(r'addi (r\d+), (r\d+), (\w+)@l$', l)
        if mm: reg[mm.group(1)] = '(u8*)%s' % mm.group(3); continue
        mm = re.match(r'addi (r\d+), (r\d+), (-?0x[0-9a-f]+)$', l)
        if mm:
            b = reg.get(mm.group(2), '?')
            reg[mm.group(1)] = '(%s + %s)' % (b, mm.group(3)) if not isinstance(b, tuple) else '?'
            continue
        mm = re.match(r'(lwz|lhz|lha|lbz) (r\d+), (\w+)@(?:l|sda21)\((r\d+)\)$', l)
        if mm: reg[mm.group(2)] = '*(%s*)%s' % (W[mm.group(1)], mm.group(3)); continue
        mm = re.match(r'(lwz|lhz|lha|lbz) (r\d+), (-?0x[0-9a-f]+)\((r\d+)\)$', l)
        if mm:
            b = reg.get(mm.group(4), '?')
            reg[mm.group(2)] = '*(%s*)(%s + %s)' % (W[mm.group(1)], b, mm.group(3)); continue
        mm = re.match(r'(stw|sth|stb) (r\d+), (-?0x[0-9a-f]+)\((r\d+)\)$', l)
        if mm:
            b = reg.get(mm.group(4), '?')
            v = reg.get(mm.group(2), '?' + mm.group(2))
            if mm.group(1) == 'stw' and str(v).startswith('(') and 'u8*' in str(v): v = '(u32)' + v
            out.append('    *(%s*)(%s + %s) = %s;' % (W[mm.group(1)], b, mm.group(3), v))
            continue
        mm = re.match(r'(stw|sth|stb) (r\d+), (\w+)@(?:l|sda21)\((r\d+)\)$', l)
        if mm:
            out.append('    *(%s*)%s = %s;' % (W[mm.group(1)], mm.group(3), reg.get(mm.group(2), '?' + mm.group(2)))); continue
        mm = re.match(r'(ori|rlwinm|clrlwi|andi\.) ', l)
        if mm: out.append('    /* TODO %s */' % l); continue
        if l == 'blr': continue
        if l.startswith('mr ') or l.startswith('.L'): out.append('    /* TODO %s */' % l); continue
        out.append('    /* TODO %s */' % l)
    print('void %s(u8* p) {' % fn)
    print('\n'.join(out))
    print('}\n')
