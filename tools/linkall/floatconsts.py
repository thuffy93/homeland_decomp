#!/usr/bin/env python3
# floatconsts.py: compare, per function, the float/double constants the code
# loads (lfs/lfd of a .rodata/.sdata2 object) in the original asm and in our
# compiled object. A function that loads a different value computes something
# else, though objdiff may score it well (a wrong radius, scale or epsilon).
#
# Known blind spot: a load through a base register (a pool address in a
# register, lfs off(rN)) carries no relocation in our object, so its value
# shows as orig-only though the function has it (SCreature::OnHitSpecial,
# MoveZone); check those by hand.
#
# usage: python3 tools/linkall/floatconsts.py [module ...]   (after ninja;
#        default alone client server)
import os, re, struct, subprocess, sys
from collections import Counter
from pathlib import Path

B = Path('build') / os.environ.get('HOMELAND_VERSION', 'GHEJ91'); BIN = 'build/binutils/powerpc-eabi-'
LOAD = re.compile(r'^(lfs|lfd|lfsu|lfdu|lfsx|lfdx|psq_l)\b')


def orig_values(mod):
    """symbol -> list of floats (from .float/.double, or .4byte words)"""
    vals = {}
    for f in (B / mod / 'asm').rglob('*.s'):
        cur = None
        for line in f.read_text().splitlines():
            s = line.strip()
            m = re.match(r'^\.obj ("[^"]+"|[^,\s]+),', s)
            if m:
                cur = m.group(1).strip('"'); vals[cur] = []; continue
            if s.startswith('.endobj'):
                cur = None; continue
            if cur is None:
                continue
            m = re.match(r'^\.(float|double)\s+(\S+)', s)
            if m:
                try:
                    v = float(m.group(2))
                    if m.group(1) == 'float':  # dtk prints the f32 in decimal: read it back as an f32
                        v = struct.unpack('>f', struct.pack('>f', v))[0]
                    vals[cur].append(v)
                except ValueError: pass
                continue
            m = re.match(r'^\.4byte\s+(0x[0-9A-Fa-f]+)$', s)
            if m:
                vals[cur].append(struct.unpack('>f', struct.pack('>I', int(m.group(1), 16)))[0])
    return vals


def orig_funcs(mod, vals):
    out = {}
    for f in (B / mod / 'asm').rglob('*.s'):
        fn = None
        for line in f.read_text().splitlines():
            m = re.match(r'^\.fn (\S+),', line)
            if m: fn = m.group(1); out[fn] = Counter(); continue
            if line.startswith('.endfn'): fn = None; continue
            m = re.search(r'\*/\s+(\w+)\s+f\d+,\s*(\S+?)@(?:l|sda21)\(', line)
            if fn and m and LOAD.match(m.group(1)):
                sym = m.group(2); dbl = m.group(1).startswith('lfd')
                v = vals.get(sym)
                if v: out[fn][v[0]] += 1
    return out


def ours_funcs(mod):
    out = {}
    for o in (B / 'src' / mod).rglob('*.o'):
        # section contents and symbols
        syms = {}
        for line in subprocess.run([BIN + 'objdump', '-t', str(o)], capture_output=True, text=True).stdout.splitlines():
            m = re.match(r'^([0-9a-f]{8}) .{7} (\.\S+)\s+[0-9a-f]{8} (\S+)$', line)
            if m: syms[m.group(3)] = (m.group(2), int(m.group(1), 16))
        data = {}
        for sec in ('.rodata', '.sdata2', '.data'):
            txt = subprocess.run([BIN + 'objdump', '-s', '-j', sec, str(o)], capture_output=True, text=True).stdout
            b = bytearray()
            for line in txt.splitlines():
                m = re.match(r'^ ([0-9a-f]{4,8}) ((?:[0-9a-f]{2,8} ?){1,4})', line)
                if m:
                    off = int(m.group(1), 16)
                    hexs = m.group(2).replace(' ', '')
                    if len(b) < off: b.extend(b'\0' * (off - len(b)))
                    b[off:off + len(hexs) // 2] = bytes.fromhex(hexs)
            data[sec] = bytes(b)
        dis = subprocess.run([BIN + 'objdump', '-dr', str(o)], capture_output=True, text=True).stdout
        fn = None; last = None
        for line in dis.splitlines():
            m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
            if m: fn = m.group(1); out[fn] = Counter(); continue
            m = re.match(r'^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(\w+)', line)
            if m: last = m.group(1); continue
            m = re.search(r'R_PPC_(?:ADDR16_LO|EMB_SDA21)\s+(\S+?)(?:\+(0x[0-9a-f]+))?$', line.strip())
            if m and fn and last and LOAD.match(last):
                sym, add = m.group(1), int(m.group(2), 16) if m.group(2) else 0
                if sym in syms:
                    sec, off = syms[sym]
                elif sym in data:
                    sec, off = sym, 0
                else:
                    continue
                off += add; d = data.get(sec, b'')
                if last.startswith('lfd') and off + 8 <= len(d):
                    v = struct.unpack('>d', d[off:off + 8])[0]
                elif off + 4 <= len(d):
                    v = struct.unpack('>f', d[off:off + 4])[0]
                else:
                    continue
                out[fn][v] += 1
    return out


for mod in sys.argv[1:] or ['alone', 'client', 'server']:
    vals = orig_values(mod)
    O = orig_funcs(mod, vals); N = ours_funcs(mod)
    MAGIC = {4503599627370496.0, 4503601774854144.0, 176.0, 176.000006}  # int->float conversion double, read as float or double
    def norm(c):
        return {round(v, 5) for v in c if v not in MAGIC and round(v, 4) not in (176.0,)}
    for fn in sorted(N):
        if fn not in O or fn.startswith('__sinit'):
            continue
        a, b = norm(O[fn]), norm(N[fn])
        if not a and not b:
            continue
        if a - b and (b - a or not b):  # a value the original loads that ours doesn't
            print(f'{mod} {fn}: orig-only {sorted(a - b)} ours-only {sorted(b - a)}')
