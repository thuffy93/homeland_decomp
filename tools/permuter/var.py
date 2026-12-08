#!/usr/bin/env python3
# var.py <spec.py> [names...]: score source variants of one function, then restore the file.
# The spec defines:
#   MODS     = [(mod, unit, symbol-prefix[, umod]), ...]  scored with fs.py (umod: e.g. 'main' for game units)
#   PATHF    = source file
#   HEAD     = a unique single line where the region starts; edits apply from there to the next
#              line holding only "}" (the end of that function)
#   VARIANTS = {name: [(old, new), ...]}  each old must occur in the region (first occurrence
#              is replaced, in order); text uses \n, converted to the file's line endings
#   PRE/POST = optional {name: text} inserted before the region / after it
# Prints "name mod=pct ..." per variant (MISSING when an old text is absent, MWCC on a build error).
import os, runpy, subprocess, sys
spec = runpy.run_path(sys.argv[1])
only = sys.argv[2:]
root = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
os.chdir(root)
FS = os.path.join(root, 'tools/permuter/fs.py')
P = spec['PATHF']
base = open(P, encoding='latin-1', newline='').read()
nl = '\r\n' if '\r\n' in base else '\n'


def apply(text, edits, name):
    head = spec['HEAD'].replace('\n', nl)
    i = text.index(head)
    j = text.index(nl + '}' + nl, i) + len(nl + '}' + nl)
    region = text[i:j]
    for old, new in edits:
        o = old.replace('\n', nl)
        if o not in region:
            return None, 'MISSING %r' % old[:60]
        region = region.replace(o, new.replace('\n', nl), 1)
    pre = spec.get('PRE', {}).get(name, '').replace('\n', nl)
    post = spec.get('POST', {}).get(name, '').replace('\n', nl)
    return text[:i] + pre + region + post + text[j:], None


if __name__ == '__main__':
    try:
        for name, edits in spec['VARIANTS'].items():
            if only and name not in only:
                continue
            new, err = apply(base, edits, name)
            if err:
                print(name, err, flush=True)
                continue
            open(P, 'w', encoding='latin-1', newline='').write(new)
            res = []
            for e in spec['MODS']:
                m, u, p = e[:3]
                env = dict(os.environ, UMOD=e[3]) if len(e) > 3 else None
                r = subprocess.run(['python3', FS, m, u, p], capture_output=True, text=True, env=env)
                w = r.stdout.split()
                if r.returncode or not w:
                    score = 'MWCC'
                else:
                    score = w[1]
                res.append('%s=%s' % (m, score))
            print(name, ' '.join(res), flush=True)
    finally:
        open(P, 'w', encoding='latin-1', newline='').write(base)
