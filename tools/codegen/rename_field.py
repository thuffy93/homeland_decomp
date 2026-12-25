#!/usr/bin/env python3
"""Rename struct members, letting the compiler find their uses.

    tools/codegen/rename_field.py fields.tsv --work DIR [--apply]

fields.tsv lines: file, line, struct, old name, new name (more columns are ignored; new name SKIP is skipped; +name drops\na union member and uses name, another member of that union, instead).
Each member is renamed at its definition in a copy of src/ and include/ under DIR. Every unit that sees the
definition is then compiled there and the uses the compiler reports as undefined are renamed, until all compile.
Members with one old name that a unit sees in several structs are done in separate rounds, so a report always
belongs to one struct. --apply copies the changed files back. Code no unit compiles keeps the old name, and a use
that finds another member or variable of the old or new name is not reported: build and run the gate afterwards.
"""
import argparse, collections, os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument('tsv'); ap.add_argument('--work', required=True); ap.add_argument('--apply', action='store_true')
ap.add_argument('-j', type=int, default=max(1, (os.cpu_count() or 4) - 2))
a = ap.parse_args()
root = os.getcwd()
work = os.path.abspath(a.work)

def rd(p):
    with open(p, 'rb') as f: return f.read().decode('latin-1')
def wr(p, t):
    with open(p, 'wb') as f: f.write(t.encode('latin-1'))

entries = []
for l in open(a.tsv, encoding='utf-8'):
    r = l.rstrip('\n').split('\t')
    if len(r) >= 5 and r[4] not in ('SKIP', '', r[3]): entries.append((r[0], int(r[1]), r[2], r[3], r[4]))

# the units: object -> (command, files it reads)
cmds = {}
for l in subprocess.run(['ninja', '-t', 'commands', 'all_source'], capture_output=True, text=True, check=True).stdout.split('\n'):
    m = re.search(r'mwcceppc\.exe (.*) -c (\S+) -o (\S+)', l)
    if not m or not m[2].startswith('src/'): continue
    obj = m[3] + '/' + os.path.splitext(os.path.basename(m[2]))[0] + '.o'
    c = l.split(' && ')[0].replace('-maxerrors 1', '-maxerrors 0').replace('-MMD ', '')
    cmds[obj] = (re.sub(r' -o \S+', ' -o ' + os.path.join(work, 'out', obj.replace('/', '_')), c), m[2])
deps = collections.defaultdict(set)
cur = None
for l in subprocess.run(['ninja', '-t', 'deps'], capture_output=True, text=True, check=True).stdout.split('\n'):
    if l and not l[0].isspace(): cur = l.split(':')[0]
    elif l.strip(): deps[os.path.relpath(l.strip(), root)].add(cur)
def units(f): return {o for o in deps.get(f, ()) if o in cmds} | {o for o, (_, s) in cmds.items() if s == f}

if os.path.isdir(work): shutil.rmtree(work)
os.makedirs(work + '/out')
for d in ('src', 'include'): shutil.copytree(d, os.path.join(work, d))
for d in ('build', 'tools', 'config'): os.symlink(os.path.join(root, d), os.path.join(work, d))

def compile_(o):
    p = subprocess.run(cmds[o][0], shell=True, cwd=work, capture_output=True)
    return o, p.returncode, (p.stdout + p.stderr).decode('latin-1').replace('\r', '')

def parse(out, src):
    """(file, line, column in the stripped line, identifier) of each undefined identifier; other errors as text"""
    f, hits, other = src, [], []
    for b in re.split(r'^### .*\n', out, flags=re.M)[1:]:
        m = re.search(r'^#\s+(?:File|In): (.*)$', b, re.M)
        if m:
            f = m[1].strip().replace('\\', '/')
            f = os.path.normpath(f[2:] if re.match(r'[A-Za-z]:', f) else f)
            if f.startswith(work): f = os.path.relpath(f, work)
        e = re.search(r"^#( +)(\d+):( *)(.*)\n#\s+Error:( *)\^.*\n#\s+(?:undefined identifier '(\w+)'|'(\w+)' is not a struct|declaration syntax error)", b, re.M)
        if not e: 
            if 'Error' in b: other.append(f + ': ' + b[:300])
            continue
        ls = b.split('\n'); i = next(k for k, x in enumerate(ls) if re.match(r'#\s+Error:', x))
        start = len('#' + e[1] + e[2] + ':' + e[3])
        col = ls[i].index('^') - start
        name = e[6] or e[7] or (re.match(r'\w+', e[4][col:]) or [''])[0]  # (a constructor's initialiser: a syntax error)
        hits.append((f, int(e[2]), col, name))
    return hits, other

