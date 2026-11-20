#!/usr/bin/env python3
"""Generate C++ for simple call-chain wrapper functions from asm.

usage: genwrap.py <alone asm> <server asm> <prefix> <out.cpp> <rows.json>

Handles functions made only of register moves, li, casts, `x != 0`, and
calls. Every callee is called as SBC_<alone address>(...) through
game/ScriptBuiltinCallees.h; rows.json gets the callee signatures.
"""
import json, re, sys, collections

from pathlib import Path as _Path
import os as _os
_ROOT = _Path(__file__).resolve().parents[2]
W = str(_ROOT)
S = _os.environ.get('CODEGEN_TMP', str(_ROOT / 'build' / 'codegen'))
_os.makedirs(S, exist_ok=True)

SAVE = re.compile(r'(stwu r1|mflr|mtlr|blr$|addi r11, r1|bl _(save|rest)|addi r1, r1|stw r(0|2\d|3[01]), 0x[0-9a-f]+\(r1\)$|lwz r(0|2\d|3[01]), 0x[0-9a-f]+\(r1\)$|stfd f(2\d|3[01]), |lfd f(2\d|3[01]), |psq_)')


VSLOTS = {}
EMITTED = {}
import itertools
LOADSEQ = itertools.count()
KNOWN = {}  # alone address -> param types from script_callees.tsv
DREFS = []
IFINFO = [None]
DATAADDR = {}
ALLDREFS = set()


class Unsupported(Exception):
    pass


def parse(path):
    fns = []
    cur = None
    for l in open(path):
        l = l.rstrip('\n')
        m = re.match(r'\.fn (\S+), ', l)
        if m:
            cur = [m.group(1), []]
            fns.append(cur)
            continue
        if l.startswith(('.obj', '.data', '.section', '.endobj')):
            cur = None
        if cur is not None and l and not l.startswith('--'):
            cur[1].append(l)
    return fns


def mangled_params(name):
    """Return (is_member, [kind per param]) for a simple mangled name, else None."""
    m = re.match(r'^(?:\w+?)__(\d+)?(\w*?)F(.*)$', name)
    if not m or name.startswith('fn_'):
        return None
    member = bool(m.group(1))
    s = m.group(3)
    kinds = []
    i = 0
    while i < len(s):
        c = s[i]
        if c == 'v':
            i += 1
            continue
        if c in 'PR':
            # pointer to something: skip qualifiers and the pointee
            i += 1
            while i < len(s) and s[i] in 'CPR':
                i += 1
            if i < len(s) and s[i].isdigit():
                n = re.match(r'\d+', s[i:]).group(0)
                i += len(n) + int(n)
            else:
                i += 1
                if i - 1 < len(s) and s[i - 1] == 'U':
                    i += 1
            kinds.append('int')
            continue
        if c == 'U':
            c2 = s[i + 1]
            kinds.append({'c': 'u8', 's': 'u16', 'i': 'int', 'l': 'int'}.get(c2, 'int'))
            i += 2
            continue
        if c == 'S':
            c2 = s[i + 1]
            kinds.append({'c': 's8'}.get(c2, 'int'))
            i += 2
            continue
        if c == 'f':
            kinds.append('f32')
            i += 1
            continue
        if c == 'd':
            kinds.append('f64')
            i += 1
            continue
        if c in 'icsbl':
            kinds.append({'c': 's8', 's': 's16', 'b': 'bool'}.get(c, 'int'))
            i += 1
            continue
        if c.isdigit():
            n = re.match(r'\d+', s[i:]).group(0)
            i += len(n) + int(n)
            kinds.append('int')  # struct by value: unsupported really
            continue
        return None
    return member, kinds


class Node:
    def __init__(self, text, typ='int', call=None):
        self.text = text
        self.typ = typ
        self.call = call  # index of the call that produced it
        self.uses = 0


