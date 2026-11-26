# data2c.py <module> <Unit>: C++ definitions of a table unit's .rodata and .data
# objects, from its dtk asm. Run it before rebuilding the unit's symbols from
# our object (the asm must still have dtk's own boundaries).
# .data objects, from its dtk asm (exact bytes; pointers stay symbolic).
# Prints to stdout. Floats are emitted as their bits; gaps (padding) are
# skipped and must be zero.
import re, sys, struct
mod, unit = sys.argv[1], sys.argv[2]
src = open('build/GHEE91/asm/%s.s' % unit if mod == 'main' else 'build/GHEE91/%s/asm/%s/%s.s' % (mod, mod, unit)).read()
lines = [re.sub(r'^/\* [0-9A-F ]+ \*/\s*', '', l).strip() for l in src.splitlines()]
# object addresses: '# .data:0x188 | 0x10B30 | size: 0x24' comments before each .obj
addr = {}
pend = None
for l in lines:
    m = re.match(r'^# \.(\w+):0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)', l)
    if m: pend = int(m.group(2), 16); continue
    m = re.match(r'^\.obj\s+"?([^",]+)"?,', l)
    if m and pend is not None: addr[m.group(1)] = pend; pend = None
sec = None
objs = []  # (section, name, items)
cur = None
for l in lines:
    if not l or l.startswith('#'):
        continue
    m = re.match(r'^\.section\s+(\.\w+)', l) or re.match(r'^(\.rodata|\.data|\.text|\.bss|\.sdata)$', l)
    if m:
        sec = m.group(1); continue
    if sec not in ('.rodata', '.data', '.sdata'):
        continue
    m = re.match(r'^\.obj\s+"?([^",]+)"?,', l)
    if m:
        cur = (sec, m.group(1), []); objs.append(cur); continue
    if l.startswith('.endobj'):
        cur = None; continue
    if l.startswith('.balign') or l.startswith('.hidden'):
        continue
    if cur is None:
        # bytes outside objects: alignment padding, must be zero
        m = re.match(r'^\.(byte|2byte|4byte)\s+(.*)$', l)
        if m:
            assert all(int(x, 0) == 0 for x in m.group(2).split(',')), l
        continue
    cur[2].append(l)

def items_to_cells(items):
    # -> list of (kind, value, size): kind 'n' number bytes, 'p' pointer
    cells = []
    for it in items:
        m = re.match(r'^\.(byte|2byte|4byte|float|double|8byte|string|ascii|skip)\s+(.*)$', it)
        assert m, it
        k, v = m.group(1), m.group(2)
        if k in ('string', 'ascii'):
            raw = bytes(v[1:-1], 'latin1').decode('unicode_escape').encode('latin1') + (b'\0' if k == 'string' else b'')
            for b in raw: cells.append(('n', b, 1))
        elif k == 'skip':
            for _ in range(int(v, 0)): cells.append(('n', 0, 1))
        elif k == 'float':
            for x in v.split(','):
                for b in struct.pack('>f', float(x)): cells.append(('n', b, 1))
        elif k in ('double',):
            for x in v.split(','):
                for b in struct.pack('>d', float(x)): cells.append(('n', b, 1))
        elif k == '8byte':
            x = v.split('#')[0].strip()
            for b in int(x, 0).to_bytes(8, 'big'): cells.append(('n', b, 1))
        else:
            size = {'byte': 1, '2byte': 2, '4byte': 4}[k]
            for x in v.split(','):
                x = x.strip()
                if re.match(r'^-?(0x[0-9A-Fa-f]+|\d+)$', x):
                    val = int(x, 0) & ((1 << (8 * size)) - 1)
                    for b in val.to_bytes(size, 'big'): cells.append(('n', b, 1))
                else:
                    assert size == 4, it
                    cells.append(('p', x.strip('"'), 4))
    return cells

