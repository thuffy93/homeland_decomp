#!/usr/bin/env python3
# unusedlocals.py <unit> [--fix]: list (or remove) local variables declared
# but never used in their function. GC/1.2.5 gives every named local a
# stack slot even when unused, so m2c leftovers inflate the frame.
import re, sys
unit = sys.argv[1]; fix = '--fix' in sys.argv
p = 'src/avetcp/%s.c' % unit
s = open(p).read()
out = []; pos = 0; total = 0
for m in re.finditer(r'^[A-Za-z_][^\n;=(]*\b(\w+)\([^;{]*\)\s*\{', s, re.M):
    if m.start() < pos:
        continue
    i = m.end(); d = 1
    while d:
        d += {'{': 1, '}': -1}.get(s[i], 0); i += 1
    body = s[m.end():i]
    lines = body.split('\n'); keep = []
    for ln in lines:
        dm = re.match(r'^\s+(?:(?:u8|s8|u16|s16|u32|s32|f32|f64|void|char|int)\b[\s*]*|[A-Z]\w*\s*\*+\s*)(\w+);\s*$', ln)
        if dm:
            v = dm.group(1)
            if len(re.findall(r'\b%s\b' % re.escape(v), body)) == 1:
                total += 1
                print('%s: %s' % (m.group(1), v))
                if fix:
                    continue
        keep.append(ln)
    out.append(s[pos:m.end()] + '\n'.join(keep))
    pos = i
out.append(s[pos:])
if fix:
    open(p, 'w').write(''.join(out))
print('#', total, 'unused')
