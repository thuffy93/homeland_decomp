#!/usr/bin/env python3
"""Count a function's register parameters from its assembly.

A parameter register (r3-r10, f1-f8) counts if the function reads it before
writing it, scanning straight through until the first call. The count is the
highest such register (arguments are assigned in order). Approximate: good for
checking a prototype's argument count, not its types.

usage: argcount.py [--check]  (with --check: compare callee table rows)
"""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ASMDIRS = {'alone': ROOT / 'build/GHEE91/alone/asm', 'main': ROOT / 'build/GHEE91/asm'}

_index = {}


def index(mod):
    if mod in _index:
        return _index[mod]
    idx = {}
    for p in ASMDIRS[mod].rglob('*.s'):
        cur = None
        for l in open(p, errors='replace'):
            m = re.match(r'\.fn (\S+), ', l)
            if m:
                cur = []
                idx[m.group(1)] = cur
                continue
            if l.startswith('.endfn'):
                cur = None
                continue
            if cur is not None:
                m = re.match(r'/\* [0-9A-F]+ [0-9A-F]+  [0-9A-F ]+\*/\t(.*)$', l.rstrip('\n'))
                if m:
                    cur.append(m.group(1))
    _index[mod] = idx
    return idx


def regs(s):
    return re.findall(r'\b([rf]\d+)\b', s)


def params(lines):
    written = set()
    read = set()
    for ins in lines:
        parts = ins.split(None, 1)
        op = parts[0]
        ops = parts[1] if len(parts) > 1 else ''
        if op == 'bl' and ops.startswith(('_savegpr', '_restgpr', '_savefpr', '_restfpr')):
            continue
        if op == 'bl' or op == 'blr' or op == 'bctrl':
            break
        if op == 'addi' and ops.startswith('r11, r1'):
            written.add('r11')
            continue
        rs = regs(ops)
        if not rs:
            continue
        if op.startswith(('st', 'cmp', 'mt', 'fcmp', 'psq_st', 'dcb', 'icb', 'tw')):
            srcs, dst = rs, []
        else:
            srcs, dst = rs[1:], rs[:1]
        for r in srcs:
            if r not in written:
                read.add(r)
        for r in dst:
            written.add(r)
        if op.startswith(('b',)) and op not in ('bl',):
            # conditional branches: keep scanning the fall-through path
            pass
    ni = max([int(r[1:]) - 2 for r in read if r[0] == 'r' and 3 <= int(r[1:]) <= 10] or [0])
    nf = max([int(r[1:]) for r in read if r[0] == 'f' and 1 <= int(r[1:]) <= 8] or [0])
    return ni, nf


def count(name, mod='alone'):
    lines = index(mod).get(name)
    if lines is None and mod == 'alone':
        lines = index('main').get(name)
    return None if lines is None else params(lines)


if __name__ == '__main__' and '--check' in sys.argv:
    names = {}
    for l in open(ROOT / 'config/GHEE91/alone/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
        if m:
            names[int(m.group(2), 16)] = m.group(1)
    for l in open(ROOT / 'config/GHEE91/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', l)
        if m:
            names.setdefault(int(m.group(2), 16), m.group(1))
    bad = 0
    for l in open(ROOT / 'config/GHEE91/script_callees.tsv'):
        if l.startswith('#') or not l.strip():
            continue
        c = l.rstrip('\n').split('\t')
        if c[2] == 'DATA':
            continue
        ps = [] if c[3] == 'void' else c[3].split(',')
        ni = sum(1 for t in ps if t not in ('f32', 'f64'))
        nf = len(ps) - ni
        name = names.get(int(c[0], 16))
        got = count(name) if name else None
        if got is None:
            continue
        if got[0] > ni or got[1] > nf:
            bad += 1
            print(f'{c[0]} {name}: table {ni}i{nf}f, asm reads {got[0]}i{got[1]}f')
    print('rows with too few params:', bad)
