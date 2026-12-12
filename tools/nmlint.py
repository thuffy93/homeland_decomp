#!/usr/bin/env python3
# nmlint.py: list stale NONMATCHING comments, i.e. sources whose every configure.py object is
# Object(Matching, ...). Follows source="..." and pure wrapper files (#include "shared/X.cpp").
# Exit status 1 if any are found. Vendored SDK sources are skipped with --game-only.
import os, re, sys, subprocess

ROOT = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip() or '.'
game_only = '--game-only' in sys.argv
cfg = open(os.path.join(ROOT, 'configure.py'), encoding='utf-8').read()
status = {}  # real source path -> set of statuses
for m in re.finditer(r'Object\(\s*(Matching|NonMatching|Equivalent)\s*,\s*"([^"]+)"(?:\s*,\s*source\s*=\s*"([^"]+)")?', cfg):
    st, name, src = m.groups()
    path = 'src/' + (src or name)
    full = os.path.join(ROOT, path)
    if os.path.exists(full):
        lines = [l for l in open(full, encoding='latin-1').read().split('\n')
                 if l.strip() and not l.strip().startswith('//')]
        w = re.match(r'#include "(shared/[^"]+\.c(?:pp)?)"', lines[0].strip()) if len(lines) == 1 else None
        if w:
            status.setdefault(path, set()).add(st)  # the wrapper itself
            path = 'src/' + w.group(1)
    status.setdefault(path, set()).add(st)
stale = []
for path, sts in sorted(status.items()):
    if sts != {'Matching'}:
        continue
    if game_only and not re.match(r'src/(shared|alone|client|server|game|start)/', path):
        continue
    full = os.path.join(ROOT, path)
    if not os.path.exists(full):
        continue
    for i, l in enumerate(open(full, encoding='latin-1').read().split('\n'), 1):
        if 'NONMATCHING' in l:
            stale.append('%s:%d: %s' % (path, i, l.strip()[:110]))
print('\n'.join(stale))
print('%d stale NONMATCHING comments' % len(stale), file=sys.stderr)
sys.exit(1 if stale else 0)
