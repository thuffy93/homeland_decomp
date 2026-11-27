#!/usr/bin/env python3
# framefit.py <unit> <fn> [<fn> ...]: for each function, try adding one or
# two `s32 unusedN;` frame fillers at the top or the bottom of its local
# declarations, or dropping a local that is declared but never used; keep
# the variant with the best objdiff score (only if strictly better).
# GC/1.2.5 gives named locals their own stack slots, so these move a frame
# by 8 and shift the address-taken slots by 4.
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
unit = sys.argv[1]
src = ROOT / 'src/avetcp' / (unit + '.c')
obj = 'build/GHEE91/src/avetcp/%s.o' % unit

def score(fn):
    r = subprocess.run(['ninja', obj], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        return -1.0
    out = subprocess.run(['python3', 'tools/codegen/odiff.py', 'main/avetcp/' + unit, fn],
                         cwd=ROOT, capture_output=True, text=True).stdout
    m = re.search(r'match ([0-9.]+)%', out)
    return float(m.group(1)) if m else -1.0

def body_span(text, fn):
    m = re.search(r'^[A-Za-z_][^\n;]*\b%s\([^;{]*\)\s*\{\n' % re.escape(fn), text, re.M)
    if not m:
        return None
    i = m.end(); depth = 1; j = i
    while depth:
        c = text[j]
        depth += c == '{'
        depth -= c == '}'
        j += 1
    return m.end(), j

DECL = re.compile(r'^    (?:const |volatile |register |static )*[A-Za-z_][\w ]*?[\s*]+\w+(?:\[[^\]]*\])?;[^\n]*$')

def variants(text, fn):
    a, b = body_span(text, fn)
    body = text[a:b]
    lines = body.split('\n')
    k = 0
    while k < len(lines) and DECL.match(lines[k]):
        k += 1
    out = []
    for n in (1, 2):
        fill = ['    s32 unused%d; /* frame filler */' % i for i in range(n)]
        out.append(('top+%d' % n, '\n'.join(fill + lines)))
        out.append(('bottom+%d' % n, '\n'.join(lines[:k] + fill + lines[k:])))
    for d in range(k):
        name = re.search(r'(\w+)(?:\[[^\]]*\])?;', lines[d]).group(1)
        rest = '\n'.join(lines[k:])
        if not re.search(r'\b%s\b' % re.escape(name), rest):
            out.append(('drop ' + name, '\n'.join(lines[:d] + lines[d + 1:])))
    return [(tag, text[:a] + v + text[b:]) for tag, v in out]

for fn in sys.argv[2:]:
    orig = src.read_text()
    if body_span(orig, fn) is None:
        print(fn, 'not found'); continue
    base = score(fn)
    best = (base, None, orig)
    for tag, t in variants(orig, fn):
        src.write_text(t)
        s = score(fn)
        if s > best[0]:
            best = (s, tag, t)
    src.write_text(best[2])
    score(fn)
    print('%s %.3f -> %.3f %s' % (fn, base, best[0], best[1] or '(unchanged)'))
