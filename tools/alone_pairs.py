#!/usr/bin/env python3
# Pair a unit's client and alone functions, for alone_aliases.py and
# alone_pair_names.py.
#
# By position (the default), or with align=True by aligning the two lists of
# function sizes (difflib): functions pair inside runs of equal sizes and
# inside replaced runs of the same length; a replaced run of different
# lengths is reported and left unpaired (pair those by hand).
import difflib, re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def functions(mod, unit):
    """[(name, size, [instructions])] from the unit's asm."""
    out, size, cur, name = [], None, None, None
    for line in (ROOT / f'build/GHEE91/{mod}/asm/{mod}/{unit}.s').read_text().splitlines():
        m = re.match(r'# \.text:\S+ \| 0x[0-9A-F]+ \| size: (0x[0-9A-F]+)', line)
        if m:
            size = m.group(1)
        m = re.match(r'\.fn (\S+?),', line)
        if m:
            name, cur = m.group(1), []
            continue
        if line.startswith('.endfn'):
            out.append((name, size, cur))
            cur = None
            continue
        if cur is not None:
            ins = re.sub(r'^/\*.*?\*/\s*', '', line).strip()
            if ins and not ins.startswith('.L_') and not ins.endswith(':'):
                cur.append(ins)
    return out


def pairs(client_unit, alone_unit, align=False, skip_client=0, prefix=False):
    """[(client fn, alone fn)] as (name, size, instructions) tuples."""
    c = functions('client', client_unit)[skip_client:]
    a = functions('alone', alone_unit)
    if prefix:
        n = min(len(c), len(a))
        c, a = c[:n], a[:n]
    if not align:
        if len(c) != len(a):
            raise SystemExit(f'{len(c)} client vs {len(a)} alone functions; use --align or --prefix')
        return list(zip(c, a))
    out = []
    sm = difflib.SequenceMatcher(None, [x[1] for x in c], [x[1] for x in a], autojunk=False)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == 'equal' or (op == 'replace' and i2 - i1 == j2 - j1):
            out += list(zip(c[i1:i2], a[j1:j2]))
        else:
            print(f'unpaired ({op}): client {[x[0] for x in c[i1:i2]]} / alone {[x[0] for x in a[j1:j2]]}')
    return out
