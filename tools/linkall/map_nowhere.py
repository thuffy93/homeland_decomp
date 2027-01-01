#!/usr/bin/env python3
# map_nowhere.py: for the link-all build's symbols that are defined nowhere
# (placeholder names, a missing extern "C", a client name in a server build),
# find what the original code really references: align each referencing
# function's relocations in our object with the same function's original asm,
# and read off the symbol at the matching position.
#
# Functions get a branch stub in src/linkall/<m>_alias.s (link-all builds
# only). Data can't be aliased across objects, so data placeholders are only
# reported (build/GHEJ91/linkall_<m>_datafix.txt): their sources need the
# real name.
#
# usage: python3 tools/linkall/map_nowhere.py [module ...]
#   Run after gen_missing.py (it reads build/GHEJ91/linkall_<m>_nowhere.txt).
import os, difflib
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / 'build' / os.environ.get('HOMELAND_VERSION', 'GHEJ91')
OBJDUMP = str(ROOT / 'build/binutils/powerpc-eabi-objdump')
NM = str(ROOT / 'build/binutils/powerpc-eabi-nm')
MODS = sys.argv[1:] or ['alone', 'client', 'server']
REF = re.compile(r'([A-Za-z_$][\w$<>,.:]*)@(?:ha|l|h|sda21)\b|\b(?:bl|b)\s+([A-Za-z_$][\w$<>,.:]*)\s*$|\.4byte\s+([A-Za-z_$][\w$<>,.:]*)')


def obj_refs(path):
    """function name -> [reloc target, ...] in order, for one object."""
    out = subprocess.run([OBJDUMP, '-dr', str(path)], capture_output=True, text=True).stdout
    funcs = defaultdict(list)
    cur = None
    for line in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m:
            cur = m.group(1)
            continue
        m = re.search(r'R_PPC_\w+\s+(\S+?)(?:\+0x[0-9a-f]+)?$', line)
        if m and cur:
            funcs[cur].append(m.group(1))
    return funcs


def asm_refs(mod):
    """function name -> [referenced symbol, ...] in order, from the original asm."""
    funcs = {}
    for f in sorted((B / mod / 'asm').rglob('*.s')):
        cur = None
        for line in f.read_text().splitlines():
            s = re.sub(r'^/\*.*?\*/\s*', '', line).strip()
            m = re.match(r'^\.fn ([^,\s]+),', s)
            if m:
                cur = m.group(1)
                funcs.setdefault(cur, [])
                continue
            if s.startswith('.endfn'):
                cur = None
                continue
            if cur:
                for g in REF.findall(s):
                    t = next(x for x in g if x)
                    if not t.startswith('.L'):
                        funcs[cur].append(t)
    return funcs


def defined(path):
    out = subprocess.run([NM, str(path)], capture_output=True, text=True).stdout
    return {l.split()[-1]: l.split()[-2] for l in out.splitlines() if len(l.split()) == 3}


def main():
    main_defs = defined(B / 'main.elf')
    for mod in MODS:
        nowhere = set((B / f'linkall_{mod}_nowhere.txt').read_text().split())
        asm = asm_refs(mod)
        mod_defs = defined(B / mod / f'{mod}.preplf')
        votes = defaultdict(Counter)
        for o in (B / 'src' / mod).rglob('*.o'):
            for fn, refs in obj_refs(o).items():
                if not nowhere & set(refs) or fn not in asm:
                    continue
                a = asm[fn]
                sm = difflib.SequenceMatcher(None, refs, a, autojunk=False)
                for op, i1, i2, j1, j2 in sm.get_opcodes():
                    if op == 'replace' and i2 - i1 == j2 - j1:
                        for k in range(i2 - i1):
                            if refs[i1 + k] in nowhere:
                                votes[refs[i1 + k]][a[j1 + k]] += 1
        stubs, datafix, unmapped = [], [], []
        for s in sorted(nowhere):
            if not votes[s]:
                # a C-linkage name declared as C++ (fn_X__F..., ceil__Fd): strip the mangling
                base = s.split('__F')[0] if '__F' in s else None
                if base and (base in main_defs or base in mod_defs):
                    votes[s][base] += 1
            if not votes[s]:
                # an old address name: whatever this module's symbols.txt now calls that address
                m = re.match(r'^fn_([234])_([0-9A-F]+)$', s)
                mid = {'alone': '2', 'client': '3', 'server': '4'}[mod]
                if m and m.group(1) == mid:
                    want = '= .text:0x%08X;' % int(m.group(2), 16)
                    for line in open(ROOT / f'config/GHEJ91/{mod}/symbols.txt'):
                        if want in line:
                            votes[s][line.split(' = ')[0]] += 1
                            break
            if not votes[s]:
                unmapped.append(s)
                continue
            t, n = votes[s].most_common(1)[0]
            kind = mod_defs.get(t) or main_defs.get(t) or ''
            is_fn = kind in ('T', 't', 'W') or t.startswith('fn_') or '__F' in t or s.startswith('fn_') and '__F' in s
            if is_fn:
                stubs.append((s, t, n))
            else:
                datafix.append((s, t, n))
        out = ROOT / f'src/linkall/{mod}_alias.s'
        old = {}
        if out.exists():
            for m in re.finditer(r'^\.fn (\S+), global\n\tb (\S+)$', out.read_text(), re.M):
                old[m.group(1)] = m.group(2)
        for s, t, n in stubs:
            old[s] = t
        lines = ['.include "macros.inc"', '# Generated by tools/linkall/map_nowhere.py (link-all builds only):',
                 '# branch stubs from names callers use to the functions the original calls.', '.text']
        for s, t in sorted(old.items()):
            lines += ['.balign 4', f'.fn {s}, global', f'\tb {t}', f'.endfn {s}', '']
        out.write_text('\n'.join(lines) + '\n')
        (B / f'linkall_{mod}_datafix.txt').write_text(
            ''.join(f'{s} -> {t} ({n} votes)\n' for s, t, n in datafix) +
            ''.join(f'{s} -> ? (unmapped)\n' for s in unmapped))
        print(f'{mod}: {len(nowhere)} nowhere: {len(stubs)} stubbed, {len(datafix)} data to fix, {len(unmapped)} unmapped')


if __name__ == '__main__':
    main()