# objects the static initializer loads are its literal pool (the compiler
# makes them): skip them
skip = set()
m = re.search(r'\.fn (\S+), (?:global|local)\n((?:(?!\.endfn).)*?)lfs f0, (\w+)@l', src, re.S)
for f in re.finditer(r'\.fn ([^,]+),.*?\.endfn', src, re.S):
    body = f.group(0)
    if 'lfs f0' in body and ('__ct__5Color' in body or 'stfs f0, 0xc(r31)' in body):
        for r in re.finditer(r'lis r\d+, (\w+)@ha', body):
            if 'rodata' in r.group(1): skip.add(r.group(1))
decls = []
defs = []
for sec, name, items in objs:
    if name in skip or name.startswith('jumptable_'):
        continue
    if name.startswith('gap_'):
        cells = items_to_cells(items)
        assert all(c[1] == 0 for c in cells), name
        continue
    cells = items_to_cells(items)
    const = 'const ' if sec == '.rodata' else ''
    nbytes = sum(c[2] for c in cells)
    has_ptr = any(c[0] == 'p' for c in cells)
    isstr = all(it.startswith(('.string', '.ascii')) for it in items) and items[-1].startswith('.string')
    is8 = any(it.startswith(('.double', '.8byte')) for it in items)
    if isstr:
        raw = bytes(c[1] for c in cells)
        txt = ''.join(chr(b) if 32 <= b < 127 and chr(b) not in '"\\' else '\\x%02X' % b for b in raw[:-1])
        # break hex escapes followed by hex digits
        txt = re.sub(r'(\\x[0-9A-F]{2})(?=[0-9A-Fa-f])', r'\1""', txt)
        # keep the original's padding: the next object of the section starts at its address
        size = nbytes
        nxt = [addr[n] for s2, n, _ in objs if s2 == sec and n in addr and addr.get(name, -1) < addr[n] and not n.startswith('gap_')]
        if name in addr and nxt:
            room = min(nxt) - addr[name]
            if (size + 3) // 4 * 4 < room:
                size = room
        decls.append('extern %schar %s[%d];' % (const, name, size))
        defs.append('extern %schar %s[%d] = "%s";' % (const, name, size, txt))
    elif has_ptr or (nbytes % 4 == 0 and not is8):
        words = []
        i = 0
        while i < len(cells):
            c = cells[i]
            if c[0] == 'p':
                words.append('(u32)&%s' % c[1] if not has_ptr else '(void*)&%s' % c[1]); i += 1
            else:
                b = bytes(x[1] for x in cells[i:i + 4]); i += 4
                v = int.from_bytes(b, 'big')
                words.append(('(void*)0x%X' % v if v else '0') if has_ptr else '0x%08X' % v)
        typ = 'void* const' if has_ptr else 'u32'
        if has_ptr and sec == '.data':
            typ = 'void*'
        elif not has_ptr:
            typ = const + 'u32'
        decls.append('extern %s %s[%d];' % (typ, name, len(words)))
        defs.append('extern %s %s[%d] = {%s};' % (typ, name, len(words), ', '.join(words)))
    elif is8:
        assert nbytes % 8 == 0, name
        vals = []
        for i in range(0, nbytes, 8):
            vals.append('0x%016XULL' % int.from_bytes(bytes(c[1] for c in cells[i:i + 8]), 'big'))
        decls.append('extern %sunsigned long long %s[%d];' % (const, name, len(vals)))
        defs.append('extern %sunsigned long long %s[%d] = {%s};' % (const, name, len(vals), ', '.join(vals)))
    else:
        vals = ['0x%02X' % c[1] for c in cells]
        decls.append('extern %su8 %s[%d];' % (const, name, len(vals)))
        defs.append('extern %su8 %s[%d] = {%s};' % (const, name, len(vals), ', '.join(vals)))
defined = set(n for _, n, _ in objs)
ext = []
for sec, name, items in objs:
    if name.startswith(('gap_', 'jumptable_')) or name in skip: continue
    for c in items_to_cells(items):
        if c[0] == 'p' and c[1] not in defined and c[1] not in ext:
            ext.append(c[1])
for e in ext:
    print('extern u8 %s[]; // another unit' % e)
print('\n'.join(decls))
print()
print('\n'.join(defs))
