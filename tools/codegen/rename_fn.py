#!/usr/bin/env python3
"""rename_fn.py [--block-file LIST] [--dry-run] OLD=NEW ...

Renames C-linkage placeholder functions (fn_...) everywhere at once:
- every whole-word use in src/ and include/ (CRLF kept);
- the alias lines `#define OLD fn_2_...` in include/<module>/*.h are dropped,
  and the alias targets are renamed too;
- the old name and its alias targets in config/GHEE91/*/symbols.txt.

It refuses NEW names already used in any symbols.txt or source, and refuses
to edit any file listed (whitespace-separated) in --block-file (files another session is working in).
Function scores are keyed by address, so the gate is unaffected by renames;
run it anyway (it rebuilds and checks the five SHA-1s).
"""
import argparse, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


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
    a = ap.parse_args()
    pairs = [p.split('=') for p in a.pairs]
    block = {(ROOT / b).resolve() for b in (open(a.block_file).read().split() if a.block_file else [])}
    srcs = {p: p.read_bytes() for p in files()}
    syms = {p: p.read_bytes() for p in (ROOT / 'config/GHEE91').glob('*/symbols.txt')}

    names = {}  # every old name (client name and alias targets) -> new
    for old, new in pairs:
        assert re.fullmatch(r'fn_\w+', old), old
        assert re.fullmatch(r'[A-Za-z_]\w*', new), new
        names[old] = new
        for p, t in srcs.items():
            for m in re.finditer(rb'^#define %s (\w+)\s*$' % old.encode(), t, re.M):
                names[m.group(1).decode()] = new
    used = []
    for new in sorted(set(names.values())):
        w = re.compile(rb'\b%s\b' % new.encode())
        hit = [str(p.relative_to(ROOT)) for p, t in list(srcs.items()) + list(syms.items()) if w.search(t)]
        if hit:
            used.append(f'{new} already used in {hit[:3]}')
    if used:
        sys.exit('\n'.join(used))

    changed = {}
    for p, t in srcs.items():
        u = t
        for old in names:
            u = re.sub(rb'^#define %s \w+[ \t]*\r?\n' % old.encode(), b'', u, flags=re.M)
        for old, new in names.items():
            u = re.sub(rb'\b%s\b' % old.encode(), new.encode(), u)
        if u != t:
            changed[p] = u
    for p, t in syms.items():
        u = t
        for old, new in names.items():
            u, n = re.subn(rb'^%s = ' % old.encode(), new.encode() + b' = ', u, flags=re.M)
        if u != t:
            changed[p] = u
    bad = [str(p.relative_to(ROOT)) for p in changed if p.resolve() in block]
    if bad:
        sys.exit('blocked files would change: ' + ', '.join(bad))
    for old, new in names.items():
        n = sum(len(re.findall(rb'^%s = ' % new.encode(), changed.get(p, t), re.M)) for p, t in syms.items())
        print(f'{old} -> {new}: {n} symbols.txt entries')
    for p in sorted(changed):
        print('  ', p.relative_to(ROOT))
        if not a.dry_run:
            p.write_bytes(changed[p])


if __name__ == '__main__':
    main()
