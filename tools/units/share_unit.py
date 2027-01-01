#!/usr/bin/env python3
# Build one source file into several modules and name its symbols.
#
# For units that are the same code in more than one REL (most state classes
# are in both alone and client), the source lives once in src/shared/<folder>/<unit>.cpp
# and each module's Object() points at it with source=. This script:
#   1. sets source="shared/<folder>/<unit>.cpp" on the unit's Object() in configure.py
#      for each module (and Matching/NonMatching with --status);
#   2. builds the unit's objects;
#   3. renames the original symbols in config/GHEE91/<module>/symbols.txt by
#      pairing the original asm's functions with the compiled object's, in
#      order (skipping compiled functions with no counterpart, e.g. weak
#      copies), plus the static initializer and the vtables (__vt__*), which
#      other units reference;
#   4. prints the per-function result from build/GHEE91/report.json.
# Review the pairing it prints: pairing by order is only right when the
# function counts and order agree.
#
# usage: tools/units/share_unit.py StateCCPEscaped [--modules alone client]
#                            [--status Matching|NonMatching] [--no-rename]
#        tools/units/share_unit.py DropFrames --local [--modules client]
#   (--local: a one-module unit whose source is src/<module>/<unit>.cpp)
import argparse, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / 'build/GHEE91'


def run(cmd):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)


def fns_and_objs(asm):
    fns, objs = [], []
    section = None
    for line in asm.splitlines():
        if line.startswith('.section'):
            section = line.split()[1].rstrip(',')
        m = re.match(r'\.fn (".*?"|\S+), (\w+)', line)
        if m and m.group(2) != 'weak':   # weak copies (inline dtors etc.) are dropped at link
            fns.append(m.group(1).strip('"').rstrip(','))
        m = re.match(r'\.obj (\S+), (\w+)', line)
        if m:
            objs.append((section, m.group(1).rstrip(',')))
    return fns, objs


def vtables(asm):
    """{vtable symbol: [function names in it]}"""
    out = {}
    for m in re.finditer(r'\.obj (\S+), \w+\n(.*?)\.endobj', asm, re.S):
        words = [w.strip('"') for w in re.findall(r'\.4byte (.+)', m.group(2))]
        if len(words) >= 3 and words[1] == '0x00000000':
            w = words[2:]
            while w and w[-1] == '0x00000000':
                w = w[:-1]   # trailing alignment padding
            out[m.group(1).rstrip(',')] = w
    return out


def bodies(asm):
    """{function: [instruction text]} with the address comments stripped."""
    out = {}
    for m in re.finditer(r'\.fn (\S+),.*?\n(.*?)\.endfn', asm, re.S):
        out[m.group(1).rstrip(',')] = [re.sub(r'^/\*.*?\*/\s*', '', l).strip()
                                       for l in m.group(2).splitlines()
                                       if l.strip() and not l.startswith('#')]
    return out


def refs(line):
    """Symbols referenced by one instruction."""
    out = []
    for m in re.finditer(r'"([^"]+)"@|([A-Za-z_$][\w$<>,]*)@(?:ha|l|sda21|h)\b', line):
        out.append(m.group(1) or m.group(2))
    m = re.match(r'b(?:l)? ("?)([^\s"]+)\1$', line)
    if m and not m.group(2).startswith('.L'):
        out.append(m.group(2))
    return out


def extern_renames(orig, new, ren):
    """Pair symbol references instruction by instruction in functions that
    have the same length, and map unnamed original symbols (fn_/lbl_) to the
    names the shared source uses."""
    bo, bn = bodies(orig), bodies(new)
    out = {}
    for a, b in ren.items():
        la, lb = bo.get(a), bn.get(b)
        if not la or not lb or len(la) != len(lb):
            continue
        for x, y in zip(la, lb):
            for ra, rb in zip(refs(x), refs(y)):
                if ra != rb and re.match(r'(fn|lbl)_', ra) and not re.match(r'(fn|lbl)_|@', rb):
                    out[ra] = rb
    return out


def shared_source(unit):
    """src/shared/<folder>/<unit>.cpp as configure.py names it, or None."""
    p = next((ROOT / 'src/shared').rglob(f'{unit}.cpp'), None)
    return p and p.relative_to(ROOT / 'src').as_posix()


def set_config(unit, modules, status, local=False):
    p = ROOT / 'configure.py'
    s = p.read_text()
    for mod in modules:
        pat = re.compile(r'Object\((\w+), "' + re.escape(f'{mod}/{unit}.cpp') + r'"(, source="[^"]*")?\)')
        m = pat.search(s)
        if not m:
            sys.exit(f'{mod}/{unit}.cpp not in configure.py')
        st = status or m.group(1)
        src = '' if local else f', source="{shared_source(unit)}"'
        s = s[:m.start()] + f'Object({st}, "{mod}/{unit}.cpp"{src})' + s[m.end():]
    p.write_text(s)


