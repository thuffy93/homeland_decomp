#!/usr/bin/env python3
# Small source permuter for register-allocation and scheduling near-misses.
#
# Mutates one function in a source file (swaps adjacent simple statements,
# moves declarations), rebuilds the unit's object with ninja, disassembles it
# with dtk and scores the function against the original split assembly.
# Hill-climbs from the current source; the best variant is written to
# <source>.best and reported. The source file itself is restored afterwards.
#
# usage: python3 tools/permuter/permute.py <module> <unit> <orig_fn> <our_fn> <source>
#            [--iters N] [--seed S]
#   e.g. python3 tools/permuter/permute.py client CNetStartupTask fn_3_74380 NetSetup__Fv \
#            src/client/CNetStartupTask.cpp --iters 300
import argparse, difflib, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
VERSION = 'GHEE91'


def words(path, fn):
    out = []
    on = False
    for l in open(path):
        if l.startswith('.fn ' + fn + ',') or l.startswith('.fn "' + fn + '",'):
            on = True
            continue
        if on and l.startswith('.endfn'):
            break
        m = re.match(r'/\* .*?\*/\s*(.*)', l)
        if on and m:
            t = m.group(1)
            t = re.sub(r'\.L_[0-9A-F]+', '.L', t)
            t = re.sub(r'^(bl|b) (?!\.L)\S+', r'\1 F', t)
            t = re.sub(r'[\w"@$.<>]+@(sda21|ha|l)\b', r'S@\1', t)
            out.append(t.strip())
    return out


def score(module, unit, orig_fn, our_fn, want):
    obj = f'build/{VERSION}/src/{module}/{unit}.o'
    r = subprocess.run(['ninja', obj], cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        return -1.0
    with tempfile.TemporaryDirectory() as td:
        s = os.path.join(td, 'o.s')
        subprocess.run([f'{ROOT}/build/tools/dtk', 'elf', 'disasm', obj, s], cwd=ROOT,
                       capture_output=True)
        if not os.path.exists(s):
            return -1.0
        got = words(s, our_fn)
    if not got:
        return -1.0
    if got == want:
        return 1.0
    return difflib.SequenceMatcher(None, want, got, autojunk=False).ratio() - 0.0001


SIMPLE = re.compile(r'^\s+[^{}]*;\s*$')
CONTROL = re.compile(r'^\s*(if|for|while|switch|return|case|default|break|continue|else)\b')


def function_span(lines, our_fn):
    name = re.match(r'(\w+?)__', our_fn)
    name = name.group(1) if name else our_fn
    for i, l in enumerate(lines):
        if re.match(r'^[^\s/#].*\b' + re.escape(name) + r'\s*\(.*\)\s*\{\s*$', l):
            for j in range(i + 1, len(lines)):
                if lines[j].startswith('}'):
                    return i + 1, j
    sys.exit(f'function {name} not found')


def mutate(lines, a, b, rng):
    body = lines[a:b]
    idx = [i for i, l in enumerate(body) if SIMPLE.match(l) and not CONTROL.match(l)]
    if len(idx) < 2:
        return None
    for _ in range(20):
        i = rng.choice(idx)
        op = rng.random()
        if op < 0.6:
            j = i + 1
        else:
            j = rng.choice(idx)
        if j not in idx or j == i:
            continue
        ind = lambda s: len(s) - len(s.lstrip())
        if ind(body[i]) != ind(body[j]):
            continue
        nb = body[:]
        if op < 0.6:
            nb[i], nb[j] = nb[j], nb[i]
        else:
            line = nb.pop(i)
            nb.insert(j if j < i else j - 1, line)
        return lines[:a] + nb + lines[b:]
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('module'); ap.add_argument('unit'); ap.add_argument('orig_fn')
    ap.add_argument('our_fn'); ap.add_argument('source')
    ap.add_argument('--iters', type=int, default=200)
    ap.add_argument('--seed', type=int, default=1)
    args = ap.parse_args()
    rng = random.Random(args.seed)
    src = os.path.join(ROOT, args.source)
    orig_text = open(src).read()
    want = words(f'{ROOT}/build/{VERSION}/{args.module}/asm/{args.module}/{args.unit}.s', args.orig_fn)
    if not want:
        sys.exit('original function not found')
    cur = orig_text.split('\n')
    a, b = function_span(cur, args.our_fn)
    try:
        best_score = score(args.module, args.unit, args.orig_fn, args.our_fn, want)
        best = cur
        print(f'start {best_score:.4f}', flush=True)
        for it in range(args.iters):
            cand = mutate(best if rng.random() < 0.7 else cur, a, b, rng)
            if cand is None:
                continue
            open(src, 'w').write('\n'.join(cand))
            s = score(args.module, args.unit, args.orig_fn, args.our_fn, want)
            if s >= best_score:
                if s > best_score:
                    print(f'iter {it}: {s:.4f}', flush=True)
                best_score, best = s, cand
                cur = cand
                if s == 1.0:
                    break
            elif rng.random() < 0.1:
                cur = cand
        open(src + '.best', 'w').write('\n'.join(best))
        print(f'best {best_score:.4f} -> {args.source}.best')
    finally:
        open(src, 'w').write(orig_text)


main()