def sim(lines, symaddr):
    body = [l for l in lines if not SAVE.match(l)]
    r = {}
    f = {}
    for i in range(3, 11):
        r[f'r{i}'] = Node(f'p{i - 3}', 'int')
        r[f'r{i}'].param = i - 3
    for i in range(1, 9):
        f[f'f{i}'] = Node(f'fp{i - 1}', 'f32')
        f[f'f{i}'].param = i - 1
    used_iparams = set()
    used_fparams = set()
    calls = []  # (callee, args nodes, result node)
    setsince = set()
    last_r3 = None
    ifinfo = None
    pending = None
    endlabel = body[-1][:-1] if body and body[-1].startswith('.L') and body[-1].endswith(':') else None
    for l in body:
        if l.startswith('.L') and l.endswith(':'):
            if ifinfo is not None and l[:-1] == ifinfo['label']:
                ifinfo['end'] = len(calls)
                continue
            raise Unsupported('label')
        if pending is not None:
            m = re.match(r'(beq|bne) (\.L_\w+)$', l)
            if not m or m.group(2) != endlabel or ifinfo is not None:
                raise Unsupported('branch')
            ifinfo = {'cond': pending, 'neg': m.group(1) == 'bne', 'start': len(calls), 'label': m.group(2), 'end': None}
            pending = None
            continue
        op, _, rest = l.partition(' ')
        a = [x.strip() for x in rest.split(',')] if rest else []
        if op == 'clrlwi.' and a[0] == 'r0' and a[2] == '24':
            src = r.get(a[1])
            if src is None or isinstance(src, tuple) or not (src.text or '').startswith('@'):
                raise Unsupported(l)
            pending = src
            continue
        if op == 'lis':
            m = re.match(r'(\w+)@ha$', a[1])
            if not m:
                raise Unsupported(l)
            r[a[0]] = ('gha', m.group(1))
            continue
        if op == 'addi' and isinstance(r.get(a[1]), tuple) and r[a[1]][0] == 'gha' and a[2] == r[a[1]][1] + '@l':
            r[a[0]] = ('gaddr', r[a[1]][1])
            continue
        m = re.match(r'lwz (r\d+), (\w+)@l\((r\d+)\)$', l)
        if m and isinstance(r.get(m.group(3)), tuple) and r[m.group(3)] == ('gha', m.group(2)):
            n = Node(f'#{m.group(2)}', 'int')
            n.data = m.group(2)
            DREFS.append(m.group(2))
            r[m.group(1)] = n
            setsince.add(m.group(1))
            continue
        m = re.match(r'lwz (r\d+), 0x0\((r\d+)\)$', l)
        if m and isinstance(r.get(m.group(2)), tuple) and r[m.group(2)][0] == 'gaddr':
            n = Node(f'#{r[m.group(2)][1]}', 'int')
            n.data = r[m.group(2)][1]
            DREFS.append(r[m.group(2)][1])
            r[m.group(1)] = n
            setsince.add(m.group(1))
            continue
        if op == 'mr':
            r[a[0]] = r.get(a[1], Node('?'))
            setsince.add(a[0])
            continue
        if op == 'fmr':
            f[a[0]] = f.get(a[1], Node('?', 'f32'))
            setsince.add(a[0])
            continue
        if op == 'li':
            r[a[0]] = Node(str(int(a[1], 16)), 'int')
            setsince.add(a[0])
            continue
        if op in ('clrlwi', 'extsb', 'extsh') and len(a) >= 2:
            src = r.get(a[1])
            if src is None:
                raise Unsupported(l)
            if op == 'clrlwi':
                cast = {'24': 'u8', '16': 'u16'}.get(a[2])
            else:
                cast = {'extsb': 's8', 'extsh': 's16'}[op]
            if cast is None:
                raise Unsupported(l)
            n = Node(f'({cast}){src.text}' if not src.text.startswith('(') or ' ' in src.text else f'({cast}){src.text}', cast)
            n.inner = src
            n.cast = cast
            r[a[0]] = n
            setsince.add(a[0])
            continue
        if op == 'addi' and a[1] in r and not isinstance(r[a[1]], tuple) and a[1] != 'r1':
            src = r[a[1]]
            k = int(a[2], 16)
            n = Node(f'(int)((u8*){src.text} + 0x{k:X})', 'int')
            n.inner = src
            n.addk = k
            r[a[0]] = n
            setsince.add(a[0])
            continue
        m = re.match(r'(lbz|lhz|lha|lwz|lfs) ([rf]\d+), (-?0x[0-9a-f]+|0)\((r\d+)\)$', l)
        if m and m.group(4) != 'r1' and m.group(2) != 'r12':
            src = r.get(m.group(4))
            if src is None or isinstance(src, tuple):
                raise Unsupported(l)
            k = int(m.group(3), 16)
            t = {'lbz': 'u8', 'lhz': 'u16', 'lha': 's16', 'lwz': 'int', 'lfs': 'f32'}[m.group(1)]
            n = Node(None, 'f32' if t == 'f32' else 'int')
            n.load = (src, k, t)
            n.at = len(calls)
            n.seq = next(LOADSEQ)
            n.inner = src
            n.text = f'*({t}*)((u8*){src.text} + 0x{k:X})'
            (f if t == 'f32' else r)[m.group(2)] = n
            setsince.add(m.group(2))
            continue
        if op == 'lwz' and a[0] == 'r12':
            m = re.match(r'(-?0x[0-9a-f]+|0)\((r\d+)\)$', a[1])
            k = int(m.group(1), 16)
            if m.group(2) == 'r12':
                vt = r.get('r12')
                if not (isinstance(vt, tuple) and vt[0] == 'vptr'):
                    raise Unsupported(l)
                r['r12'] = ('slot', vt[1], vt[2], k)
            else:
                r['r12'] = ('vptr', r.get(m.group(2)), k)
            continue
        if op == 'mtctr' and a[0] == 'r12':
            continue
        if op == 'bctrl':
            vt = r.get('r12')
            if not (isinstance(vt, tuple) and vt[0] == 'slot'):
                raise Unsupported(l)
            obj, vptr, slot = vt[1], vt[2], vt[3]
            this = r.get('r3')
            if this is not obj:
                raise Unsupported('vcall this')
            hi = 3
            for i in range(4, 11):
                if f'r{i}' in setsince:
                    hi = i
            iargs = [r.get(f'r{i}') for i in range(3, hi + 1)]
            if any(x is None or isinstance(x, tuple) for x in iargs):
                raise Unsupported('vargs')
            for x in iargs:
                x.uses += 1
                y = x
                while y is not None:
                    if hasattr(y, 'param'):
                        (used_iparams if y.typ != 'f32' else used_fparams).add(y.param)
                    y = getattr(y, 'inner', None)
            fhi = 0
            for i in range(1, 9):
                if f'f{i}' in setsince:
                    fhi = i
            fargs = [f.get(f'f{i}') for i in range(1, fhi + 1)]
            if any(x is None for x in fargs):
                raise Unsupported('vfargs')
            for x in fargs:
                if hasattr(x, 'param'):
                    used_fparams.add(x.param)
            kinds = 'i' * (len(iargs) - 1) + 'f' * len(fargs)
            name = f'@V{vptr:X}_{slot:X}_{kinds or "v"}'
            res = Node(None, 'int', len(calls))
            calls.append((name, iargs, fargs, res))
            res.text = f'@{len(calls) - 1}'
            for k2 in list(r):
                if re.match(r'r(\d+)$', k2) and 3 <= int(k2[1:]) <= 12:
                    del r[k2]
            for k2 in list(f):
                if re.match(r'f(\d+)$', k2) and int(k2[1:]) <= 13:
                    del f[k2]
            r['r3'] = res
            setsince = set()
            continue
        if op == 'subic' and a[2] == '0x1':
            r[a[0]] = ('subic', r.get(a[1]))
            continue
        if op == 'subfe':
            t = r.get(a[1])
            if isinstance(t, tuple) and t[0] == 'subic':
                src = t[1]
                n = Node(f'({src.text} != 0)', 'bool')
                n.inner = src
                n.isne = True
                r[a[0]] = n
                setsince.add(a[0])
                continue
            raise Unsupported(l)
        if op == 'bl':
            name = a[0]
            if name not in symaddr:
                raise Unsupported('no addr ' + name)
            mp = mangled_params(name)
            iargs = []
            fargs = []
            known = KNOWN.get(symaddr[name])
            if known is not None:
                kinds = [k for k in known if k != 'void']
                nint = sum(1 for k in kinds if k not in ('f32', 'f64'))
                nflt = len(kinds) - nint
                iargs = [r.get(f'r{3 + i}') for i in range(nint)]
                fargs = [f.get(f'f{1 + i}') for i in range(nflt)]
            elif mp is not None:
                member, kinds = mp
                nint = sum(1 for k in kinds if k not in ('f32', 'f64')) + (1 if member else 0)
                nflt = sum(1 for k in kinds if k in ('f32', 'f64'))
                iargs = [r.get(f'r{3 + i}') for i in range(nint)]
                fargs = [f.get(f'f{1 + i}') for i in range(nflt)]
            else:
                # unknown: ints up to the highest register set since the last call
                hi = 2
                for i in range(3, 11):
                    if f'r{i}' in setsince or (not calls and False):
                        hi = i
                r3node = r.get('r3')
                r3cond = ifinfo is not None and r3node is ifinfo['cond'] and 'r3' not in setsince
                if calls or hi > 2:
                    hi = max(hi, 3 if (calls and r3node is not None and not r3cond) else hi)
                iargs = [r.get(f'r{i}') for i in range(3, hi + 1)]
                fhi = 0
                for i in range(1, 9):
                    if f'f{i}' in setsince:
                        fhi = i
                fargs = [f.get(f'f{i}') for i in range(1, fhi + 1)]
            if any(x is None or isinstance(x, tuple) or x.text == '?' for x in iargs + fargs):
                raise Unsupported('arg ' + l)
            for x in iargs + fargs:
                x.uses += 1
                if hasattr(x, 'param'):
                    (used_iparams if x.typ != 'f32' else used_fparams).add(x.param)
                y = getattr(x, 'inner', None)
                while y is not None:
                    if hasattr(y, 'param'):
                        (used_iparams if y.typ != 'f32' else used_fparams).add(y.param)
                    y = getattr(y, 'inner', None)
            res = Node(None, 'int', len(calls))
            calls.append((name, iargs, fargs, res))
            res.text = f'@{len(calls) - 1}'
            # clobber
            for k in list(r):
                if re.match(r'r(\d+)$', k) and 3 <= int(k[1:]) <= 12:
                    del r[k]
            for k in list(f):
                if re.match(r'f(\d+)$', k) and int(k[1:]) <= 13:
                    del f[k]
            r['r3'] = res
            fres = Node(res.text, 'f32', res.call)
            fres.isfloat_of = res
            f['f1'] = fres
            setsince = set()
            continue
        raise Unsupported(l)
    if not calls:
        raise Unsupported('no calls')
    if pending is not None or (ifinfo is not None and ifinfo['end'] is None):
        raise Unsupported('open if')
    if ifinfo is not None:
        cj = int(ifinfo['cond'].text[1:])
        if cj != ifinfo['start'] - 1:
            raise Unsupported('cond not last')
    IFINFO[0] = ifinfo
    return calls, r, f, used_iparams, used_fparams, body


