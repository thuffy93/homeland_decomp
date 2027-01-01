#!/usr/bin/env python3
# m2cconv.py <unit> [--input FILE] [--force]: turn m2c's --valid-syntax
# drafts of a whole AVE-TCP unit into a compilable first source,
# src/avetcp/<unit>.c (batch 7's method, see docs/libraries/avetcp.md).
#
# Input: build/avetcp_m2c/<unit>.vs.m2c.c; when missing it is generated
# with `tools/avetcp/m2cunit.sh <unit> --valid-syntax`.
# What it does: unknown data becomes `extern u8 x[]` (and `&x` -> `x`),
# the unit's own functions are forward-declared with their definitions'
# signatures, other functions are declared K&R-style (`T f();`), names
# that include/avetcp/avetcp.h declares are left to the header,
# M2C_FIELD becomes the file's FIELD(expr, type*, off) macro, M2C_UNK s32,
# and `void *` locals u8 * (so offsets add bytes).
# Then run tools/avetcp/autofix.py <unit> a few times and fix the rest by
# hand (arity from the asm: m2c misses pass-through arguments and invents
# extra ones from leftover registers).
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
args = [a for a in sys.argv[1:] if not a.startswith('--')]
unit = args[0]
inp = None
if '--input' in sys.argv:
    inp = Path(sys.argv[sys.argv.index('--input') + 1])
    args = [a for a in args if a != str(inp)]
inp = inp or ROOT / ('build/avetcp_m2c/%s.vs.m2c.c' % unit)
out = ROOT / ('src/avetcp/%s.c' % unit)
if out.exists() and '--force' not in sys.argv:
    sys.exit('%s exists (use --force)' % out)
if not inp.exists():
    subprocess.run([str(ROOT / 'tools/avetcp/m2cunit.sh'), unit, '--valid-syntax'], check=True)
    (ROOT / ('build/avetcp_m2c/%s.m2c.c' % unit)).rename(inp)
src = inp.read_text()
hdr = (ROOT / 'include/avetcp/avetcp.h').read_text()
hdr_names = set(re.findall(r'\b(fn_[0-9A-F]{8}|lbl_[0-9A-Za-z_]+|g[A-Z]\w+)\b', hdr))
hdr_names |= set(re.findall(r'\b([a-z][a-z0-9]*_[a-z0-9_]+)\s*\(', hdr))  # API names

blocks = re.split(r'^// ==== (\S+)\n', src, flags=re.M)[1:]
fns = []  # (name, decl lines, body)
failed = []
for i in range(0, len(blocks), 2):
    name, txt = blocks[i], blocks[i + 1]
    lines = txt.split('\n')
    k = next((j for j, l in enumerate(lines) if re.match(r'^[\w].*\b%s\(.*\)\s*\{$' % re.escape(name), l)), None)
    if k is None:
        failed.append(name)
        continue
    fns.append((name, lines[:k], '\n'.join(lines[k:]).rstrip()))
defined = {n for n, _, _ in fns}
data = set()
# Small-data scalars (m2c declares them `extern s16 lbl_804D....;`) keep
# m2c's type: they're assigned and compared as scalars (batch 9, ppp).
SCALAR = re.compile(r'^extern ((?:volatile )?(?:s8|u8|s16|u16|s32|u32|f32|f64|[su]8 \*|[su]16 \*|[su]32 \*|void \*)) ?(lbl_804D[0-9A-F]{4});$')
scalars = {}
for n, decls, _ in fns:
    for l in decls:
        l2 = re.sub(r'\s*/\*.*?\*/', '', l).strip()
        ms = SCALAR.match(l2)
        if ms and ms.group(2) not in hdr_names:
            t = ms.group(1).replace('void *', 'u8 *')
            scalars.setdefault(ms.group(2), 'extern %s %s;' % (t, ms.group(2)))
            continue
        m = re.match(r'^extern .+?\b(\w+)(\[.*\])?;', l2)
        if m and m.group(1) not in hdr_names:
            data.add(m.group(1))
data -= set(scalars)


def fixt(t):
    t = t.replace('M2C_FIELD(', 'FIELD(').replace('M2C_UNK', 's32')
    t = re.sub(r'\bvoid \*\*', 'u8 **', t)
    t = re.sub(r'\bvoid \*(?=\w|\s)', 'u8 *', t)
    for d in data:
        t = re.sub(r'&%s\b' % d, d, t)
    return t


ext_f, ext_d = {}, {}
for n, decls, _ in fns:
    for l in decls:
        l = re.sub(r'\s*/\*.*?\*/', '', l).strip()
        if not l:
            continue
        m = re.match(r'^extern .+?\b(\w+)(\[.*\])?;$', l)
        if m:
            if m.group(1) in scalars:
                ext_d.setdefault(m.group(1), scalars[m.group(1)])
            elif m.group(1) in data:
                ext_d.setdefault(m.group(1), 'extern u8 %s[];' % m.group(1))
            continue
        m = re.match(r'^(.+?)\b(\w+)\((.*)\);$', l)
        if m:
            nm = m.group(2)
            if nm in defined or nm in hdr_names:
                continue
            ext_f.setdefault(nm, '%s %s();' % (fixt(m.group(1)).strip(), nm))
def ptr_params(head):
    # m2c's pointer parameter types are guesses; fields go through FIELD()
    # with an explicit type, so make them byte pointers
    m = re.match(r'^(.*?\b\w+)\((.*)\)$', head)
    if not m:
        return head
    return m.group(1) + '(' + re.sub(r'\b(s32|u32|s16|u16|s8|u8) \*(?!\*)', 'u8 *', m.group(2)) + ')'


fns = [(n, d, ptr_params(fixt(b.split('\n')[0].rstrip(' {'))) + ' {\n' + '\n'.join(b.split('\n')[1:])) for n, d, b in fns]
sigs = [body.split('\n')[0].rstrip(' {') + ';' for n, _, body in fns]
o = ['/* AVE-TCP: %s (m2c draft; see docs/libraries/avetcp.md). Names are placeholders.' % unit,
     ' * NONMATCHING: m2c draft. */',
     '#include "avetcp/avetcp.h"', '',
     '/* still largely m2c output: fields are reached by offset */',
     '#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))', '']
o += sorted(ext_d.values()) + [''] + [ext_f[k] for k in sorted(ext_f)] + [''] + sigs + ['']
for n, _, body in fns:
    o += [fixt(body), '']
o = [re.sub(r'\bsaved_reg_(r\d+)\b', r'0 /* saved_reg_\1 */', x) for x in o]
for n in failed:
    o += ['/* %s: m2c failed; see the asm */' % n, '']
out.write_text('\n'.join(o))
print('%s: %d functions, %d extern functions, %d extern data, %d failed %s'
      % (out.relative_to(ROOT), len(fns), len(ext_f), len(ext_d), len(failed), failed))
