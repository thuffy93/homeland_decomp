#!/usr/bin/env python3
"""rename_fn.py [--block-file LIST] [--dry-run] OLD=NEW ... | @PAIRS_FILE

Renames C-linkage placeholder functions (fn_...) everywhere at once:
- every whole-word use in src/ and include/ (CRLF kept);
- the alias lines `#define OLD fn_2_...` in include/<module>/*.h are dropped,
  and the alias targets are renamed too;
- the old name and its alias targets in config/GHEE91/*/symbols.txt, and in
  config/**/*.yml (force_active lists).

It refuses NEW names already used in any symbols.txt or source, and refuses
to edit any file listed (whitespace-separated) in --block-file (files another
session is working in). Pairs can also be read from a file (@file).
A function whose alias already names it in another module can take that
name (OLD=<that name>): the alias lines go and the name is used throughout.
--reuse-from MODULE lets a function take the name its twin already has in
another module (only that module's symbols.txt may have it; sources are left
to the build and gate).
Function scores are keyed by address, so the gate is unaffected by renames;
run it anyway (it rebuilds and checks the five SHA-1s).
"""
import argparse, collections, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORD = re.compile(rb'\b[A-Za-z_]\w*\b')
DEFINE = re.compile(rb'^#define (fn_\w+) (\w+)[ \t]*\r?\n', re.M)
SYMBOL = re.compile(rb'^(\w+)( = )', re.M)


def files():
    for d in ('src', 'include'):
        for p in (ROOT / d).rglob('*'):
            if p.is_file() and p.suffix in ('.c', '.cpp', '.h', '.inc', '.hpp'):
                yield p


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('pairs', nargs='+')
    ap.add_argument('--block-file')
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--allow', default='', metavar='NAMES',
                    help='comma-separated NEW names to accept although already used (checked by hand, e.g. only in comments about this function)')
    ap.add_argument('--reuse-from', metavar='MODULE',
                    help='allow NEW names that only this other module\'s symbols.txt has: twins named alike')
    a = ap.parse_args()
    args = []
    for x in a.pairs:
        args += open(x[1:]).read().split() if x.startswith('@') else [x]
    pairs = [p.split('=') for p in args]
    block = {(ROOT / b).resolve() for b in (open(a.block_file).read().split() if a.block_file else [])}
    srcs = {p: p.read_bytes() for p in files()}
    # config.yml's force_active list names functions the linker must keep
    srcs.update({p: p.read_bytes() for p in (ROOT / 'config').rglob('*.yml')})
    syms = {p: p.read_bytes() for p in [ROOT / 'config/GHEE91/symbols.txt', *(ROOT / 'config/GHEE91').glob('*/symbols.txt')]}

    twice = [n for n, k in collections.Counter(n for _, n in pairs).items() if k > 1]
    if twice:
        sys.exit('NEW names given twice: ' + ', '.join(twice))
    names = {}  # every old name (client name and alias targets) -> new, as bytes
    for old, new in pairs:
        assert re.fullmatch(r'fn_\w+', old), old
        assert re.fullmatch(r'[A-Za-z_]\w*', new), new
        names[old.encode()] = new.encode()
    # Follow alias chains to a fixed point: a dropped `#define A B` line must
    # take B (another module's name for the same function) along with A.
    defines = [(m.group(1), m.group(2)) for t in srcs.values() for m in DEFINE.finditer(t)]
    grew = True
    real = []
    adopted = set()
    while grew:
        grew = False
        for lhs, rhs in defines:
            if lhs in names and rhs not in names:
                if not rhs.startswith(b'fn_'):
                    if rhs == names[lhs]:  # taking the twin's existing name
                        adopted.add(rhs)
                        continue
                    real.append(f'{lhs.decode()} is {rhs.decode()} in another module')
                    continue
                names[rhs] = names[lhs]
                grew = True
    if real:
        sys.exit('already named elsewhere (use that name instead):\n' + '\n'.join(sorted(set(real))))
    news = set(names.values())
    used = {}
    # With --reuse-from, sources aren't checked (they hold the twin's alias
    # lines, which this rename drops); the build and gate catch real clashes.
    other = lambda p: a.reuse_from and (p == ROOT / f'config/GHEE91/{a.reuse_from}/symbols.txt'
                                         or p.suffix != '.txt')
    allowed = {n.encode() for n in a.allow.split(',') if n} | adopted
    for p, t in list(srcs.items()) + list(syms.items()):
        if other(p):
            continue
        for w in (set(WORD.findall(t)) & news) - allowed:
            used.setdefault(w, p)
    if used:
        sys.exit('\n'.join(f'{w.decode()} already used in {p.relative_to(ROOT)}' for w, p in sorted(used.items())))

    changed = {}
    for p, t in srcs.items():
        u = DEFINE.sub(lambda m: b'' if m.group(1) in names else m.group(0), t)
        u = WORD.sub(lambda m: names.get(m.group(0), m.group(0)), u)
        if u != t:
            changed[p] = u
    count = collections.Counter()
    for p, t in syms.items():
        def s(m):
            if m.group(1) in names:
                count[m.group(1)] += 1
                return names[m.group(1)] + m.group(2)
            return m.group(0)
        u = SYMBOL.sub(s, t)
        if u != t:
            changed[p] = u
    bad = [str(p.relative_to(ROOT)) for p in changed if p.resolve() in block]
    if bad:
        sys.exit('blocked files would change: ' + ', '.join(bad))
    for old, new in names.items():
        print(f'{old.decode()} -> {new.decode()}: {count[old]} symbols.txt entries')
    missing = [o.decode() for o in names if not count[o]]
    if missing:
        print('WARNING: not in any symbols.txt:', ', '.join(missing))
    for p in sorted(changed):
        print('  ', p.relative_to(ROOT))
        if not a.dry_run:
            p.write_bytes(changed[p])


if __name__ == '__main__':
    main()