def render(calls, r, f, ui, uf, symaddr, sigs, fname):
    # result usage counts
    produced = {}
    for i, (name, ia, fa, res) in enumerate(calls):
        produced[i] = res
    def refs(node, out):
        if node is None:
            return
        if node.text and node.text.startswith('@'):
            out.append(int(node.text[1:]))
        y = getattr(node, 'inner', None)
        if y is not None:
            refs(y, out)
    uses = collections.Counter()
    consumer = {}
    firstarg = {}
    for i, (name, ia, fa, res) in enumerate(calls):
        for pos, x in enumerate(ia + fa):
            lst = []
            refs(x, lst)
            for j in lst:
                uses[j] += 1
                consumer[j] = i
                firstarg[j] = (pos == 0)
    # final value
    final = r.get('r3')
    ret_float = False
    fin = f.get('f1')
    final_refs = []
    refs(final, final_refs)
    last = len(calls) - 1
    # decide return
    if final is not None and final_refs and final_refs[0] == last and uses[last] == 0:
        ret = final
    else:
        ret = None
    if ret is not None:
        uses[last] += 1
        consumer[last] = 'ret'
    # locals: results used by a later call that is not the very next one, or used more than once
    inline = {}
    for j in range(len(calls)):
        c = consumer.get(j)
        inline[j] = uses[j] == 1 and ((c == j + 1 and firstarg.get(j, False)) or (c == 'ret' and j == last))
    def expr(node, ftyp=None):
        h = hoist.get(id(node))
        if h is not None and h[0] is not None and not h[2] is None and EMITTED.get(id(node)):
            return h[0]
        if getattr(node, 'data', None) is not None:
            return f'SBD_{DATAADDR[node.data]:X}'
        if node.text.startswith('@'):
            j = int(node.text[1:])
            if inline[j]:
                return call_text(j)
            return f't{j}'
        inner = getattr(node, 'inner', None)
        if getattr(node, 'load', None) is not None:
            src, k, t = node.load
            return f'*({t}*)((u8*){expr(src)} + 0x{k:X})'
        if getattr(node, 'addk', None) is not None:
            return f'(int)((u8*){expr(inner)} + 0x{node.addk:X})'
        if inner is not None:
            e = expr(inner)
            if getattr(node, 'isne', False):
                return f'{e} != 0'
            if ' ' in e:
                e = f'({e})'
            return f'({node.cast}){e}'
        return node.text
    hoist = {}  # id(load node) -> (var, decl index, text)
    def find_loads(node, j, out):
        if node is None or isinstance(node, tuple):
            return
        if getattr(node, 'load', None) is not None:
            if node.at < j:
                out.append(node)
            find_loads(node.load[0], j, out)
            return
        find_loads(getattr(node, 'inner', None), j, out)
    for j, (name, ia, fa, res) in enumerate(calls):
        for x in ia + fa:
            lst = []
            find_loads(x, j, lst)
            for ld in lst:
                if id(ld) not in hoist:
                    hoist[id(ld)] = [f'l{len(hoist)}', ld.at, ld]
    arg_types = {}
    def call_text(j):
        name, ia, fa, res = calls[j]
        parts = [expr(x) for x in ia] + [expr(x) for x in fa]
        if name.startswith('@V'):
            _, vp, sl, n = name.split('_') if False else (None,) + tuple(name[2:].split('_'))
            return f'((VT{vp}*){parts[0]})->v{sl}(' + ', '.join(parts[1:]) + ')'
        return f'SBC_{symaddr[name]:X}(' + ', '.join(parts) + ')'
    # callee signature inference
    for j, (name, ia, fa, res) in enumerate(calls):
        if name.startswith('@V'):
            vp, sl, n = name[2:].split('_')
            VSLOTS.setdefault(vp, {}).setdefault(sl, set()).add(n)
            continue
        ps = []
        for x in ia:
            if getattr(x, 'isne', False):
                ps.append('bool')
            elif getattr(x, 'cast', None):
                ps.append(x.cast)
            else:
                ps.append('int')
        ps += ['f32'] * len(fa)
        ret_t = 'int'
        sigs.setdefault(name, collections.Counter())[(ret_t, tuple(ps))] += 1
    stmts = []
    ifi = IFINFO[0]
    if ifi is not None:
        cj = ifi['start'] - 1
        inline[cj] = True
        if ret is not None:
            inline[last] = False
            uses[last] -= 1
        ret = None
    EMITTED.clear()
    def emit_hoisted(j, ind):
        for key, (var, at, ld) in sorted(hoist.items(), key=lambda kv: kv[1][2].seq):
            if at == j and not EMITTED.get(key):
                src, k, t = ld.load
                stmts.append(f'{ind}{t} {var} = *({t}*)((u8*){expr(src)} + 0x{k:X});')
                EMITTED[key] = True
    for j in range(len(calls)):
        if ifi is not None and j == ifi['start']:
            emit_hoisted(j, '    ')
            c = call_text(cj)
            stmts.append(f'    if ({"!" if ifi["neg"] else ""}(u8){c}) {{')
        ind = '        ' if (ifi is not None and ifi['start'] <= j < ifi['end']) else '    '
        if ifi is not None and j == ifi['end'] and j > ifi['start']:
            stmts.append('    }')
        if not (ifi is not None and j == ifi['start']):
            emit_hoisted(j, ind)
        if inline[j]:
            continue
        if uses[j] == 0:
            stmts.append(f'{ind}{call_text(j)};')
        else:
            stmts.append(f'{ind}int t{j} = {call_text(j)};')
    if ifi is not None and ifi['end'] == len(calls):
        if ifi['end'] == ifi['start']:
            stmts.append(f'    if ({"!" if ifi["neg"] else ""}(u8){call_text(cj)}) {{')
        stmts.append('    }')
    if ret is not None:
        stmts.append(f'    return {expr(ret)};')
        rt = 'bool' if getattr(ret, 'isne', False) else 'int'
    else:
        rt = 'void'
    np = (max(ui) + 1) if ui else 0
    nf = (max(uf) + 1) if uf else 0
    params = [f'int p{i}' for i in range(np)] + [f'f32 fp{i}' for i in range(nf)]
    return f'{rt} {fname}(' + ', '.join(params) + ') {\n' + '\n'.join(stmts) + '\n}\n'


