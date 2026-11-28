#!/usr/bin/env python3
# krfit.py <fn> [<fn> ...] [--param N] : tries the two ways the original
# passes a short argument without the caller's extsh, for an AVE-TCP
# function that every unit may call:
#   s16   the parameter (index N, or each u32/s32/int parameter in turn) is
#         `s16` in the definition and every prototype;
#   kr    the definition is old-style (K&R) and every prototype becomes
#         `T fn();` (callers pass the promoted int, the callee converts).
# Each variant is scored on every unit that names the function (objdiff-cli,
# one JSON run per unit) and kept only if no function in those units drops
# and at least one rises. Always confirm a kept change with report.json.
import json, re, subprocess, sys
from pathlib import Path

SRC = sorted(Path('src/avetcp').glob('*.c'))
HDR = Path('include/avetcp/avetcp.h')


def unit_scores(unit):
    o = 'build/GHEE91/src/avetcp/%s.o' % unit
    r = subprocess.run(['ninja', o], capture_output=True, text=True)
    if r.returncode:
        return None
    nm = subprocess.run(['build/binutils/powerpc-eabi-nm', o], capture_output=True, text=True).stdout
    first = next(l.split()[2] for l in nm.splitlines() if len(l.split()) == 3 and l.split()[1] in 'Tt')
    out = Path('build/codegen/krfit.json')
    out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(['build/tools/objdiff-cli', 'diff', '-p', '.', '-u', 'main/avetcp/' + unit, '-o', str(out), first],
                   capture_output=True)
    d = json.load(open(out))
    return {s['name']: s.get('match_percent', 0) for s in d['right']['symbols'] if s.get('kind') == 'SYMBOL_FUNCTION'}


def users(fn):
    files = [p for p in SRC if re.search(r'\b%s\b' % fn, p.read_text())]
    hdr = re.search(r'\b%s\b' % fn, HDR.read_text()) is not None
    return files, hdr


def score(units):
    s = {}
    for u in units:
        r = unit_scores(u)
        if r is None:
            return None
        s.update({(u, k): v for k, v in r.items()})
    return s


# a top-level declaration or definition: TYPE fn(PARAMS) followed by ; or {
DECL = r'^((?:[\w*]+\s+)*?[\w*]+\s*\**)\b(%s)\s*\(([^()]*)\)\s*(;|\{|\n\{)'


def params(p):
    p = p.strip()
    if p in ('', 'void'):
        return []
    return [x.strip() for x in p.split(',')]


def split_param(x):
    m = re.match(r'^(.*?)(\w+)$', x)
    if not m or not m.group(1).strip():
        return None
    return m.group(1).strip(), m.group(2)


def variant_s16(text, fn, idx):
    def rep(m):
        ps = params(m.group(3))
        if idx >= len(ps):
            return m.group(0)
        sp = split_param(ps[idx])
        if sp is None:
            if ps[idx] in ('u32', 's32', 'int', 'u16'):
                ps[idx] = 's16'
            else:
                return m.group(0)
        else:
            t, n = sp
            if t not in ('u32', 's32', 'int', 'u16', 'unsigned int'):
                return m.group(0)
            ps[idx] = 's16 ' + n
        return '%s%s(%s)%s' % (m.group(1), m.group(2), ', '.join(ps), m.group(4))
    return re.sub(DECL % re.escape(fn), rep, text, flags=re.M)


def variant_kr(text, fn):
    def rep(m):
        ps = params(m.group(3))
        if m.group(4) == ';':
            return '%s%s()%s' % (m.group(1), m.group(2), m.group(4))
        if not ps:
            return m.group(0)
        sps = [split_param(x) for x in ps]
        if any(s is None for s in sps) or any('float' in s[0] or 'f32' in s[0] or 'double' in s[0] for s in sps):
            return m.group(0)
        names = ', '.join(s[1] for s in sps)
        decls = ''.join('%s %s;\n' % (t, n) for t, n in sps)
        return '%s%s(%s)\n%s{' % (m.group(1), m.group(2), names, decls)
    return re.sub(DECL % re.escape(fn), rep, text, flags=re.M)


def trial(fn, label, transform):
    files, hdr = users(fn)
    units = [p.stem for p in files]
    if hdr:
        units = [p.stem for p in SRC if '#include "avetcp/avetcp.h"' in p.read_text() or p in files]
    saved = {p: p.read_text() for p in files}
    hsaved = HDR.read_text()
    new = {p: transform(t) for p, t in saved.items()}
    hnew = transform(hsaved) if hdr else hsaved
    if all(new[p] == saved[p] for p in files) and hnew == hsaved:
        return False
    base = score(units)
    if base is None:
        print('%s: does not build' % fn)
        return False
    for p in files:
        if new[p] != saved[p]:
            p.write_text(new[p])
    if hnew != hsaved:
        HDR.write_text(hnew)
    after = score(units)
    ok = after is not None and all(after.get(k, 0) >= v - 1e-6 for k, v in base.items()) and any(
        after.get(k, 0) > v + 1e-6 for k, v in base.items())
    if ok:
        ups = ['%s %.1f->%.1f' % (k[1], base[k], after[k]) for k in base if after.get(k, 0) > base[k] + 1e-6]
        print('%s %s: kept (%s)' % (fn, label, ', '.join(ups)))
        return True
    for p, t in saved.items():
        p.write_text(t)
    HDR.write_text(hsaved)
    for u in units:
        subprocess.run(['ninja', 'build/GHEE91/src/avetcp/%s.o' % u], capture_output=True)
    print('%s %s: no' % (fn, label))
    return False


args = [a for a in sys.argv[1:] if not a.startswith('--')]
pidx = next((int(a.split('=')[1]) for a in sys.argv[1:] if a.startswith('--param=')), None)
for fn in args:
    if trial(fn, 'kr', lambda t: variant_kr(t, fn)):
        continue
    idxs = [pidx] if pidx is not None else range(8)
    for i in idxs:
        if trial(fn, 's16 #%d' % i, lambda t, i=i: variant_s16(t, fn, i)):
            break
