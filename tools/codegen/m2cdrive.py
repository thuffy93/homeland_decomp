#!/usr/bin/env python3
"""Draft a unit pair's unwritten functions with m2c and keep the ones that match.

usage: m2cdrive.py <alone unit> <server unit> <prefix> <source name>

Run after wrapdrive.py (rerun.sh) for the same unit pair. For every alone
function still named fn_2_*, m2c (--valid-syntax) drafts it and its server
twin; calls go through SBC_<alone address> with arguments cast to the callee
table's types (new callees get rows from m2c's prototypes), globals through
SBD_<alone address>. <source> is
folder/Name under src/shared. The drafts go to src/shared/<source>.m2c.inc, which the
generated source includes. Functions that fail to compile are dropped; after
a build, only functions matching 100% in at least one module are kept, and
they are renamed in both symbols.txt files.
"""
import json, os, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
W = str(ROOT)
M2C = os.environ.get('M2C', str(ROOT.parent / 'build' / 'm2c' / 'm2c.py')
                     if not (ROOT / 'build' / 'm2c').exists() else str(ROOT / 'build' / 'm2c' / 'm2c.py'))
PY = os.environ.get('M2C_PYTHON', 'python3')
for cand in (ROOT / 'build/permuter-venv/bin/python3', Path('/home/thuff/homeland_decomp/build/permuter-venv/bin/python3')):
    if cand.exists() and 'M2C_PYTHON' not in os.environ:
        PY = str(cand)
        break
if not Path(M2C).exists():
    M2C = '/home/thuff/homeland_decomp/build/m2c/m2c.py'
TMP = Path(os.environ.get('CODEGEN_TMP', ROOT / 'build' / 'codegen'))
TMP.mkdir(parents=True, exist_ok=True)

au, su, prefix, srcname = sys.argv[1:5]
ASM = {'alone': f'{W}/build/GHEE91/alone/asm/alone/{au}.s', 'server': f'{W}/build/GHEE91/server/asm/server/{su}.s'}
TSV = f'{W}/config/GHEE91/script_callees.tsv'
INC = Path(f'{W}/src/shared/{srcname}.m2c.inc')
SRC = Path(f'{W}/src/shared/{srcname}.cpp')
HAND = Path(f'{W}/src/shared/{srcname}.hand.inc')
KNOWN_TYPES = {'void', 's8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64', 'int', 'char',
               'bool', 'unsigned', 'signed', 'long', 'short', 'float', 'double', 'M2C_UNK', 'const',
               'ScriptValue'}
# types m2c should know (its context) and the drafts define (the .m2c.inc head)
CTX = TMP / 'm2c_ctx.h'
CTX.write_text('typedef signed char s8; typedef unsigned char u8; typedef signed short s16;\n'
               'typedef unsigned short u16; typedef signed long s32; typedef unsigned long u32;\n'
               'typedef float f32; typedef double f64;\n'
               'typedef struct ScriptValue { s32 mRaw; } ScriptValue;\n')
TYPES_HEAD = ('// the script engine\'s value (4 bytes; see ScriptValue1204A8.cpp)\n'
              'struct ScriptValue {\n    ScriptValue() {}\n    int mRaw;\n};\n')


def syms(path, kinds=('text',)):
    m = {}
    for l in open(path):
        x = re.match(r'(\S+) = \.(\w+):0x([0-9A-F]+);', l)
        if x and x.group(2) in kinds:
            m[x.group(1)] = int(x.group(3), 16)
    return m


def asm_fns(path):
    """[(name, [bl targets], [@ha labels])] in file order."""
    out = []
    cur = None
    for l in open(path):
        m = re.match(r'\.fn (\S+), ', l)
        if m:
            cur = [m.group(1), [], [], 0]
            out.append(cur)
            continue
        if cur is None:
            continue
        if re.match(r'/\* [0-9A-F]+ ', l):
            cur[3] += 1
        m = re.search(r'\tbl (\S+)$', l.rstrip('\n'))
        if m and not m.group(1).startswith(('_savegpr', '_restgpr', '_savefpr', '_restfpr')):
            cur[1].append(m.group(1))
        m = re.search(r'(\w+)@ha', l)
        if m:
            cur[2].append(m.group(1))
    return out


