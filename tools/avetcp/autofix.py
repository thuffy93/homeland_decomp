#!/usr/bin/env python3
# autofix.py <unit>: one round of mechanical fixes to src/avetcp/<unit>.c
# from the compiler's errors (tools/avetcp/cc.sh): retypes m2c temporaries
# that are used as pointers or integers, and casts integer-to-pointer
# assignments. Run it until it fixes nothing, then fix the rest by hand.
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
unit = sys.argv[1]
p = ROOT / ('src/avetcp/%s.c' % unit)
L = p.read_text().split('\n')
err = subprocess.run([str(ROOT / 'tools/avetcp/cc.sh'), unit], capture_output=True, text=True).stdout
items = re.findall(r'#\s+(\d+): .*?\n#\s+Error:.*?\n#\s+(.*?)\n(?:#\s+(.*?)\n)?(?:#\s+(.*?)\n)?', err)
n = 0


def decl_fix(lineno, var, newtype):
    for k in range(lineno - 1, max(0, lineno - 400), -1):
        m = re.match(r'^(\s+)(s32|u32|s16|u16|s8|u8|f32|f64) ?(\**) ?%s;$' % re.escape(var), L[k])
        if m:
            L[k] = '%s%s %s;' % (m.group(1), newtype, var)
            return True
        if re.match(r'^\S.*\{$', L[k]):
            return False
    return False


for ln, msg, a, b in items:
    ln = int(ln)
    line = L[ln - 1]
    m = re.match(r'^\s+(\w+) = (.*);$', line)
    if 'cannot convert' in msg and "'unsigned char *' to" in a and ("'long'" in b or "'unsigned long'" in b or "'short'" in b) and m:
        n += decl_fix(ln, m.group(1), 'u8 *')
    elif 'cannot convert' in msg and ("'long' to" in a or "'unsigned long' to" in a or "'int' to" in a) and "'unsigned char *'" in b and m:
        L[ln - 1] = re.sub(r'= (.*);$', lambda mm: '= (u8 *) (%s);' % mm.group(1), line)
        n += 1
    elif 'cannot convert' in msg and "'unsigned char *' to" in a and re.search(r"'\w+( \w+)? \*+'", b) and m:
        n += decl_fix(ln, m.group(1), 'u8 *')
    elif 'illegal operand' in msg:
        mm = re.search(r'\b(var_\w+|temp_\w+)\b', line)
        if mm:
            n += decl_fix(ln, mm.group(1), 'u32')
    elif 'pointer/array required' in msg:
        mm = re.search(r'\*(var_\w+|temp_\w+|arg\d)', line)
        if mm:
            n += decl_fix(ln, mm.group(1), 'u8 *')
# calls on error lines: cast each argument to the callee's parameter type
# (prototypes in this file or in avetcp.h)
protos = {}
for text in ('\n'.join(L), (ROOT / 'include/avetcp/avetcp.h').read_text()):
    for mm in re.finditer(r'^(?:extern )?[A-Za-z_]\w*(?: \w+)*\s*\**\s*\b(\w+)\(([^()]*)\);', text, re.M):
        ps = [x.strip() for x in mm.group(2).split(',')]
        if ps == ['void'] or ps == ['']:
            ps = []
        if mm.group(1).isupper() or any(re.fullmatch(r'\w+', x) for x in ps):
            continue  # a macro, or untyped parameters
        protos[mm.group(1)] = [re.sub(r'\s*\b\w+$', '', x) if re.search(r'\w\s*$', x) and ' ' in x else x for x in ps]


def split_args(a):
    out, depth, cur = [], 0, ''
    for ch in a:
        if ch == ',' and depth == 0:
            out.append(cur); cur = ''
            continue
        depth += ch in '(['
        depth -= ch in ')]'
        cur += ch
    out.append(cur)
    return [x.strip() for x in out]


def cast_calls(line):
    res, i = '', 0
    for mm in re.finditer(r'\b(\w+)\(', line):
        if mm.start() < i:
            continue
        name = mm.group(1)
        if name not in protos or not protos[name]:
            continue
        j, depth = mm.end(), 1
        while j < len(line) and depth:
            depth += line[j] == '('
            depth -= line[j] == ')'
            j += 1
        args = split_args(line[mm.end():j - 1])
        if args == ['']:
            args = []
        if len(args) != len(protos[name]):
            continue
        new = ', '.join(a if a.startswith('(%s)' % t) else '(%s)(%s)' % (t, a) for a, t in zip(args, protos[name]))
        res += line[i:mm.end()] + new + ')'
        i = j
    return res + line[i:]


bad = sorted({int(ln) for ln, msg, a, b in items if 'cannot convert' in msg or 'does not match' in msg})
for ln in bad:
    line = L[ln - 1]
    if re.search(r'&sp[0-9A-F]+\b', line) and '(u8*)&sp' not in line:
        L[ln - 1] = line = re.sub(r'(?<!\(u8\*\))&(sp[0-9A-F]+)\b', r'(u8*)&\1', line)
        n += 1
    new = cast_calls(line)
    if new != line:
        L[ln - 1] = new
        n += 1

# "pointer/array required" on *(BASE + idx) where m2c typed a pointer field
# as s32 (FIELD(x, s32 *, o) or *FIELD(x, s32 **, o)): byte arithmetic on the
# base, then a byte read when the result is cast to (u8), else an s32 read.
BASE = r'(\*?FIELD\((?:[^()]|\([^()]*\)|\((?:[^()]|\([^()]*\))*\))*?, s32 \*{1,2}, [0-9A-Fa-fx]+\))'
for ln in sorted({int(ln) for ln, msg, a, b in items if 'pointer/array required' in msg}):
    line = L[ln - 1]
    new = re.sub(r'\(u8\) \*\(' + BASE + r' \+ ', r'(u8) *(u8 *)((u8 *)\1 + ', line)
    new = re.sub(r'(?<![\w)])\*\(' + BASE + r' \+ ', r'*(s32 *)((u8 *)\1 + ', new)
    if new != line:
        L[ln - 1] = new
        n += 1

p.write_text('\n'.join(L))
left = len(re.findall(r'Error:', err))
print('%d fixed; %d errors before this round' % (n, left))
