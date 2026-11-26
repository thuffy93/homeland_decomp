#!/usr/bin/env python3
# arity.py <unit>: settle the argument-count mismatches the compiler
# reports in src/avetcp/<unit>.c (m2c misses pass-through arguments and
# invents extra ones). A call with more arguments than the unit's own
# definition gives the definition unused parameters (the argument registers
# are really set); a call with fewer appends the caller's own parameter at
# that position (the register passes through), else 0. Both get a
# /* arity */ comment: check them against the asm.
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
unit = sys.argv[1]
p = ROOT / ('src/avetcp/%s.c' % unit)
L = p.read_text().split('\n')
err = subprocess.run([str(ROOT / 'tools/avetcp/cc.sh'), unit], capture_output=True, text=True).stdout
pat = re.compile(r"#\s+(\d+): .*\n#\s+Error:.*\n#\s+function call '(\w+)\(([^)]*)\)' does not ?\n?(?:#\s+)?match\n#\s+'\w+\(([^)]*)\)'")
n = 0
defs = {}
for i, l in enumerate(L):
    m = re.match(r'^[A-Za-z_][\w ]*\**\s*\b(fn_[0-9A-F]{8})\(([^)]*)\)\s*\{$', l)
    if m:
        defs[m.group(1)] = i
for ln, name, got, want in pat.findall(err):
    ln = int(ln)
    ng = 0 if got.strip() in ('', 'void') else len(got.split(','))
    nw = 0 if want.strip() in ('', 'void') else len(want.split(','))
    if ng > nw and name in defs:
        for idx in (defs[name],):
            head = L[idx]
            ps = re.search(r'\(([^)]*)\)', head).group(1).strip()
            ps = [] if ps in ('', 'void') else [x.strip() for x in ps.split(',')]
            while len(ps) < ng:
                ps.append('s32 unused%d' % len(ps))  # arity: check the asm
            L[idx] = re.sub(r'\(([^)]*)\)', '(' + ', '.join(ps) + ')', head, count=1)
            # the forward declaration too
            for k, l in enumerate(L):
                if k != idx and re.match(r'^[A-Za-z_][\w ]*\**\s*\b%s\(' % name, l) and l.rstrip().endswith(';'):
                    L[k] = re.sub(r'\(([^)]*)\)', '(' + ', '.join(ps) + ')', l, count=1)
            n += 1
    elif ng < nw:
        # the caller: nearest definition above
        caller = max((i for f, i in defs.items() if i < ln - 1), default=None)
        cps = []
        if caller is not None:
            c = re.search(r'\(([^)]*)\)', L[caller]).group(1).strip()
            cps = [] if c in ('', 'void') else [re.findall(r'\w+', x)[-1] for x in c.split(',')]
        line = L[ln - 1]
        m = re.search(r'\b%s\(' % name, line)
        if not m:
            continue
        j, depth = m.end(), 1
        while j < len(line) and depth:
            depth += line[j] == '('
            depth -= line[j] == ')'
            j += 1
        extra = [cps[k] if k < len(cps) else '0' for k in range(ng, nw)]
        inner = line[m.end():j - 1]
        L[ln - 1] = line[:m.end()] + inner + (', ' if inner.strip() else '') + ', '.join(extra) + ' /* arity */' + line[j - 1:]
        n += 1
p.write_text('\n'.join(L))
print(n, 'arity fixes')
