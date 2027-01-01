#!/usr/bin/env python3
# Extract the in-game (port 9003) message table from client CSocketPS.cpp.
#
# The client dispatches incoming messages 0x16B-0x2EA through a 384-entry
# table at .data lbl_3_data_19C38: {u8 kind, reader, handler} per ID
# (index = id - 0x16B). Each reader copies the message's fields from the
# current NetMessage into a struct with Read* calls, so its call sequence is
# the wire layout. This prints one line per ID with a real reader or
# handler: field types (with struct offsets) and the handler symbol.
#
# usage: python3 tools/net/ps_messages.py [--md]   (needs `ninja` asm output)
import re, sys

ROOT = __file__.rsplit('/tools/', 1)[0]
ASM = f'{ROOT}/build/GHEE91/client/asm/client/CSocketPS.s'
READS = {
    'ReadS32__10NetMessageFPl': 's32', 'ReadU32__10NetMessageFPUl': 'u32',
    'ReadS16__10NetMessageFPs': 's16', 'ReadU16__10NetMessageFPUs': 'u16',
    'ReadS8__10NetMessageFPSc': 's8', 'ReadU8__10NetMessageFPUc': 'u8',
    'fn_3_9F1C4': 'f32', 'ReadF32__10NetMessageFPf': 'f32', 'ReadString__10NetMessageFPc': 'string',
    'ReadData__10NetMessageFPvUs': 'data',
}


def functions(text):
    out = {}
    for m in re.finditer(r'\| size: (0x[0-9A-Fa-f]+)\n(?:#[^\n]*\n)?\.fn ([^,]+),.*?\n(.*?)\.endfn', text, re.S):
        body = [re.sub(r'^/\*.*?\*/\s*', '', l).strip() for l in m.group(3).splitlines()]
        out[m.group(2)] = (int(m.group(1), 16), [l for l in body if l])
    return out


def decode_reader(body, fns, depth=0):
    """Return a list of field descriptions from a reader body."""
    fields = []
    lastoff = {}
    labels = {l[:-1]: i for i, l in enumerate(body) if l.endswith(':')}
    loop_count = None
    for i, l in enumerate(body):
        m = re.match(r'addi (r\d+), (r\d+), (0x[0-9a-f]+)', l)
        if m:
            # r1-relative: a stack temporary, converted before it is stored
            lastoff[m.group(1)] = None if m.group(2) == 'r1' else int(m.group(3), 16)
        m = re.match(r'mr (r\d+), (r\d+)', l)
        if m and m.group(2) in lastoff:
            lastoff[m.group(1)] = lastoff[m.group(2)]
        m = re.match(r'li (r\d+), (0x[0-9a-f]+)$', l)
        if m and int(m.group(2), 16) > 1:
            loop_count = int(m.group(2), 16)
        m = re.match(r'bl (\S+)', l)
        if not m:
            continue
        callee = m.group(1)
        if callee == 'NormalizeAngle__Ff' and fields:
            fields[-1] = fields[-1].replace('f32', 'angle', 1)
            nxt = next((re.match(r'stfs f1, (0x[0-9a-f]+)\(r\d+\)', body[j]) for j in range(i + 1, min(i + 3, len(body)))
                        if re.match(r'stfs f1', body[j])), None)
            if nxt:
                fields[-1] += f'@{nxt.group(1)}'
            continue
        if callee in READS:
            # a read inside a backwards-branching block is a fixed-count loop
            inloop = any(re.match(r'b\w* (\.L_\w+)', body[j]) and labels.get(re.match(r'b\w* (\.L_\w+)', body[j]).group(1), 1e9) <= i
                         for j in range(i, min(i + 8, len(body))))
            off = lastoff.get('r4', None)
            t = READS[callee]
            if inloop and loop_count:
                t = f'{t}[{loop_count + 1}]'
            fields.append(t if off is None else f'{t}@{off:#x}')
        elif callee in fns and depth < 2 and fns[callee][0] < 0x400:
            sub = decode_reader(fns[callee][1], fns, depth + 1)
            if sub:
                fields.append('{' + ', '.join(sub) + '}')
        lastoff.pop('r4', None)
    return fields


