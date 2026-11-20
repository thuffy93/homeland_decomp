#!/usr/bin/env python3
"""Drive genwrap output into a shared source, callee rows and symbol names.

usage: wrapdrive.py <alone unit> <server unit> <prefix> <source name> <header comment>
"""
import json, re, subprocess, sys, collections

from pathlib import Path as _Path
import os as _os
_ROOT = _Path(__file__).resolve().parents[2]
W = str(_ROOT)
S = _os.environ.get('CODEGEN_TMP', str(_ROOT / 'build' / 'codegen'))
_os.makedirs(S, exist_ok=True)

au, su, prefix, srcname, comment = sys.argv[1:6]

subprocess.run(f'{W}/tools/codegen/show.sh alone/{au} | grep -v skip > {S}/wa.s', shell=True, check=True)
subprocess.run(f'{W}/tools/codegen/show.sh server/{su} | grep -v skip > {S}/ws.s', shell=True, check=True)
subprocess.run(['python3', f'{W}/tools/codegen/genwrap.py', f'{S}/wa.s', prefix, '/dev/null', f'{S}/wg.json'], check=True)
d = json.load(open(f'{S}/wg.json'))


def parse(p, pat=r'bl (\S+)$'):
    fns = []
    cur = None
    for l in open(p):
        m = re.match(r'\.fn (\S+), ', l)
        if m:
            cur = [m.group(1), []]
            fns.append(cur)
            continue
        if cur:
            m2 = re.search(pat, l.strip())
            if m2:
                cur[1].append(m2.group(1))
    return fns


a = parse(f'{S}/wa.s')
s = parse(f'{S}/ws.s')
assert len(a) == len(s), (len(a), len(s))
pairs = {}
fnpair = {}
for (fa, ca), (fs, cs) in zip(a, s):
    fnpair[fa] = fs
    if len(ca) == len(cs):
        for x, y in zip(ca, cs):
            pairs[x] = y


def syms(mod):
    m = {}
    for l in open(f'{W}/config/GHEE91/{mod}/symbols.txt'):
        x = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
        if x:
            m[x.group(1)] = int(x.group(2), 16)
    return m


A = syms('alone')
Sv = syms('server')
for l in open(f'{W}/config/GHEE91/symbols.txt'):
    x = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
    if x:
        A.setdefault(x.group(1), int(x.group(2), 16))
        Sv.setdefault(x.group(1), int(x.group(2), 16))
tp = f'{W}/config/GHEE91/script_callees.tsv'
lines = open(tp).read().splitlines(True)
have = {l.split('\t')[0]: l for l in lines if not l.startswith('#')}
add = []
conflicts = []
missing = set()
for name, sl in d['sigs'].items():
    (rt, ps) = max(sl, key=lambda x: x[1])[0]
    key = f'{A[name]:08X}'
    sig = ','.join(ps) if ps else 'void'
    if key in have:
        old = have[key].rstrip('\n').split('\t')
        if old[3] != sig:
            conflicts.append((name, old[3], sig))
        continue
    if A[name] >= 0x80000000 or (name not in pairs and name in Sv and not name.startswith('fn_')):
        pairs[name] = name  # main.dol, or the same name in both modules
    if name not in pairs or pairs[name] not in Sv:
        print('no server pair for', name)
        missing.add(name)
        continue
    add.append(f'{key}\t{Sv[pairs[name]]:08X}\t{rt}\t{sig}\n')
head = [l for l in lines if l.startswith('#')]
body = sorted([l for l in lines if not l.startswith('#')] + add)
open(tp, 'w').write(''.join(head + body))
print('callee rows added', len(add), 'signature conflicts', conflicts[:5])
subprocess.run(['python3', f'{W}/tools/gen_script_callees.py'], check=True)