MAIN = syms(f'{W}/config/GHEE91/symbols.txt')
A = syms(f'{W}/config/GHEE91/alone/symbols.txt')
Sv = syms(f'{W}/config/GHEE91/server/symbols.txt')
for k, v in MAIN.items():
    A.setdefault(k, v)
    Sv.setdefault(k, v)
AD = syms(f'{W}/config/GHEE91/alone/symbols.txt', ('data', 'bss', 'rodata', 'sdata', 'sbss'))
SD = syms(f'{W}/config/GHEE91/server/symbols.txt', ('data', 'bss', 'rodata', 'sdata', 'sbss'))

fa_all, fs_all = asm_fns(ASM['alone']), asm_fns(ASM['server'])


def align(xs, ys):
    """Pair functions of the two modules: in order when the counts agree,
    else by matching shapes (size bucket, call count) in order."""
    if len(xs) == len(ys):
        return list(zip(xs, ys))
    import difflib
    sig = lambda f: (len(f[1]), f[3] // 8)
    sm = difflib.SequenceMatcher(None, [sig(f) for f in xs], [sig(f) for f in ys], autojunk=False)
    out = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal' or (tag == 'replace' and i2 - i1 == j2 - j1):
            out += list(zip(xs[i1:i2], ys[j1:j2]))
    return out


pairs_ = align(fa_all, fs_all)
fa = [a for a, b in pairs_]
fs = [b for a, b in pairs_]
fnpair = {a[0]: s[0] for a, s in zip(fa, fs)}
print('paired', len(fnpair), 'of', len(fa_all), '/', len(fs_all))

rows = {}
for l in open(TSV):
    if l.startswith('#') or not l.strip():
        continue
    c = l.rstrip('\n').split('\t')
    rows[int(c[0], 16)] = c
# server name -> alone address (callees and data)
s_by_addr = {v: k for k, v in Sv.items()}
sd_by_addr = {v: k for k, v in SD.items()}
s2a = {}
s2ad = {}
for addr, c in rows.items():
    sa = int(c[1], 16)
    if c[2] == 'DATA':
        if sa in sd_by_addr:
            s2ad[sd_by_addr[sa]] = addr
    elif sa in s_by_addr:
        s2a[s_by_addr[sa]] = addr
for (an, ac, ah, _), (sn, sc, sh, _) in zip(fa, fs):
    if an in A:
        s2a.setdefault(sn, A[an])
    if len(ac) == len(sc):
        for x, y in zip(ac, sc):
            if x in A:
                s2a.setdefault(y, A[x])
    if len(ah) == len(sh):
        for x, y in zip(ah, sh):
            if x in AD:
                s2ad.setdefault(y, AD[x])
for k, v in MAIN.items():
    s2a.setdefault(k, v)
for k in Sv:
    if k in A and not k.startswith('fn_'):
        s2a.setdefault(k, A[k])
a2s = {}
for sn, aa in s2a.items():
    if sn in Sv:
        a2s.setdefault(aa, Sv[sn])
a2sd = {}
for sn, aa in s2ad.items():
    if sn in SD:
        a2sd.setdefault(aa, SD[sn])

hand = HAND.read_text() if HAND.exists() else ''
targets = [a[0] for a in fa if a[0].startswith('fn_2_') and f'{prefix}{A[a[0]]:X}(' not in hand]


def m2c(asm, fn):
    r = subprocess.run([PY, M2C, '--target', 'ppc-mwcc-c++', '--valid-syntax', '--comment-style', 'none',
                        '--context', str(CTX), '-f', fn, asm], capture_output=True, text=True, timeout=120)
    return r.stdout if r.returncode == 0 else None


def norm_type(t):
    t = re.sub(r'\w+(?:::\w+)+', 'void', t.strip())
    t = re.sub(r'\b(?:struct|union|enum)\s+', '', t)
    words = re.findall(r'[A-Za-z_]\w*', t)
    for w in words:
        if w not in KNOWN_TYPES:
            t = re.sub(r'\b%s\b' % w, 'void', t)
    t = t.replace('M2C_UNK', 'int')
    t = re.sub(r'\bs32\b', 'int', t)
    return re.sub(r'\s+\*', '*', t)


def split_args(s, i):
    """s[i] is just past '('; returns (args, index after ')')."""
    depth = 0
    args = []
    cur = ''
    while i < len(s):
        ch = s[i]
        if ch in '([':
            depth += 1
        elif ch in ')]':
            if depth == 0:
                if cur.strip():
                    args.append(cur.strip())
                return args, i + 1
            depth -= 1
        elif ch == ',' and depth == 0:
            args.append(cur.strip())
            cur = ''
            i += 1
            continue
        cur += ch
        i += 1
    raise ValueError('unbalanced')


class Fail(Exception):
    pass


newrows = {}


def transform(text, mod):
    """m2c output -> (signature line, body) with SBC/SBD names, or Fail."""
    if text is None or 'M2C_ERROR' in text or '?' in text:
        raise Fail('m2c')
    protos = {}
    datas = {}
    lines = text.split('\n')
    i = 0
    while i < len(lines) and not re.match(r'^[\w*\s]+ fn_\d_\w+\(.*\) \{$', lines[i]) and not re.match(r'^\S.*\) \{$', lines[i]):
        l = lines[i]
        m = re.match(r'^(?:extern )?(.+?)\b(\w+)\((.*)\);$', l)
        if m:
            protos[m.group(2)] = (m.group(1), m.group(3))
        m = re.match(r'^(?:static |extern |static extern )([^()]+?)\s*\b(\w+)(\[[^\]]*\])?;$', l)
        if m:
            t_ = 's32*' if m.group(1).strip() == 'M2C_UNK' else m.group(1)
            datas[m.group(2)] = (t_, bool(m.group(3)))
        i += 1
    if i >= len(lines):
        raise Fail('no body')
    head = lines[i]
    body = '\n' + '\n'.join(lines[i + 1:]).rstrip()
    if not body.endswith('}'):
        raise Fail('body')
    body = body[:-1]
    m = re.match(r'^(.+?)\b(fn_\d_\w+)\((.*)\) \{$', head)
    if not m:
        raise Fail('head')
    rt, fname, ps = norm_type(m.group(1)), m.group(2), m.group(3)
    addr = A[fname] if mod == 'alone' else s2a.get(fname)
    if addr is None:
        raise Fail('no addr')
    params = []
    if ps.strip() and ps.strip() != 'void':
        for p in ps.split(','):
            p = p.strip()
            mm = re.match(r'^(.*?)(\w+)$', p)
            pt = norm_type(mm.group(1))
            if pt == 'void':
                raise Fail('struct param')
            params.append(f'{pt} {mm.group(2)}')
    sig = f'{rt} {prefix}{addr:X}(' + ', '.join(params) + ')'
    # callees
    def callee_addr(name):
        if mod == 'alone':
            return A.get(name)
        return s2a.get(name)
    pat = re.compile(r'\b(%s)\(' % '|'.join(map(re.escape, protos))) if protos else None

    def rewrite(text):
        if pat is None:
            return text
        out = ''
        pos = 0
        while True:
            m2 = pat.search(text, pos)
            if not m2:
                break
            name = m2.group(1)
            args, end = split_args(text, m2.end())
            ca = callee_addr(name)
            if ca is None:
                raise Fail('callee ' + name)
            prt, pps = protos[name]
            mtypes = []
            if pps.strip() not in ('', 'void'):
                for x in pps.split(','):
                    mm = re.match(r'^(.*?)(\w*)$', x.strip())
                    mtypes.append(norm_type(mm.group(1) if mm.group(2) and mm.group(1).strip() else x))
            row = rows.get(ca) or newrows.get(ca)
            if row is None:
                sa = ca if ca >= 0x80000000 else a2s.get(ca)
                if sa is None:
                    raise Fail('no server callee ' + name)
                if len(mtypes) != len(args):
                    mtypes = ['int'] * len(args)
                row = [f'{ca:08X}', f'{sa:08X}', norm_type(prt) if 'M2C_UNK' not in prt else 'int', ','.join(mtypes) or 'void']
                if 'void' in mtypes or any('(' in t for t in mtypes + [row[2]]):
                    raise Fail('struct param ' + name)
                newrows[ca] = row
            ptypes = [] if row[3] == 'void' else row[3].split(',')
            if len(ptypes) != len(args):
                raise Fail('argc ' + name)
            targs = [f'({t})({rewrite(x)})' for t, x in zip(ptypes, args)]
            call = f'SBC_{ca:X}(' + ', '.join(targs) + ')'
            want = norm_type(prt) if 'M2C_UNK' not in prt else None
            if want and want != row[2] and want != 'void':
                call = f'(({want}){call})'
            out += text[pos:m2.start()] + call
            pos = end
        return out + text[pos:]

    body = rewrite(body)
    body = data_subst(body, mod, datas)
    body = vcalls(body)
    body = re.sub(r'\bthis\b', 'this_', body)
    sig = re.sub(r'\bthis\b', 'this_', sig)
    # the leading block of local declarations: normalize their types
    bl = body.split('\n')
    for k in range(1, len(bl)):
        mm = re.match(r'^(    )([A-Za-z_][\w\s*]*?)\s*\b(\w+);$', bl[k])
        if not mm or mm.group(2).split()[0] in ('return', 'goto', 'if', 'while', 'do', 'else'):
            break
        bl[k] = f'{mm.group(1)}{norm_type(mm.group(2))} {mm.group(3)};'
    body = '\n'.join(bl)
    body = re.sub(r'M2C_FIELD\(((?:[^()]|\([^()]*\))*?), ([^,]+?), (0x[0-9A-Fa-f]+|\d+)\)', lambda mm: f'M2C_FIELD({mm.group(1)}, {norm_type(mm.group(2))}, {mm.group(3)})', body)
    return sig, body


def data_subst(text, mod, datas):
    for name, (t, arr) in datas.items():
        if mod == 'alone':
            da = AD.get(name)
        else:
            da = s2ad.get(name)
        if da is None:
            raise Fail('data ' + name)
        if da not in rows and da not in newrows:
            sa = a2sd.get(da)
            if sa is None:
                raise Fail('no server data ' + name)
            newrows[da] = [f'{da:08X}', f'{sa:08X}', 'DATA', 'int']
        nt = norm_type(t) if t.strip() not in ('', '?') else 's8'
        rep = f'(({nt}*)&SBD_{da:X})' if arr else f'(*({nt}*)&SBD_{da:X})'
        text = re.sub(r'(?<![\w.])%s\b(?!\()' % re.escape(name), rep, text)
    return text


def draft(fn):
    ta = transform(m2c(ASM['alone'], fn), 'alone')
    try:
        ts = transform(m2c(ASM['server'], fnpair[fn]), 'server')
    except Fail:
        ts = None
    sig, body = ta
    if ts is not None and ts[0] == sig and ts[1] != body:
        body = '\n#ifdef MODULE_SERVER' + ts[1] + '\n#else' + body + '\n#endif\n'
    return f'{sig} {{{body}}}\n'


VSTRUCTS = {}  # name -> definition


def vcalls(text):
    """m2c's virtual calls (a function pointer loaded through the vtable)
    -> calls through generated classes, so MWCC emits real virtual calls."""
    out = ''
    pos = 0
    while True:
        i = text.find('M2C_FIELD(', pos)
        if i < 0:
            break
        try:
            args, end = split_args(text, i + len('M2C_FIELD('))
        except ValueError:
            break
        if len(args) != 3 or '(**)(' not in args[1] or end >= len(text) or text[end] != '(':
            out += text[pos:i + 1]
            pos = i + 1
            continue
        owner = args[0]
        k = 0
        m = re.match(r'^\*(.+)$', owner, re.S)
        if m:
            obj = m.group(1)
        else:
            m = re.match(r'^M2C_FIELD\((.+), void\s*\*\*, (0x[0-9A-Fa-f]+|\d+)\)$', owner, re.S)
            if not m:
                out += text[pos:i + 1]
                pos = i + 1
                continue
            obj, k = m.group(1), int(m.group(2), 0)
        cargs, cend = split_args(text, end + 1)
        mt = re.match(r'^(.*?)\s*\(\*\*\)\((.*)\)$', args[1].strip(), re.S)
        off = int(args[2], 0)
        ret = norm_type(mt.group(1)) if mt.group(1).strip() != 'M2C_UNK' else 'int'
        ps = [x.strip() for x in mt.group(2).split(',')] if mt.group(2).strip() not in ('', 'void') else []
        if cargs and cargs[0].replace(' ', '') == obj.replace(' ', ''):
            cargs = cargs[1:]  # m2c passed this explicitly
            ps = ps[1:]
        # else: m2c left this in r3 (the object): pass it implicitly
        ps = ['int' if 'M2C_UNK' in x else norm_type(x) for x in ps]
        if any(x == 'void' or '(' in x for x in ps):
            raise Fail('vcall type')
        name = f'M2CV_{k:X}_{off:X}_' + '_'.join(re.sub(r'\W', 'p', x) for x in ps) + f'_{re.sub(chr(92) + "W", "p", ret)}'
        if name not in VSTRUCTS:
            body = [f'struct {name} {{'] + ([f'    u8 pad[0x{k:X}];'] if k else [])
            body += [f'    virtual void d{o:X}();' for o in range(8, off, 4)]
            body.append(f'    virtual {ret} f(' + ', '.join(ps) + ');')
            VSTRUCTS[name] = '\n'.join(body) + '\n};\n'
        out += text[pos:i] + f'(({name}*)({obj}))->f(' + ', '.join(cargs) + ')'
        pos = cend
    return out + text[pos:]


def write_inc(drafts):
    head = ('// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions\n'
            '// that match are kept. Placeholder names (alone address).\n'
            '#ifndef M2C_FIELD\n#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))\n#endif\n'
            '#ifndef M2C_BITWISE\n#define M2C_BITWISE(type, expr) ((type)(expr))\n#endif\n'
            '#ifndef M2C_UNK\n#define M2C_UNK int\n#endif\n#ifndef NULL\n#define NULL 0\n#endif\n')
    rest = PRIOR + ('\n' if PRIOR else '') + '\n'.join(d for _, d in drafts)
    if 'ScriptValue' in rest and 'struct ScriptValue {' not in head:
        head += TYPES_HEAD
    head += ''.join(VSTRUCTS[k] for k in sorted(VSTRUCTS) if k + '*' in rest)
    INC.write_text(head + '\n' + rest)


# functions kept by earlier runs (already renamed, so not targets again)
PRIOR = ''
if INC.exists():
    t = INC.read_text().replace('\r\n', '\n')
    k = t.find('\n\n')
    PRIOR = t[k + 1:].rstrip('\n') + '\n' if k >= 0 and t[k + 1:].strip() else ''
NPRIOR = len(re.findall(r'^\S.*\) \{', PRIOR, re.M))
if INC.exists():
    for m in re.finditer(r'^struct (M2CV_\w+) \{\n.*?^\};\n', INC.read_text().replace('\r\n', '\n'), re.M | re.S):
        VSTRUCTS[m.group(1)] = m.group(0)
PRIOR = PRIOR.replace('\r\n', '\n')
if os.environ.get('M2C_REWRITE_PRIOR'):
    try:
        PRIOR = vcalls(PRIOR)
    except Fail:
        pass


def add_rows():
    if not newrows:
        return
    lines = open(TSV).read().splitlines(True)
    head = [l for l in lines if l.startswith('#')]
    body = [l for l in lines if not l.startswith('#')]
    have = {l.split('\t')[0] for l in body}
    for ca, r in newrows.items():
        if r[0] not in have:
            body.append('\t'.join(r) + '\n')
    open(TSV, 'w').write(''.join(head + sorted(body)))
    subprocess.run(['python3', f'{W}/tools/gen_script_callees.py'], check=True)


def ensure_include():
    if not SRC.exists():
        SRC.write_text(f'// alone {au}, server {su}: functions drafted with m2c (see\n'
                       '// tools/codegen/README.md); the callees are reached through\n'
                       '// game/ScriptBuiltinCallees.h by their alone address. Function names\n'
                       '// are placeholders (their alone address).\n'
                       '// NONMATCHING: the other functions of this unit are not written yet.\n'
                       '#include "types.h"\n#define SBD_DECLARE\n#include "game/ScriptBuiltinCallees.h"\n')
        for mod, unit in (('alone', au), ('server', su)):
            Path(f'{W}/src/{mod}/{unit}.cpp').write_text(f'// See src/shared/{srcname}.cpp.\n#include "shared/{srcname}.cpp"\n')
    s = SRC.read_text()
    line = f'#include "shared/{srcname}.m2c.inc"\n'
    if line not in s:
        SRC.write_text(s.rstrip('\n') + '\n\n' + line)


def compile_errors(mod, unit):
    r = subprocess.run(['ninja', f'build/GHEE91/src/{mod}/{unit}.o'], cwd=W, capture_output=True, text=True)
    out = r.stdout + r.stderr
    with open(TMP / 'm2c_errors.log', 'a') as lg:
        for m in re.finditer(r'#\s+\d+: ([^\n]*)\n#\s+Error:[^\n]*\n#\s+([^\n]*)', out):
            lg.write(f'{m.group(2)} || {m.group(1).strip()[:160]}\n')
    bad = set()
    for m in re.finditer(r'In: src\\shared\\%s\.m2c\.inc[^\n]*\n(?:#[^\n]*\n){0,3}?#\s+(\d+):' % re.escape(srcname.replace('/', '\\')), out):
        bad.add(int(m.group(1)))
    if r.returncode != 0 and not bad:
        return None
    return bad


def main():
    drafts = []
    fails = {}
    for fn in targets:
        try:
            drafts.append((fn, draft(fn)))
        except (Fail, ValueError, subprocess.TimeoutExpired) as e:
            fails[str(e).split(' ')[0]] = fails.get(str(e).split(' ')[0], 0) + 1
    print('drafted', len(drafts), 'of', len(targets), 'failures', fails)
    add_rows()
    ensure_include()
    subprocess.run(['python3', 'configure.py'], cwd=W, capture_output=True)
    # drop functions with compile errors (MWCC stops at a few errors: repeat)
    for _ in range(200):
        write_inc(drafts)
        bad = set()
        for mod, unit in (('alone', au), ('server', su)):
            b = compile_errors(mod, unit)
            if b is None:
                print('build failed outside the drafts')
                return
            bad |= b
        if not bad:
            break
        text = INC.read_text().split('\n')
        starts = []
        for n, l in enumerate(text, 1):
            if re.match(r'^\S.*\) \{', l):
                starts.append(n)
        drop = set()
        for b in bad:
            k = max((j for j, st in enumerate(starts) if st <= b), default=None)
            if k is not None and k >= NPRIOR:
                drop.add(k - NPRIOR)
        if not drop:
            print('errors outside functions', sorted(bad)[:5])
            return
        drafts = [d for j, d in enumerate(drafts) if j not in drop]
    print('compiling', len(drafts))
    # rename by compiled names
    rename(drafts)
    subprocess.run(['python3', f'{W}/tools/gen_script_callees.py'], check=True)
    subprocess.run(['python3', 'configure.py'], cwd=W, capture_output=True)
    subprocess.run(['ninja'], cwd=W, capture_output=True)
    r = json.load(open(f'{W}/build/GHEE91/report.json'))
    pct = {}
    for u in r['units']:
        if u['name'] in (f'alone/alone/{au}', f'server/server/{su}'):
            mod = u['name'].split('/')[0]
            for f in u['functions']:
                pct.setdefault(f['name'], {})[mod] = f.get('fuzzy_match_percent', 0)
    keep = []
    for fn, d in drafts:
        nm = NEWNAME.get(fn)
        if nm and max(pct.get(nm, {}).values() or [0]) >= float(os.environ.get('M2C_KEEP_MIN', 100)):
            keep.append((fn, d))
    print('matching', len(keep), 'of', len(drafts))
    drop = [fn for fn, d in drafts if (fn, d) not in keep]
    with open(TMP / f'nearmiss_{au}.txt', 'w') as nm:
        for fn, d in drafts:
            if (fn, d) not in keep:
                pc = pct.get(NEWNAME.get(fn), {})
                nm.write(f'### {fn} {NEWNAME.get(fn)} alone {pc.get("alone", 0):.1f} server {pc.get("server", 0):.1f}\n{d}\n')
    unrename(drop)
    if len(fa_all) != len(fs_all):
        # pairs from shape alignment: rename server symbols only when they match
        unsure = [fn for fn, d in keep if pct.get(NEWNAME[fn], {}).get('server', 0) != 100]
        unrename(unsure, ('server',))
    write_inc(keep)
    subprocess.run(['python3', f'{W}/tools/gen_script_callees.py'], check=True)
    json.dump({fn: NEWNAME.get(fn) for fn, d in keep}, open(TMP / f'm2c_{au}.json', 'w'))


NEWNAME = {}


def rename(drafts):
    want = {f'{prefix}{A[fn]:X}': fn for fn, d in drafts}
    r = subprocess.run(['build/binutils/powerpc-eabi-nm', f'build/GHEE91/src/alone/{au}.o'], cwd=W, capture_output=True, text=True)
    for l in r.stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt':
            base = p[2].split('__F')[0]
            if base in want:
                NEWNAME[want[base]] = p[2]
    # names other sources use directly must stay (renaming breaks their link)
    used = subprocess.run(['grep', '-rhowE', r'fn_[24]_[0-9A-F]+', f'{W}/src', f'{W}/include'],
                          capture_output=True, text=True).stdout.split()
    own = {f'{Path(srcname).name}.m2c.inc', f'{Path(srcname).name}.cpp', 'ScriptBuiltinCallees.h'}  # the header follows renames
    for mod in ('alone', 'server'):
        path = f'{W}/config/GHEE91/{mod}/symbols.txt'
        t = open(path).read()
        for fn, new in NEWNAME.items():
            old = fn if mod == 'alone' else fnpair[fn]
            if old in used:
                files = subprocess.run(['grep', '-rlw', old, f'{W}/src', f'{W}/include'], capture_output=True, text=True).stdout.split()
                if any(Path(f).name not in own for f in files):
                    print('kept (used elsewhere):', mod, old)
                    continue
            t = re.sub(r'^' + re.escape(old) + r' = ', new + ' = ', t, flags=re.M)
        open(path, 'w').write(t)


def unrename(fns, mods=('alone', 'server')):
    for mod in mods:
        path = f'{W}/config/GHEE91/{mod}/symbols.txt'
        t = open(path).read()
        for fn in fns:
            new = NEWNAME.get(fn)
            if new:
                old = fn if mod == 'alone' else fnpair[fn]
                t = re.sub(r'^' + re.escape(new) + r' = ', old + ' = ', t, flags=re.M)
        open(path, 'w').write(t)


if __name__ == '__main__':
    main()