WRITES = {
    'NetMsgWriteS8__FSc': 's8', 'NetMsgWriteU8__FUc': 'u8', 'NetMsgWriteS16__Fs': 's16',
    'NetMsgWriteU16__FUs': 'u16', 'NetMsgWriteS32__Fl': 's32', 'NetMsgWriteU32__FUl': 'u32',
    'NetMsgWriteFloat__Ff': 'f32', 'NetMsgWriteVec2__FPC4Vec2': 'vec2', 'NetMsgWriteFloatPtr__FPCf': 'f32',
    'NetMsgWriteData__FPvUl': 'data', 'NetMsgWriteU16Array__FPUsUl': 'u16[]',
}


def sends():
    """Client -> host messages: NetMsgBegin(id) ... NetMsgEnd() sequences
    with a constant id, from every client unit. Returns {id: {(fields, unit)}}."""
    import glob
    out = {}
    for f in sorted(glob.glob(f'{ROOT}/build/GHEE91/client/asm/client/*.s')):
        unit = f.rsplit('/', 1)[1][:-2]
        for fname, (_, body) in functions(open(f).read()).items():
            li, cur = {}, None
            for l in body:
                m = re.match(r'li (r\d+), (0x[0-9a-f]+)$', l)
                if m:
                    li[m.group(1)] = int(m.group(2), 16)
                m = re.match(r'bl (\S+)', l)
                if not m:
                    continue
                c = m.group(1)
                if c == 'NetMsgBegin__FUs':
                    cur = [li.get('r3')]
                elif c in WRITES and cur is not None:
                    cur.append(WRITES[c])
                elif c == 'NetMsgEnd__Fv' and cur is not None:
                    if cur[0] is not None:
                        out.setdefault(cur[0], set()).add((', '.join(cur[1:]) or '(empty)', unit, fname))
                    cur = None
                li = {}
    return out


def client_context(senders):
    """For each client->host ID: the units that call its sender functions,
    and whether a sender switches the player to StateCCPWaitMessage (the
    client then blocks until the host answers)."""
    import glob
    calls, waits = {}, set()
    wait_vt = None
    texts = [open(f).read() for f in glob.glob(f'{ROOT}/build/GHEE91/client/asm/client/*.s')]
    for t in texts:
        m = re.search(r'\.obj (\S+), \w+\n\t\.string "StateCCPWaitMessage"', t)
        if m:
            name = m.group(1)
            for t2 in texts:
                r = re.search(r'\.obj (\S+), \w+\n\t\.4byte ' + re.escape(name) + r'\n', t2)
                if r:
                    for t3 in texts:
                        v = re.search(r'\.obj (\S+), \w+\n\t\.4byte ' + re.escape(r.group(1)) + r'\n', t3)
                        if v:
                            wait_vt = v.group(1)
    for f in glob.glob(f'{ROOT}/build/GHEE91/client/asm/client/*.s'):
        unit = f.rsplit('/', 1)[1][:-2]
        for fname, (_, body) in functions(open(f).read()).items():
            for l in body:
                m = re.match(r'bl (\S+)$', l)
                if m:
                    calls.setdefault(m.group(1), set()).add(unit)
            if wait_vt and any(wait_vt + '@l' in l for l in body):
                waits.add(fname)
    ctx = {}
    for mid, entries in senders.items():
        fns = {e[2] for e in entries}
        callers = set().union(*(calls.get(fn, set()) for fn in fns)) - {e[1] for e in entries}
        ctx[mid] = (sorted(callers), any(fn in waits for fn in fns))
    return ctx


def host_sends():
    """host -> client: `li r3, ID` then a call to the host's message begin
    (BeginHostMessage). Returns {id: {unit}}."""
    import glob
    out = {}
    for f in glob.glob(f'{ROOT}/build/GHEE91/server/asm/server/*.s'):
        unit = f.rsplit('/', 1)[1][:-2]
        L = [re.sub(r'^/\*.*?\*/\s*', '', l).strip() for l in open(f)]
        for i, l in enumerate(L):
            m = re.match(r'li r3, (0x[0-9a-f]+)$', l)
            if not m:
                continue
            for x in L[i + 1:i + 20]:
                if re.match(r'\S+ r3,', x) or x.endswith(':'):
                    break
                if x.startswith('bl '):
                    if x == 'bl BeginHostMessage':
                        out.setdefault(int(m.group(1), 16), set()).add(unit)
                    break
    return out