def rename(mod, unit):
    orig = (B / mod / 'asm' / mod / f'{unit}.s').read_text()
    new_s = B / f'src/{mod}/{unit}.s'
    r = run(['build/tools/dtk', 'elf', 'disasm', str(B / f'src/{mod}/{unit}.o'), str(new_s)])
    if r.returncode:
        sys.exit(r.stderr)
    new = new_s.read_text()
    fo, _ = fns_and_objs(orig)
    fn, _ = fns_and_objs(new)
    sinit = [f for f in fn if f.startswith('__sinit')]
    fn_main = [f for f in fn if not f.startswith('__sinit')]
    fo_main = fo[:len(fo) - len(sinit)] if sinit else fo
    ren = {}
    if len(fo_main) != len(fn_main):
        print(f'  {mod}: {len(fo_main)} original vs {len(fn_main)} compiled functions; '
              'not renaming (an inline or weak function differs); compiled: '
              + ', '.join(fn_main))
        return
    for a, b in zip(fo_main, fn_main):
        ren[a] = b
    for a, b in zip(fo[len(fo_main):], sinit):
        ren[a] = b
    # vtables: pair by their function lists after renaming
    vo, vn = vtables(orig), vtables(new)
    for a, wa in vo.items():
        wa2 = [ren.get(w, w) for w in wa]
        for b, wb in vn.items():
            # inherited entries may still carry their original fn_ names
            same = len(wb) == len(wa2) and all(
                x == y or x.startswith(('fn_', '0x')) for x, y in zip(wa2, wb))
            if b.startswith('__vt__') and same and not a.startswith('__vt__'):
                ren[a] = b
    ext = extern_renames(orig, new, ren)
    # Only the module's own symbols: main.dol's symbols.txt is worked on
    # separately (main.dol game code), so REL code names main functions in
    # its own declarations and leaves that file alone.
    for p in (ROOT / f'config/GHEE91/{mod}/symbols.txt',):
        s = p.read_text()
        for a, b in list(ren.items()) + list(ext.items()):
            if a == b:
                continue
            m = re.search(r'^' + re.escape(a) + r' = (.*)$', s, re.M)
            if not m:
                continue
            if re.search(r'^' + re.escape(b) + r' = ', s, re.M):
                print(f'  {mod}: {b} already named; {a} left alone')
                continue
            rest = m.group(1)
            if b.startswith('__sinit') and 'scope:local' not in rest:
                rest = re.sub(r'(size:0x[0-9A-Fa-f]+)', r'\1 scope:local', rest)
            s = s[:m.start()] + f'{b} = {rest}' + s[m.end():]
            print(f'  {mod}: {a} -> {b}' + ('  (extern)' if a in ext else ''))
        p.write_text(s)


def report(unit, modules):
    d = json.loads((B / 'report.json').read_text())
    ok = True
    for u in d['units']:
        mod = u['name'].split('/')[0]
        if mod in modules and u['name'].endswith('/' + unit):
            fs = u.get('functions', [])
            bad = [(f['name'], round(f.get('fuzzy_match_percent', 0), 1)) for f in fs
                   if f.get('fuzzy_match_percent', 0) < 100]
            print(f'{u["name"]}: {len(fs) - len(bad)}/{len(fs)} functions match', bad or '')
            ok &= not bad
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('unit')
    ap.add_argument('--modules', nargs='+', default=['alone', 'client'])
    ap.add_argument('--status', choices=['Matching', 'NonMatching'])
    ap.add_argument('--no-rename', action='store_true')
    ap.add_argument('--local', action='store_true',
                    help='one module, source in src/<module>/<unit>.cpp (not shared)')
    a = ap.parse_args()
    if a.local:
        if len(a.modules) != 1:
            a.modules = ['client']
        if not (ROOT / f'src/{a.modules[0]}/{a.unit}.cpp').exists():
            sys.exit(f'write src/{a.modules[0]}/{a.unit}.cpp first')
    elif not shared_source(a.unit):
        sys.exit(f'write src/shared/<folder>/{a.unit}.cpp first')
    set_config(a.unit, a.modules, a.status, a.local)
    run(['python3', 'configure.py'])
    r = run(['ninja'] + [f'build/GHEE91/src/{m}/{a.unit}.o' for m in a.modules])
    if r.returncode:
        sys.exit(r.stdout[-3000:])
    # regenerate the split asm (symbol names) before pairing; a link failure
    # here (e.g. a vtable not named yet) does not matter
    run(['ninja'])
    if not a.no_rename:
        for m in a.modules:
            rename(m, a.unit)
    run(['ninja', 'build/GHEE91/report.json'])
    run(['ninja'])
    report(a.unit, a.modules)


if __name__ == '__main__':
    main()