def in_macro(line, old, new):
    """rename the first old in the body of a macro that line uses"""
    for mac in dict.fromkeys(re.findall(r'\b[A-Z][A-Z0-9_]{3,}\b', line)):
        g = subprocess.run(['grep', '-rlE', r'^\s*#\s*define\s+' + mac + r'\b', 'src', 'include'], cwd=work, capture_output=True, text=True)
        for f in g.stdout.split():
            t = rd(os.path.join(work, f))
            for m in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+' + mac + r'\b(?:[^\n]*\\\r?\n)*[^\n]*', t, re.M):
                u, n = re.subn(r'\b%s\b' % old, new, m[0], count=1)
                if n: wr(os.path.join(work, f), t[:m.start()] + u + t[m.end():]); return True
    return False

todo = entries; rnd = 0; bad = []
while todo:
    rnd += 1; now = []; later = []; used = {}
    for e in todo:
        if e[4][0] == '+' and any(x[4][0] != '+' for x in todo): later.append(e); continue  # (merges last)
        us = units(e[0])
        if not us: bad.append(('no unit compiles it', e)); continue
        if any(used.get((u, e[3]), e[2] + e[4] ) != e[2] + e[4] for u in us): later.append(e); continue
        for u in us: used[u, e[3]] = e[2] + e[4]
        now.append((e, us))
    snap = {}
    new = {}
    for e, us in now:
        f, n, st, old, nw = e; p = os.path.join(work, f); t = rd(p).split('\n')
        code = re.split(r'//', t[n - 1])[0]
        if len(re.findall(r'\b%s\b' % old, code)) != 1: bad.append(('definition not found', e)); continue
        if nw[0] == '+':  # another name of a union member: drop it and use the first
            nw = nw[1:]; left = re.sub(r'\w[\w ]*\b%s; ?' % old, '', code, count=1)
        else: left = re.sub(r'\b%s\b' % old, nw, code, count=1)
        t[n - 1] = left + t[n - 1][len(code):]
        wr(p, '\n'.join(t))
        for u in us: new[u, old] = nw
    pend = sorted({u for u, _ in new}); clean = False
    for it in range(200):
        if not pend: break
        # a shared header's uses show up one at a time: settle them on a sample before compiling every unit
        rest = []
        if len(pend) > 60 and not clean:
            step = len(pend) // 40; sample = pend[::step]; rest = sorted(set(pend) - set(sample)); pend = sample
        fix = collections.defaultdict(dict); still = []; stuck = []
        with ThreadPoolExecutor(a.j) as ex:
            for o, rc, out in ex.map(compile_, pend):
                if rc == 0: continue
                hits, other = parse(out, cmds[o][1]); got = False
                for f, n, col, ident in hits:
                    if (o, ident) in new and os.path.exists(os.path.join(work, f)):
                        fix[f].setdefault((n, col, ident), set()).add(new[o, ident]); got = True
                (still if got else stuck).append(o)
                if not got: other = other or [str(hits)[:200]]
                if not got: bad.append(('stuck', o, (other or [out[:400]])[0]))
        done = 0; macros = []
        for f, hs in fix.items():
            t = rd(os.path.join(work, f)).split('\n')
            for (n, col, ident), ns in sorted(hs.items(), key=lambda x: (x[0][0], -x[0][1])):
                if len(ns) > 1: bad.append(('two names', f, n, ident, ns)); continue
                l = t[n - 1]; at = col + len(l) - len(l.lstrip())
                c = [m.start() for m in re.finditer(r'\b%s\b' % ident, l)]
                if not c: macros.append((l, f, n, ident, next(iter(ns)))); continue
                k = min(c, key=lambda x: abs(x - at))
                if len(c) > 1 and abs(k - at) > 1: bad.append(('unsure', f, n, ident, l.strip()[:120])); continue
                t[n - 1] = l[:k] + next(iter(ns)) + l[k + len(ident):]; done += 1
            wr(os.path.join(work, f), '\n'.join(t))
        fixed = set()
        for l, f, n, ident, nw in macros:
            if in_macro(l, ident, nw): done += 1; fixed.add(ident)
            elif ident not in fixed: bad.append(('use not found', f, n, ident))
        print(f'round {rnd}.{it}: {len(pend)} units, {done} uses renamed, {len(stuck)} stuck', flush=True)
        if not done and still: bad += [('left', o) for o in still]; break
        clean = bool(rest) and not still
        pend = sorted(still + rest)
    todo = later
for b in bad: print('PROBLEM', *b)
ch = []
for d in ('src', 'include'):
    for r, _, fs in os.walk(os.path.join(work, d)):
        for f in fs:
            p = os.path.relpath(os.path.join(r, f), work)
            if rd(os.path.join(work, p)) != rd(p): ch.append(p)
print(f'{len(entries)} members, {len(ch)} files changed, {len(bad)} problems')
if a.apply and not bad:
    for p in ch: shutil.copyfile(os.path.join(work, p), p)
    print('applied')
sys.exit(bool(bad))
