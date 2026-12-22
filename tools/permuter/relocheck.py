#!/usr/bin/env python3
"""Relocation targets of functions objdiff scores 100%: does ours point where the original does?

objdiff's fuzzy score (report.json) compares instructions and relocation kinds, not which
symbol each relocation points at. A function that loads the wrong string, the wrong global
or calls the wrong function of the same shape can therefore show 100%. In Matching units
the SHA-1 check catches that; in NonMatching units nothing does. This walks every function
scored 100% in report.json and compares, instruction by instruction, the target of each
relocation in the original and in our object.

Two targets count as the same when:
  - the symbol names match, or
  - both point into the unit's own data (a defined symbol or a section) at the same
    section and offset, or at the same bytes (a string or constant laid out under
    another name).
  - both names have the same address in symbols.txt (the module's or main's; a placeholder
    fn_N_ADDR/lbl_N_SEC_ADDR name gives its own address), or
  - the load reads the same constant, or the same string, on both sides.
What is left is printed in two groups:
  WRONG  both names have an address and the addresses differ: ours points somewhere else
  ?      one side has no known address (usually our own name for the same function, which
         only the --link-all alias files know): check by hand

Usage: relocheck.py [--mod alone] [--src REGEX] [--all] [--wrong]
  --wrong print only the WRONG group
  --all   also check functions under 100% that have the same instruction count
          (positions line up only if the code does, so expect noise)
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from semdiff import ROOT, Obj  # noqa: E402


MODS = {1: 'start', 2: 'alone', 3: 'client', 4: 'server'}


def load_symbols(mod):
    """name -> set of (module, section, address) from one symbols.txt."""
    path = os.path.join(ROOT, 'config/GHEE91', '' if mod == 'main' else mod, 'symbols.txt')
    out = {}
    for l in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'^(\S+) = (\S+):0x([0-9A-Fa-f]+);', l)
        if m:
            out.setdefault(m.group(1), set()).add((mod, m.group(2), int(m.group(3), 16)))
    return out


def addresses(name, mod, tables):
    if name.startswith('@') or name.startswith('...'):
        return set()  # compiler-numbered: the same number means something else in another unit
    known = tables[mod].get(name) or tables['main'].get(name)
    if known:
        return known
    m = re.match(r'^fn_([1-4])_([0-9A-F]+)$', name)  # an old placeholder, since renamed
    if m and MODS[int(m.group(1))] == mod:
        return {(mod, '.text', int(m.group(2), 16))}
    m = re.match(r'^fn_(8[0-9A-F]{7})$', name)
    if m:
        return {('main', '.text', int(m.group(1), 16))}
    return set()


def constant(obj, op, rel):
    """What the instruction reads or points at, if it is a constant or string we hold."""
    loc = obj.where(rel)
    if loc is None:
        return None
    v = obj.value(op, loc)
    if v is not None:
        return (op, v)
    if op in ('addi', 'lis'):
        buf = obj.data.get(loc[0])
        if buf is not None and 0 <= loc[1] < len(buf):
            end = buf.find(b'\0', loc[1])
            if end > loc[1]:
                return ('str', bytes(buf[loc[1]:end]))
    return None


def local_bytes(obj, loc, n=24):
    sec, off = loc
    buf = obj.data.get(sec)
    if buf is None or off < 0 or off >= len(buf):
        return None
    return bytes(buf[off:off + n])


def same(TO, OO, rt, ro):
    if rt[1] == ro[1] and rt[2] == ro[2]:
        return True
    lt, lo = TO.where(rt), OO.where(ro)
    defined = lambda o, l: l is not None and l[0] not in ('*UND*', '*ABS*', '*COM*')
    if defined(TO, lt) and defined(OO, lo):
        if lt == lo:
            return True
        bt, bo = local_bytes(TO, lt), local_bytes(OO, lo)
        if bt is not None and bt == bo:
            return True
    return False


def main():
    argv = sys.argv[1:]

    def opt(name, default=None):
        return argv[argv.index(name) + 1] if name in argv else default

    mods = opt('--mod')
    mods = set(mods.split(',')) if mods else None
    srcre = re.compile(opt('--src', '.'))
    allfns = '--all' in argv
    rep = json.load(open(os.path.join(ROOT, 'build/GHEE91/report.json')))
    units = {u['name']: u for u in json.load(open(os.path.join(ROOT, 'objdiff.json')))['units']}
    only_wrong = '--wrong' in argv
    tables = {}
    checked = flagged = wrong = 0
    for u in rep['units']:
        name = u['name']
        if (mods and name.split('/')[0] not in mods) or not srcre.search(name):
            continue
        meta = units.get(name)
        if not meta or not meta.get('base_path') or not meta.get('target_path'):
            continue
        fns = [f for f in u.get('functions', [])
               if allfns or (f.get('fuzzy_match_percent') or 0) >= 100]
        if not fns:
            continue
        tobj, oobj = os.path.join(ROOT, meta['target_path']), os.path.join(ROOT, meta['base_path'])
        if not (os.path.exists(tobj) and os.path.exists(oobj)):
            continue
        TO, OO = Obj(tobj), Obj(oobj)
        mod = name.split('/')[0]
        for m in ('main', mod):
            if m not in tables:
                tables[m] = load_symbols(m)
        for f in fns:
            fn = f['name']
            T, O = TO.funcs.get(fn), OO.funcs.get(fn)
            if not T or not O or len(T) != len(O):
                continue
            checked += 1
            bad = []
            for i, (t, o) in enumerate(zip(T, O)):
                rt, ro = t[2], o[2]
                if rt is None or ro is None:
                    continue
                if rt[0] == ro[0] == 'R_PPC_ADDR16_HA':
                    continue  # the matching low half is checked, with the load that uses it
                if same(TO, OO, rt, ro):
                    continue
                c = constant(TO, t[0], rt)
                if c is not None and c == constant(OO, o[0], ro):
                    continue
                at, ao = addresses(rt[1], mod, tables), addresses(ro[1], mod, tables)
                at = {(m, s, a + rt[2]) for m, s, a in at}
                ao = {(m, s, a + ro[2]) for m, s, a in ao}
                if at & ao:
                    continue
                kind = 'WRONG' if at and ao else '?'
                if kind == '?' and only_wrong:
                    continue
                bad.append((i, kind + ' ' + t[0], rt, ro))
            if bad:
                flagged += 1
                wrong += any(b[1].startswith('WRONG') for b in bad)
                pct = f.get('fuzzy_match_percent') or 0
                print('%s %s (%.2f%%)' % (name, fn, pct))
                for i, op, rt, ro in bad[:8]:
                    fmt = lambda r: r[1] + ('+0x%x' % r[2] if r[2] else '')
                    print('   %4d %-11s original %-40s ours %s' % (i, op, fmt(rt), fmt(ro)))
                if len(bad) > 8:
                    print('   ... %d more' % (len(bad) - 8))
    print('checked %d functions, %d with a differing relocation target, %d WRONG' % (checked, flagged, wrong))


if __name__ == '__main__':
    main()
