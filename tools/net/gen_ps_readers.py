#!/usr/bin/env python3
# Generate C++ for CSocketPS's message readers from the original assembly.
#
# Every reader copies one message's fields from the current NetMessage into
# a struct (p) with Read* calls, so it can be rebuilt mechanically: straight
# reads, float reads normalised with NormalizeAngle, and counted loops
# (written with the ReadArray* helpers, whose `while (n--)` form mwcc turns
# into the original's count-down loops). Prints the functions in address
# order; anything it cannot express is emitted as a TODO comment.
#
# usage: python3 tools/net/gen_ps_readers.py > out.inc
import re, sys

ROOT = __file__.rsplit('/tools/', 1)[0]
SERVER = '--server' in sys.argv
ALONE = '--alone' in sys.argv and '--alone-host' not in sys.argv
ALONE_HOST = '--alone-host' in sys.argv
if ALONE_HOST:
    # alone.rel's copy of the host's game socket (split as alone/GameObject.cpp):
    # the server's readers, reading through mpsStream (no virtuals)
    ASM = f'{ROOT}/build/GHEE91/alone/asm/alone/GameObject.s'
    TABLE, KINDS, FIRST = 'lbl_2_data_219F8', 'lbl_2_data_219D0', 0x100
elif ALONE:
    # alone.rel's copy of CSocketPS (local play): same tables, its own
    # message structs (and its own NetMessage S8/S16/S32/F32 reads)
    ASM = f'{ROOT}/build/GHEE91/alone/asm/alone/CSocketPS.s'
    TABLE, KINDS, FIRST = 'sPsMessages', 'sPsKindReaders', 0x16B
elif SERVER:
    # the host's game socket (split as server/GameObject.cpp): same table
    # layout, reads through mtNetStreamInputBuffer's virtuals
    ASM = f'{ROOT}/build/GHEE91/server/asm/server/GameObject.s'
    TABLE, KINDS, FIRST = 'sPsMessages', 'sPsKindReaders', 0x100
else:
    ASM = f'{ROOT}/build/GHEE91/client/asm/client/CSocketPS.s'
    TABLE, KINDS, FIRST = 'lbl_3_data_19C38', 'lbl_3_data_19BF8', 0x16B
# mtNetStreamInputBuffer vtable slots
SLOTS = {0x0C: ('ReadU8', 'u8', 1), 0x10: ('ReadU16', 'u16', 2), 0x14: ('ReadU32', 'u32', 4),
         0x18: ('ReadS8', 's8', 1), 0x1C: ('ReadS16', 's16', 2), 0x20: ('ReadS32', 's32', 4),
         0x24: ('ReadF32', 'f32', 4), 0x28: ('ReadF64', 'f64', 8)}
READS = {
    '@vread0xc': ('ReadU8', 'u8', 1), '@vread0x10': ('ReadU16', 'u16', 2), '@vread0x14': ('ReadU32', 'u32', 4),
    '@vread0x18': ('ReadS8', 's8', 1), '@vread0x1c': ('ReadS16', 's16', 2), '@vread0x20': ('ReadS32', 's32', 4),
    '@vread0x24': ('ReadF32', 'f32', 4), '@vread0x28': ('ReadF64', 'f64', 8),
    'ReadS32__10NetMessageFPl': ('ReadS32', 's32', 4), 'ReadU32__10NetMessageFPUl': ('ReadU32', 'u32', 4),
    'ReadS16__10NetMessageFPs': ('ReadS16', 's16', 2), 'ReadU16__10NetMessageFPUs': ('ReadU16', 'u16', 2),
    'ReadS8__10NetMessageFPSc': ('ReadS8', 's8', 1), 'ReadU8__10NetMessageFPUc': ('ReadU8', 'u8', 1),
    'ReadF32__10NetMessageFPf': ('ReadF32', 'f32', 4),
    'ReadU8__9mpsStreamFPUc': ('ReadU8', 'u8', 1), 'ReadU16__9mpsStreamFPUs': ('ReadU16', 'u16', 2),
    'ReadU32__9mpsStreamFPUl': ('ReadU32', 'u32', 4), 'ReadS8__9mpsStreamFPSc': ('ReadS8', 's8', 1),
    'ReadS16__9mpsStreamFPs': ('ReadS16', 's16', 2), 'ReadS32__9mpsStreamFPl': ('ReadS32', 's32', 4),
    'ReadF32__9mpsStreamFPf': ('ReadF32', 'f32', 4),
}