out = [f'// {comment}\n// Generated from the assembly: simple call chains only; the callees are\n'
       '// reached through game/ScriptBuiltinCallees.h by their alone address.\n'
       '// Function names are placeholders (their alone address).\n'
       '// NONMATCHING: the other functions of this unit are not written yet.\n'
       '#include "types.h"\n#define SBD_DECLARE\n#include "game/ScriptBuiltinCallees.h"\n']
conflict_names = {c[0] for c in conflicts} | missing
# server pass: map server names to alone addresses
smap = {}
for an, sn in pairs.items():
    if an in A:
        smap[sn] = A[an]
for an, sn in fnpair.items():
    if an in A:
        smap[sn] = A[an]
# every callee row gives a server name -> alone address pair too
s_by_addr = {v: k for k, v in Sv.items()}
for l in open(tp):
    if l.startswith('#'):
        continue
    cols = l.rstrip('\n').split('\t')
    if len(cols) == 4 and cols[2] != 'DATA':
        sn = s_by_addr.get(int(cols[1], 16))
        if sn is not None:
            smap[sn] = int(cols[0], 16)  # the table is authoritative
# data labels pair by their order of @ha references
dpairs = {}
for (fa, ca), (fs, cs) in zip(parse(f'{S}/wa.s', r'(\w+)@ha'), parse(f'{S}/ws.s', r'(\w+)@ha')):
    if len(ca) == len(cs):
        for x, y in zip(ca, cs):
            dpairs[x] = y
AD = {}
SD = {}
for mod, dd in (('alone', AD), ('server', SD)):
    for l in open(f'{W}/config/GHEE91/{mod}/symbols.txt'):
        x = re.match(r'(\S+) = \.(data|bss|rodata):0x([0-9A-F]+);', l)
        if x:
            dd[x.group(1)] = int(x.group(3), 16)
sdmap = {}
drows = []
for dn in d.get('drefs', []):
    sn = dpairs.get(dn)
    if sn is None or sn not in SD or dn not in AD:
        print('no server data pair', dn)
        continue
    sdmap[sn] = AD[dn]
    key = f'{AD[dn]:08X}'
    if key not in have:
        drows.append(f'{key}\t{SD[sn]:08X}\tDATA\tint\n')
lines2 = open(tp).read().splitlines(True)
head2 = [l for l in lines2 if l.startswith('#')]
body2 = sorted([l for l in lines2 if not l.startswith('#')] + drows)
open(tp, 'w').write(''.join(head2 + body2))
subprocess.run(['python3', f'{W}/tools/gen_script_callees.py'], check=True)
json.dump({'text': smap, 'data': sdmap}, open(f'{S}/wsmap.json', 'w'))
subprocess.run(['python3', f'{W}/tools/codegen/genwrap.py', f'{S}/ws.s', prefix, '/dev/null', f'{S}/wgs.json', f'{S}/wsmap.json'], check=True)
ds = json.load(open(f'{S}/wgs.json'))
stext = {}
for (an, fn, t), (sn, fn2, t2) in zip(d['gen'], ds['gen']):
    stext[an] = t2
# classes for virtual calls: vptr offset -> slots
vbad = set()
allv = {}
for src in (d.get('vslots', {}), ds.get('vslots', {})):
    for vp, sl in src.items():
        for k, v in sl.items():
            allv.setdefault(vp, {}).setdefault(k, set()).update(v)
for vp, slots in allv.items():
    lines_ = [f'struct VT{vp} {{'] + ([f'    u8 unk0[0x{vp}];'] if int(vp, 16) else [])
    hi = max(int(sl, 16) for sl in slots)
    for off in range(8, hi + 4, 4):
        sl = f'{off:X}'
        ks = sorted(slots.get(sl, {'v'}))
        k = ks[-1]
        if len(ks) > 1:
            vbad.add(f'VT{vp}*)')
        params = [('f32' if c == 'f' else 'int') for c in k if c != 'v']
        lines_.append(f'    virtual int v{sl}(' + ', '.join(params) + ');')
    lines_.append('};\n')
    out.append('\n'.join(lines_))