def host_replies(handlers, depth=3):
    """For each host handler: the host->client IDs sent within `depth`
    direct calls (virtual calls are not followed). {handler: set(ids)}"""
    import glob
    fb = {}
    for f in glob.glob(f'{ROOT}/build/GHEE91/server/asm/server/*.s'):
        for name, (_, body) in functions(open(f).read()).items():
            fb[name] = body
    calls = {n: {m.group(1) for m in (re.match(r'bl (\S+)$', l) for l in b) if m} for n, b in fb.items()}
    def sent(L):
        out = set()
        for i, l in enumerate(L):
            m = re.match(r'li r3, (0x[0-9a-f]+)$', l)
            if not m:
                continue
            for x in L[i + 1:i + 20]:
                if re.match(r'\S+ r3,', x) or x.endswith(':'):
                    break
                if x.startswith('bl '):
                    if x == 'bl BeginHostMessage':
                        out.add(int(m.group(1), 16))
                    break
        return out
    sends_of = {}
    out = {}
    for h in handlers:
        if h not in fb:
            continue
        seen, frontier = {h}, {h}
        for _ in range(depth):
            frontier = set().union(*(calls.get(x, set()) for x in frontier)) - seen
            seen |= frontier
        ids = set()
        for x in seen:
            if x not in sends_of:
                sends_of[x] = sent(fb.get(x, []))
            ids |= sends_of[x]
        out[h] = ids
    return out


def host_actions(handlers):
    """Requests that start a host-side action: the handler allocates it
    (fn_4_4B818) and calls its constructor; name the class by the vtable the
    constructor stores (RTTI). {handler: [class names]}"""
    import glob
    fb, objs = {}, {}
    for f in glob.glob(f'{ROOT}/build/GHEE91/server/asm/**/*.s', recursive=True):
        t = open(f).read()
        for name, (_, body) in functions(t).items():
            fb[name] = body
        for m in re.finditer(r'\.obj (\S+), \w+\n(.*?)\.endobj', t, re.S):
            objs[m.group(1)] = m.group(2)
    def rtti(vt):
        w = re.findall(r'\.4byte (\S+)', objs.get(vt, ''))
        w2 = re.findall(r'\.4byte (\S+)', objs.get(w[0], '')) if w else []
        m = re.search(r'\.string "([^"]*)"', objs.get(w2[0], '')) if w2 else None
        return m.group(1) if m else None
    out = {}
    for h in handlers:
        cs = [m.group(1) for m in (re.match(r'bl (\S+)$', l) for l in fb.get(h, [])) if m]
        names = []
        for j, c in enumerate(cs[:-1]):
            if c == 'fn_4_4B818':
                vts = [v for v in re.findall(r'addi r\d+, r\d+, (\w+)@l', '\n'.join(fb.get(cs[j + 1], []))) if rtti(v)]
                if vts and rtti(vts[-1]) not in names:
                    names.append(rtti(vts[-1]))
        if names:
            out[h] = names
    return out


def client_texts(handlers):
    """Japanese strings each client handler references (itself and the
    client functions it calls directly): the clearest hint of what the
    message does. {handler: [str]}"""
    import glob
    objs, fb = {}, {}
    for f in glob.glob(f'{ROOT}/build/GHEE91/client/asm/**/*.s', recursive=True):
        t = open(f).read()
        for m in re.finditer(r'\.obj (\S+), \w+\n(.*?)\.endobj', t, re.S):
            objs[m.group(1)] = m.group(2)
        for name, (_, body) in functions(t).items():
            fb[name] = '\n'.join(body)
    def raw(b):
        by = b''
        for x in re.findall(r'\.(4byte|byte|2byte|string) (\S+(?: [^#]*)?)', b):
            kind, v = x[0], x[1].strip()
            if kind == 'string':
                by += v.strip('"').encode('latin1', 'replace') + b'\0'
            elif v.startswith('0x'):
                n = {'4byte': 4, '2byte': 2, 'byte': 1}[kind]
                by += int(v, 16).to_bytes(n, 'big')
            else:
                by += b'\xff' * 4
        return by
    def jstr(lbl):
        b = objs.get(lbl)
        if b is None:
            return None
        w = re.findall(r'\.4byte (lbl\S+)', b)
        if w and w[0] in objs:
            b = objs[w[0]]
        sb = raw(b).split(b'\0')[0]
        try:
            d = sb.decode('shift_jis')
        except UnicodeDecodeError:
            return None
        return d if len(d) >= 2 and any(ord(c) > 0x3000 for c in d) else None
    out = {}
    for h in handlers:
        if h not in fb:
            continue
        texts = []
        for fn in [h] + re.findall(r'bl (fn_3_\w+)', fb[h]):
            for lbl in re.findall(r'(lbl_3_\w+)@l', fb.get(fn, '')):
                j = jstr(lbl)
                if j and j not in texts:
                    texts.append(j)
        if texts:
            out[h] = texts
    return out


