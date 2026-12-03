# tcbfit.py <unit> <file>: rewrite each 'Tcb* t = TCB(n);' / 't = TCB(n);' to the
# two-step table load ('t = gTcbTable; t += n;'), keeping a site only if its
# function's odiff score rises (the original loads the table pointer with a
# folded lwz @l only in that form).
import re, subprocess, sys
unit, path = sys.argv[1], sys.argv[2]
def score(fn):
    o = subprocess.run(['python3','tools/codegen/odiff.py','main/avetcp/'+unit,fn],capture_output=True,text=True).stdout
    m = re.search(r'match ([0-9.]+)%', o); return float(m.group(1)) if m else -1
def build():
    return subprocess.run(['ninja','build/GHEE91/src/avetcp/'+unit+'.o'],capture_output=True,text=True).returncode==0
def fn_at(lines, i):
    for k in range(i,-1,-1):
        m = re.match(r'^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\(', lines[k])
        if m and not lines[k].startswith(' ') and not lines[k].rstrip().endswith(';'): return m.group(1)
    return None
src = open(path).read()
L = src.split('\n')
PAT1 = r'^(\s+)(Tcb\s*\*\s*)?(\w+)\s*=\s*TCB\((\w+)\);\s*$'
PAT2 = r'^(\s+)()(\w+)\s*=\s*\(\(u8\*\)&gTcbTable\[(\w+)\]\);\s*$'
sites = [i for i,l in enumerate(L) if re.match(PAT1, l) or re.match(PAT2, l)]
kept = 0
for i in reversed(sites):
    L = open(path).read().split('\n')
    m = re.match(PAT1, L[i]); pat2 = False
    if not m:
        m = re.match(PAT2, L[i]); pat2 = True
    if not m: continue
    ind, decl, var, idx = m.groups()
    fn = fn_at(L, i)
    before = score(fn)
    new = L[:]
    if pat2:
        new[i] = f'{ind}{{\n{ind}    Tcb *t_ = gTcbTable;\n{ind}    t_ += {idx};\n{ind}    {var} = (u8 *)t_;\n{ind}}}'
    else:
        new[i] = f'{ind}{decl or ""}{var} = gTcbTable;\n{ind}{var} += {idx};'
    open(path,'w').write('\n'.join(new))
    after = score(fn) if build() else -1
    if after > before + 1e-6:
        kept += 1; print('kept', fn, before, '->', after)
    else:
        open(path,'w').write('\n'.join(L)); build(); print('reverted', fn, before, after)
print(kept, 'kept of', len(sites))
