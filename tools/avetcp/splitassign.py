#!/usr/bin/env python3
# splitassign.py <unit> <fn> [...]: for each function, try splitting one
# assignment at a time into two statements, the forms GC/1.2.5 compiles into
# the original's register use:
#   V = &A[i];          ->  V = A;  V += i;
#   V = (T) (X + (E));  ->  V = (T) X;  V += E;
#   V = A + B + C;      ->  V = A + B;  V += C;
#   V = A + B;          ->  V = A;  V += B;
# keeping each split only if the function's score rises (greedy).
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
unit = sys.argv[1]
src = ROOT / 'src/avetcp' / (unit + '.c')
obj = 'build/GHEE91/src/avetcp/%s.o' % unit

def score(fn):
    if subprocess.run(['ninja', obj], cwd=ROOT, capture_output=True).returncode:
        return -1.0
    out = subprocess.run(['python3', 'tools/codegen/odiff.py', 'main/avetcp/' + unit, fn],
                         cwd=ROOT, capture_output=True, text=True).stdout
    m = re.search(r'match ([0-9.]+)%', out)
    return float(m.group(1)) if m else -1.0

def span(text, fn):
    m = re.search(r'^[A-Za-z_][^\n;]*\b%s\([^;{]*\)\s*\{\n' % re.escape(fn), text, re.M)
    if not m:
        return None
    i = m.end(); d = 1; j = i
    while d:
        d += text[j] == '{'; d -= text[j] == '}'; j += 1
    return i, j

def top_split(expr):
    """Split expr at its last top-level '+' -> (left, right) or None."""
    depth = 0; last = None
    for k, c in enumerate(expr):
        if c in '([': depth += 1
        elif c in ')]': depth -= 1
        elif c == '+' and depth == 0 and k > 0 and expr[k-1] == ' ' and k + 1 < len(expr) and expr[k+1] == ' ':
            last = k
    if last is None:
        return None
    return expr[:last].rstrip(), expr[last+1:].strip()

ASSIGN = re.compile(r'^(\s+)(\w+) = (.+);$')

def candidates(line):
    m = ASSIGN.match(line)
    if not m:
        return []
    ind, v, e = m.groups()
    out = []
    a = re.match(r'^&(\w+(?:\.\w+|->\w+)*)\[(.+)\]$', e)
    if a:
        out.append('%s%s = %s;\n%s%s += %s;' % (ind, v, a.group(1), ind, v, a.group(2)))
    c = re.match(r'^(\([^()]*\)) \((.+)\)$', e)
    if c:
        sp = top_split(c.group(2))
        if sp:
            out.append('%s%s = %s %s;\n%s%s += %s;' % (ind, v, c.group(1), sp[0], ind, v, sp[1]))
    sp = top_split(e)
    if sp and not c:
        out.append('%s%s = %s;\n%s%s += %s;' % (ind, v, sp[0], ind, v, sp[1]))
    return out

for fn in sys.argv[2:]:
    text = src.read_text()
    if not span(text, fn):
        print(fn, 'not found'); continue
    base = score(fn); cur = base; tags = []
    k = 0
    while True:
        text = src.read_text()
        a, b = span(text, fn)
        lines = text[a:b].split('\n')
        if k >= len(lines):
            break
        improved = False
        for cand in candidates(lines[k]):
            nl = lines[:k] + [cand] + lines[k+1:]
            t = text[:a] + '\n'.join(nl) + text[b:]
            src.write_text(t)
            s = score(fn)
            if s > cur:
                cur = s; tags.append(lines[k].strip()[:40]); improved = True
                break
            src.write_text(text)
        k += 2 if improved else 1
    score(fn)
    print('%s %.3f -> %.3f %s' % (fn, base, cur, '; '.join(tags) if tags else '(unchanged)'))