def host_mentions():
    """Fallback hint: host units that load the ID as any constant (IDs sent
    with a computed or earlier-loaded ID). Returns {value: {unit}}."""
    import glob
    out = {}
    for f in glob.glob(f'{ROOT}/build/GHEE91/server/asm/server/*.s'):
        unit = f.rsplit('/', 1)[1][:-2]
        for m in re.finditer(r'\tli r\d+, (0x[0-9a-f]+)\n', open(f).read()):
            out.setdefault(int(m.group(1), 16), set()).add(unit)
    return out


def server_unit_of():
    spans, unit = [], None
    for l in open(f'{ROOT}/config/GHEE91/server/splits.txt'):
        if l and not l[0].isspace() and l.rstrip().endswith(':'):
            unit = l.strip()[:-1]
        m = re.match(r'\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', l)
        if m and unit:
            spans.append((int(m.group(1), 16), int(m.group(2), 16), unit.split('/')[-1]))
    addr = {}
    for l in open(f'{ROOT}/config/GHEE91/server/symbols.txt'):
        m = re.match(r'"?([^"=\s]+)"? = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)', l)
        if m:
            addr[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    def find(sym):
        if sym not in addr:
            return None, 0
        a, size = addr[sym]
        return next((u for s0, s1, u in spans if s0 <= a < s1), None), size
    return find


def unit_of():
    """address -> (unit name) for client .text, from splits.txt"""
    spans = []
    unit = None
    for l in open(f'{ROOT}/config/GHEE91/client/splits.txt'):
        if l and not l[0].isspace() and l.rstrip().endswith(':'):
            unit = l.strip()[:-1]
        m = re.match(r'\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', l)
        if m and unit:
            spans.append((int(m.group(1), 16), int(m.group(2), 16), unit.split('/')[-1]))
    addr = {}
    for l in open(f'{ROOT}/config/GHEE91/client/symbols.txt'):
        m = re.match(r'"?([^"=\s]+)"? = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)', l)
        if m:
            addr[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    def find(sym):
        if sym not in addr:
            return None, 0
        a, size = addr[sym]
        for s0, s1, u in spans:
            if s0 <= a < s1:
                return u, size
        return None, size
    return find


def main():
    text = open(ASM).read()
    find = unit_of()
    fns = functions(text)
    m = re.search(r'\.obj lbl_3_data_19C38, \w+\n(.*?)\.endobj', text, re.S)
    words = re.findall(r'\.4byte (\S+)', m.group(1))
    md = '--md' in sys.argv
    km = re.search(r'\.obj lbl_3_data_19BF8, \w+\n(.*?)\.endobj', text, re.S)
    kinds = re.findall(r'\.4byte (\S+)', km.group(1))
    kdesc = {k: ', '.join(decode_reader(fns[f][1], fns)) or '-' for k, f in enumerate(kinds) if f in fns}
    if md:
        print('| kind | common header read first |')
        print('|---|---|')
        for k, d in kdesc.items():
            print(f'| {k} | {d} |')
        print()
        print('"sent by" lists the host units that send the ID (a constant passed')
        print('to the host\'s message begin, `BeginHostMessage`). Entries marked `?` are')
        print('only hints: units that load the ID as a constant somewhere (the ID is')
        print('passed in another way there).')
        print()
        print('"client text" quotes strings the client handler shows (itself and')
        print('its direct callees), the quickest hint of what a message does.')
        print()
        print('| ID | kind | reader fields (struct offsets) | handler | sent by (host) | client text |')
        print('|---|---|---|---|---|---|')
    hs = host_sends()
    hm = host_mentions()
    ct = client_texts(words[2::3])
    for i in range(0, len(words), 3):
        kind = int(words[i], 16) >> 24
        reader, handler = words[i + 1], words[i + 2]
        rsize = fns.get(reader, (0,))[0]
        hunit, hsize = find(handler)
        if rsize <= 4 and hsize <= 4:
            continue
        mid = 0x16B + i // 3
        fields = decode_reader(fns[reader][1], fns) if rsize > 4 else []
        desc = ', '.join(fields) if fields else '(none)'
        h = f'{handler} ({hunit})' if hsize > 4 else '-'
        by = ', '.join(sorted(hs.get(mid, ())))
        if not by:
            by = ', '.join(u + '?' for u in sorted(hm.get(mid, ()))) or '-'
        txt = ' / '.join(t.replace('\n', ' ').replace('|', '/') for t in ct.get(handler, []))
        if len(txt) > 160:
            txt = txt[:157] + '...'
        if md:
            print(f'| {mid:#06x} | {kind} | {desc} | `{h}` | {by} | {txt} |')
        else:
            print(f'{mid:#06x} k{kind} {desc}  -> {h}  [{by}]')
    # client -> host: the host's own reader table (server GameObject.cpp)
    sys.argv.append('--server')
    import importlib.util
    spec = importlib.util.spec_from_file_location('g', f'{ROOT}/tools/net/gen_ps_readers.py')
    g = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(g)
    stext = open(g.ASM).read()
    stbl = re.findall(r'\.4byte (\S+)', re.search(r'\.obj ' + g.TABLE + r', \w+\n(.*?)\.endobj', stext, re.S).group(1))
    sunit = server_unit_of()
    senders = sends()
    cctx = client_context(senders)
    hrep = host_replies(stbl[2::3])
    hact = host_actions(stbl[2::3])
    if md:
        print()
        print('## Client -> host')
        print()
        print('From the host\'s reader table (`sPsMessages` in server GameObject.cpp, index = id - 0x100, same')
        print('`{kind, reader, handler}` layout; `tools/net/gen_ps_readers.py --server`).')
        print('"sent from" lists the client units that send the ID with a constant.')
        print()
        print('"waits" marks requests after which the client blocks in')
        print('`StateCCPWaitMessage` until the host answers: a host must always reply.')
        print()
        print('"host sends" lists the host->client IDs the handler sends within three')
        print('direct calls (virtual calls not followed; "-" may just mean that).')
        print()
        print('| ID | kind | fields | host handler | sent from (callers) | waits | host sends |')
        print('|---|---|---|---|---|---|---|')
    for i in range(0, len(stbl), 3):
        mid = 0x100 + i // 3
        reader, handler = stbl[i + 1], stbl[i + 2]
        fields = []
        if reader != '0x00000000':
            code = g.gen(reader, g.body_of(stext, reader), 'x')
            for l in code.splitlines():
                m = re.search(r'Read(\w+)\(\((\w+)\*\)\(?p(?: \+ (0x[0-9a-f]+))?', l)
                if m and 'ReadArray' in l:
                    n = re.search(r', (.+)\);$', l).group(1)
                    fields.append(f'{m.group(2)}[{n}]@{m.group(3) or "0x0"}')
                elif m:
                    fields.append(f'{m.group(2)}@{m.group(3) or "0x0"}')
                elif 'NormalizeAngle' in l:
                    fields.append('angle@' + re.search(r'p \+ (0x[0-9a-f]+)', l).group(1))
        hu, hs = sunit(handler)
        if hs <= 4 and not fields and mid not in senders:
            continue
        h = f'`{handler}` ({hu})' if hs > 4 else '-'
        if handler in hact:
            h += ' starts ' + ', '.join(f'`{a}`' for a in hact[handler])
        snd = ', '.join(sorted({e[1] for e in senders.get(mid, ())})) or '-'
        callers, waits = cctx.get(mid, ([], False))
        if callers:
            snd += ' (from ' + ', '.join(callers) + ')'
        rep = 'yes' if waits else ''
        replies = ', '.join(f'{x:#06x}' for x in sorted(hrep.get(handler, ()))) or '-'
        desc = ', '.join(fields) or '(none)'
        kind = int(stbl[i], 16) >> 24
        if md:
            print(f'| {mid:#06x} | {kind} | {desc} | {h} | {snd} | {rep} | {replies} |')
        else:
            print(f'C->S {mid:#06x} k{kind} {desc} -> {h} [{snd}]')


main()
