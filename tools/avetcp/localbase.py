#!/usr/bin/env python3
# localbase.py <unit> <fn> [...]: for each function, try reading one global
# table it uses at least twice (FIELD(lbl_X, ...) or a bare lbl_X argument)
# through a local `u8 *gb = lbl_X;` declared first, keeping the original's
# saved-register base. Keeps the best variant only if the score rises.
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

for fn in sys.argv[2:]:
    orig = src.read_text()
    sp = span(orig, fn)
    if not sp:
        print(fn, 'not found'); continue
    a, b = sp
    body = orig[a:b]
    base = score(fn)
    best = (base, None, orig)
    for g in sorted(set(re.findall(r'\b(lbl_[0-9A-F]{8})\b', body))):
        uses = len(re.findall(r'\b%s\b' % g, body))
        if uses < 2:
            continue
        nb = re.sub(r'\b%s\b' % g, 'gb', body)
        nb = '    u8 *gb = (u8 *)%s;\n' % g + nb
        t = orig[:a] + nb + orig[b:]
        src.write_text(t)
        s = score(fn)
        if s > best[0]:
            best = (s, g, t)
    src.write_text(best[2]); score(fn)
    print('%s %.3f -> %.3f %s' % (fn, base, best[0], best[1] or '(unchanged)'))
