#!/usr/bin/env python3
"""odiff.py <mod>/<mod>/<unit> <our symbol> [--all]: one function's diff.

Prints target | ours per instruction, '!' where they differ (objdiff-cli).
"""
import json, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
unit, sym = sys.argv[1], sys.argv[2]
show_all = '--all' in sys.argv
out = ROOT / 'build' / 'codegen' / 'odiff.json'
out.parent.mkdir(parents=True, exist_ok=True)
subprocess.run([str(ROOT / 'build/tools/objdiff-cli'), 'diff', '-p', str(ROOT), '-u', unit, '-o', str(out), sym],
               cwd=ROOT, capture_output=True, check=True)
d = json.load(open(out))
ours = next(s for s in d['right']['symbols'] if s['name'] == sym)
tgt = d['left']['symbols'][ours['target_symbol']] if 'target_symbol' in ours else None
print(f"match {ours.get('match_percent', 0)}%  size target={tgt and tgt['size']} ours={ours['size']}")


def rows(s):
    r = []
    for i in s.get('instructions', []):
        ins = i.get('instruction')
        r.append((ins['formatted'] if ins else '', i.get('diff_kind'), int(ins.get('address', 0)) if ins else None))
    return r


a = rows(tgt) if tgt else []
b = rows(ours)
for k in range(max(len(a), len(b))):
    ta, ka, ad = a[k] if k < len(a) else ('', None, None)
    tb, kb, _ = b[k] if k < len(b) else ('', None, None)
    bad = bool(ka or kb)
    if bad or show_all:
        print(f"{'!' if bad else ' '} {format(ad, 'x') if ad is not None else '':>5}  {ta:<40} | {tb}")