import os
handp = f'{W}/src/shared/{srcname}.hand.inc'
hand = open(handp).read() if os.path.exists(handp) else ''
m2cp = f'{W}/src/shared/{srcname}.m2c.inc'
m2ctext = open(m2cp).read() if os.path.exists(m2cp) else ''
handonly = hand
hand = hand + m2ctext  # functions defined in either file are skipped
def fix_returns(text):
    # match the tail callee's return type from the table (void: no return)
    for key, row in have.items():
        rtype = row.split('\t')[2]
        if rtype not in ('void', 'int', 'DATA') and text.startswith('int '):
            if re.search(r'    return SBC_%X\(.*\);\n}' % int(key, 16), text):
                text = rtype + text[3:]
        if rtype == 'void':
            m2 = re.search(r'    return (SBC_%X\(.*\));\n}' % int(key, 16), text)
            if m2:
                text = text.replace(m2.group(0), '    ' + m2.group(1) + ';\n}')
                text = re.sub(r'^(int|bool) ', 'void ', text)
    return text


ren = {}
for name, fname, text in d['gen']:
    if not text:
        continue
    if re.search(r'\b%s\(' % fname, hand):
        continue  # hand-written
    if any(f'SBC_{A[c]:X}(' in text for c in conflict_names):
        continue
    text = fix_returns(text)
    t2 = stext.get(name)
    if t2 is not None:
        t2 = fix_returns(t2)
    if t2 is not None and t2 != text:
        h1, b1 = text.split('{', 1)
        h2, b2 = t2.split('{', 1)
        if h1 == h2:
            text = h1 + '{\n#ifdef MODULE_SERVER' + b2.rsplit('}', 1)[0] + '#else' + b1.rsplit('}', 1)[0] + '#endif\n}\n'
    out.append(text)
    m = re.match(r'[\w*]+ (\w+)\((.*?)\)', text)
    params = m.group(2)
    code = ''.join('f' if p.startswith('f32') else 'i' for p in params.split(', ') if p) or 'v'
    ren[name] = f'{fname}__F{code}'
# hand-written functions: rename them too (types from their definitions)
TYPECODE = {'int': 'i', 'f32': 'f', 'u8': 'Uc', 'u16': 'Us', 's16': 's', 'void*': 'Pv'}
for name, fname, text in d['gen']:
    hf = f'{prefix}{A[name]:X}' if name in A else None
    m = hf and re.search(r'^[\w*]+ %s\((.*?)\) \{' % hf, hand, re.M)
    if m:
        ps = [x.rsplit(' ', 1)[0] for x in m.group(1).split(', ') if x]
        if all(t in TYPECODE for t in ps):
            ren[name] = f'{hf}__F' + (''.join(TYPECODE[t] for t in ps) or 'v')
if handonly:
    out.append(f'#include "shared/{srcname}.hand.inc"\n')
if m2ctext:
    out.append(f'#include "shared/{srcname}.m2c.inc"\n')
open(f'{W}/src/shared/{srcname}.cpp', 'w').write('\n'.join(out))
for mod, src in (('alone', au), ('server', su)):
    open(f'{W}/src/{mod}/{src}.cpp', 'w').write(f'// See src/shared/{srcname}.cpp.\n#include "shared/{srcname}.cpp"\n')
for mod in ('alone', 'server'):
    p = f'{W}/config/GHEE91/{mod}/symbols.txt'
    t = open(p).read()
    n = 0
    for an, new in ren.items():
        old = an if mod == 'alone' else fnpair[an]
        t, c = re.subn(r'^' + re.escape(old) + r' = ', new + ' = ', t, flags=re.M)
        n += c
    open(p, 'w').write(t)
    print(mod, 'renamed', n)
json.dump(ren, open(f'{S}/wren_{au}.json', 'w'))