def body_of(text, fn):
    m = re.search(r'\.fn ' + re.escape(fn) + r',.*?\n(.*?)\.endfn', text, re.S)
    L = [re.sub(r'^/\*.*?\*/\s*', '', l).strip() for l in m.group(1).splitlines() if l.strip()]
    # turn virtual reads (lwz r12, SLOT(r12); mtctr; bctrl) into pseudo calls
    out, slot = [], None
    for l in L:
        mm = re.match(r'lwz r12, (0x[0-9a-f]+)\(r12\)$', l)
        if mm:
            slot = int(mm.group(1), 16)
            continue
        if l.startswith('lwz r12, 0x0(') or l == 'mtctr r12':
            continue
        if l == 'bctrl' and slot in SLOTS:
            out.append(f'bl @vread{slot:#x}')
            slot = None
            continue
        out.append(l)
    return out


def gen(fn, L, name):
    out = []
    reg = {'r3': ('p', 0)}  # reg -> ('p', off) | ('sp', off) | ('cnt', n) | ('field', off)
    pending_angle = None
    i = 0
    labels = {l[:-1]: k for k, l in enumerate(L) if l.endswith(':')}
    loops = {}        # start index -> (end index)
    for k, l in enumerate(L):
        m = re.match(r'b\w* (\.L_\w+)$', l)
        if m and labels.get(m.group(1), 1 << 30) < k:
            loops[labels[m.group(1)]] = k
    # a while-loop is entered by a forward `b` to its test; find the test's loop
    skip_to = None
    while i < len(L):
        l = L[i]
        if skip_to is not None and i < skip_to:
            i += 1
            continue
        skip_to = None
        # compute what the instruction leaves in rD, then record it
        val = None
        dst = None
        m = re.match(r'(?:lis|addi|li|lwz|lhz|lha|lbz|mr|slwi|add|subi|mulli|lwzx|extsb|extsh) (r\d+),', l)
        if m:
            dst = m.group(1)
        m = re.match(r'mr (r\d+), (r\d+)$', l)
        if m:
            val = reg.get(m.group(2))
        m = re.match(r'addi (r\d+), (r\d+), (0x[0-9a-f]+)$', l)
        if m:
            bb = reg.get(m.group(2))
            if m.group(2) == 'r1':
                val = ('sp', int(m.group(3), 16))
            elif bb and bb[0] == 'p':
                val = ('p', bb[1] + int(m.group(3), 16))
        m = re.match(r'li (r\d+), (0x[0-9a-f]+)$', l)
        if m:
            val = ('cnt', int(m.group(2), 16))
        m = re.match(r'(lwz|lhz|lha|lbz) (r\d+), (0x[0-9a-f]+)\((r\d+)\)$', l)
        if m and reg.get(m.group(4), ('',))[0] == 'p':
            ty = {'lwz': 's32', 'lhz': 'u16', 'lha': 's16', 'lbz': 'u8'}[m.group(1)]
            val = ('field', reg[m.group(4)][1] + int(m.group(3), 16), ty)
        m = re.match(r'extsb (r\d+), (r\d+)$', l)
        if m and reg.get(m.group(2), ('',))[0] == 'field':
            f = reg[m.group(2)]
            val = ('field', f[1], 's8')
        if dst and dst != 'r1':
            reg.pop(dst, None)
            if val:
                reg[dst] = val
        # loop: either we are at a loop label (do-while) or at `b` to a test
        lp = None
        m = re.match(r'b (\.L_\w+)$', l)
        if m and labels.get(m.group(1), -1) > i:
            test = labels[m.group(1)]
            for s, e in loops.items():
                if s <= test <= e and s == i + 1:
                    lp = (s, e, 'while')
        if l.endswith(':') and labels[l[:-1]] in loops:
            lp = (i, loops[labels[l[:-1]]], 'do')
        if lp:
            s, e, kind = lp
            seg = L[s:e + 1]
            calls = [re.match(r'bl (\S+)', x).group(1) for x in seg if x.startswith('bl ')]
            if len(calls) == 2 and READS.get(calls[0], ('',))[0] == 'ReadF32' and calls[1] == 'NormalizeAngle__Ff':
                ptr = next((re.match(r'stfs f1, 0x0\((r\d+)\)$', x).group(1) for x in seg if re.match(r'stfs f1, 0x0\(', x)), None)
                cnt = next((re.match(r'cmplwi (r\d+), 0x0$', x).group(1) for x in seg if re.match(r'cmplwi r\d+, 0x0$', x)), None)
                base, n = reg.get(ptr), reg.get(cnt)
                if base and n and base[0] == 'p' and n[0] == 'field':
                    out.append(f'    ReadArrayAngle((f32*)(p + {base[1]:#x}), *({n[2]}*)(p + {n[1]:#x}));')
                else:
                    out.append(f'    // TODO angle loop {base} {n}')
                skip_to = e + 1
                i += 1
                continue
            if len(calls) != 1 or calls[0] not in READS:
                out.append(f'    // TODO loop with calls {calls}')
                skip_to = e + 1
                i += 1
                continue
            meth, ty, size = READS[calls[0]]
            ptr = None
            for x in seg:
                mm = re.match(r'mr r4, (r\d+)$', x)
                if mm:
                    ptr = mm.group(1)
            cnt = None
            for x in seg:
                mm = re.match(r'cmplwi (r\d+), 0x0$', x)
                if mm:
                    cnt = mm.group(1)
            base = reg.get(ptr)
            n = reg.get(cnt)
            if not base or base[0] != 'p' or not n:
                out.append(f'    // TODO loop ptr={ptr}:{base} cnt={cnt}:{n}')
            else:
                if n[0] == 'cnt':
                    count = f'{n[1] + 1 if kind == "do" else n[1]:#x}'
                else:
                    count = f'*({n[2]}*)(p + {n[1]:#x})'
                out.append(f'    ReadArray{meth[4:]}(({ty}*)(p + {base[1]:#x}), {count});')
            skip_to = e + 1
            i += 1
            continue
        m = re.match(r'bl (\S+)$', l)
        if m:
            c = m.group(1)
            if c in READS:
                meth, ty, _ = READS[c]
                a = reg.get('r4')
                if a and a[0] == 'p':
                    out.append(f'    sCurMsg->{meth}(({ty}*)(p + {a[1]:#x}));' if a[1] else f'    sCurMsg->{meth}(({ty}*)p);')
                elif a and a[0] == 'sp' and ty == 'f32':
                    nang = sum(1 for x in out if '&angle' in x)
                    out.append(f'    sCurMsg->{meth}(&angle{nang});')
                    pending_angle = (pending_angle or 0) + 1
                elif a and a[0] == 'sp':
                    # a byte read into a temp and stored as a bool
                    st = next((re.match(r'stb r0, (0x[0-9a-f]+)\((r\d+)\)$', x) for x in L[i + 1:i + 10]
                               if x.startswith('stb r0')), None)
                    b = reg.get(st.group(2)) if st else None
                    if b and b[0] == 'p' and any(x.startswith('subfe') for x in L[i + 1:i + 10]):
                        out.append(f'    {ty} flag;')
                        out.append(f'    sCurMsg->{meth}(&flag);')
                        out.append(f'    *(u8*)(p + {b[1] + int(st.group(1), 16):#x}) = flag != 0;')
                    else:
                        out.append(f'    // TODO stack read {c}')
                else:
                    out.append(f'    // TODO read {c} r4={a}')
            elif c == 'NormalizeAngle__Ff':
                st = next((re.match(r'stfs f1, (0x[0-9a-f]+)\((r\d+)\)$', x) for x in L[i + 1:i + 3]
                           if x.startswith('stfs f1')), None)
                b = reg.get(st.group(2)) if st else None
                if b and b[0] == 'p':
                    nang = sum(1 for x in out if '&angle' in x) - 1
                    out.append(f'    *(f32*)(p + {b[1] + int(st.group(1), 16):#x}) = NormalizeAngle(angle{nang});')
                else:
                    out.append('    // TODO NormalizeAngle store')
            elif not c.startswith('_savegpr') and not c.startswith('_restgpr'):
                out.append(f'    // TODO call {c}')
            reg.pop('r4', None)
        i += 1
    decl = ''.join(f'    f32 angle{k};\n' for k in range(pending_angle or 0))
    return f'void {name}(u8* p) {{\n{decl}' + '\n'.join(out) + '\n}\n'


def main():
    text = open(ASM).read()
    tbl = re.findall(r'\.4byte (\S+)', re.search(r'\.obj ' + TABLE + r', \w+\n(.*?)\.endobj', text, re.S).group(1))
    kinds = re.findall(r'\.4byte (\S+)', re.search(r'\.obj ' + KINDS + r', \w+\n(.*?)\.endobj', text, re.S).group(1))
    names = {}
    for k, f in enumerate(kinds):
        if f.startswith(('fn_', 'PsRead')):
            names.setdefault(f, f'PsReadKind{k:02d}')
    for idx in range(0, len(tbl), 3):
        f = tbl[idx + 1]
        if f.startswith(('fn_', 'PsRead')):
            names.setdefault(f, f'PsRead_{FIRST + idx // 3:04X}')
    order = [m.group(1) for m in re.finditer(r'\.fn ([^,]+),', text)]
    for f in order:
        if f in names:
            print(gen(f, body_of(text, f), names[f]))
    sys.stderr.write(f'{len(names)} readers\n')


if __name__ == '__main__':
    main()
