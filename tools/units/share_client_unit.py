#!/usr/bin/env python3
# Point a unit already moved to src/shared/<folder>/<Unit>.cpp at both modules.
#
# Adds `#include "alone/<Unit>.h"` under MODULE_ALONE before the source's
# first #include (the alias header from tools/units/alone_aliases.py), and sets
# source="shared/<folder>/<Unit>.cpp" on the alone and client Object() lines of
# configure.py.
#
# usage: tools/units/share_client_unit.py CMyPlayer
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
unit = sys.argv[1]
src = next((ROOT / 'src/shared').rglob(f'{unit}.cpp'), None)
if src is None:
    sys.exit(f'no {unit}.cpp under src/shared')
shared = src.relative_to(ROOT / 'src').as_posix()
s = src.read_text().replace('\r\n', '\n')
guard = f'#ifdef MODULE_ALONE\n#include "alone/{unit}.h"\n#endif\n'
if guard not in s:
    i = s.index('#include')
    s = s[:i] + guard + s[i:]
    src.write_text(s)
cfg = ROOT / 'configure.py'
c = cfg.read_text().replace('\r\n', '\n')
for mod in ('alone', 'client'):
    for status in ('NonMatching', 'Matching'):
        old = f'Object({status}, "{mod}/{unit}.cpp"),'
        if old in c:
            c = c.replace(old, f'Object({status}, "{mod}/{unit}.cpp", source="{shared}"),', 1)
cfg.write_text(c)
print(f'{unit}: shared')