def main():
    alone_asm, prefix, out, rowsout = sys.argv[1:5]
    symaddr = {}
    for l in open(f'{W}/config/GHEE91/alone/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
        if m:
            symaddr[m.group(1)] = int(m.group(2), 16)
    for l in open(f'{W}/config/GHEE91/script_callees.tsv'):
        if l.startswith('#'):
            continue
        cols = l.rstrip('\n').split('\t')
        if len(cols) == 4 and cols[2] != 'DATA':
            KNOWN[int(cols[0], 16)] = cols[3].split(',')
    for l in open(f'{W}/config/GHEE91/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
        if m and m.group(1) not in symaddr:
            symaddr[m.group(1)] = int(m.group(2), 16)
    for l in open(f'{W}/config/GHEE91/alone/symbols.txt'):
        m = re.match(r'(\S+) = \.(data|bss|rodata):0x([0-9A-F]+);', l)
        if m:
            DATAADDR[m.group(1)] = int(m.group(3), 16)
    if len(sys.argv) > 5:
        # server mode: callee, function and data names map to alone addresses
        mp = json.load(open(sys.argv[5]))
        symaddr = mp['text']
        DATAADDR.clear()
        DATAADDR.update(mp['data'])
    sigs = {}
    gen = []
    ok = 0
    reasons = collections.Counter()
    for name, lines in parse(alone_asm):
        addr = symaddr.get(name)
        if addr is None:
            gen.append((name, None, None))
            continue
        fname = f'{prefix}{addr:X}'
        try:
            del DREFS[:]
            calls, r, f, ui, uf, body = sim(lines, symaddr)
            for dn in DREFS:
                if dn not in DATAADDR:
                    raise Unsupported('no data addr ' + dn)
            text = render(calls, r, f, ui, uf, symaddr, sigs, fname)
            gen.append((name, fname, text))
            ALLDREFS.update(DREFS)
            ok += 1
        except Unsupported as e:
            reasons[str(e)[:30]] += 1
            gen.append((name, None, None))
    print('ok', ok, 'of', len(gen))
    for k, v in reasons.most_common(8):
        print(' ', v, k)
    json.dump({'drefs': sorted(ALLDREFS), 'vslots': {k: {s2: sorted(v) for s2, v in d.items()} for k, d in VSLOTS.items()}, 'gen': gen, 'sigs': {k: [[list(s[0:1]) + [list(s[1])], c] for s, c in v.items()] for k, v in sigs.items()}}, open(rowsout, 'w'))


if __name__ == '__main__':
    main()
