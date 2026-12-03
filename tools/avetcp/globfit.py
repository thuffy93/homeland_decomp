#!/usr/bin/env python3
# globfit.py <unit> <fn> [<fn> ...]: the local-base copy fix (polish pass 22).
# When a local takes a global's address (`x = lbl_...;`) and an early return
# follows, the original computes the address straight into the saved
# register only if the first use after the return names the global itself.
# For each such local, try replacing its first use after the first `return`
# (and, as a second variant, every use up to the next statement boundary)
# with the global expression; keep the variant with the best odiff score
# (only if strictly better).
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

ASSIGN = re.compile(r'^\s+(\w+) = ((?:\([^()]*\)\s*)?&?lbl_\w+(?:\[[^\]]*\])?);', re.M)

def variants(body):
    out = []
    for m in ASSIGN.finditer(body):
        var, rhs = m.group(1), m.group(2)
        ret = body.find('return', m.end())
        if ret < 0:
            continue
        semi = body.find(';', ret)
        uses = [u for u in re.finditer(r'\b%s\b' % re.escape(var), body) if u.start() > semi]
        if not uses:
            continue
        u = uses[0]
        out.append(body[:u.start()] + '(' + rhs + ')' + body[u.end():])
        # also try dropping the cast wrapper: plain global name
        bare = re.sub(r'^\([^()]*\)\s*', '', rhs)
        if bare != rhs:
            out.append(body[:u.start()] + bare + body[u.end():])
    return out

for fn in sys.argv[2:]:
    text = src.read_text()
    span = body_span(text, fn)
    if not span:
        print(fn, 'not found'); continue
    a, b = span
    best = score(fn); base = best; keep = None
    for v in variants(text[a:b]):
        src.write_text(text[:a] + v + text[b:])
        s = score(fn)
        if s > best:
            best, keep = s, v
    src.write_text(text[:a] + keep + text[b:] if keep else text)
    score(fn)
    print(fn, base, '->', best, '(kept)' if keep else '')
