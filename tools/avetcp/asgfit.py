# asgfit.py <unit> <fn> "<stmt1>" "<stmt2>" ...: tries every order of a run of consecutive assignment lines (given without indent; dependencies kept) in src/avetcp/<unit>.c and keeps the best odiff score. Check report.json afterwards.
import itertools,subprocess,re,sys
from pathlib import Path
unit,fn=sys.argv[1:3]; sts=sys.argv[3:]
p=Path('src/avetcp/%s.c'%unit); src=p.read_bytes().decode('latin1'); nl='\r\n' if '\r\n' in src else '\n'
old=nl.join('    '+x for x in sts); assert old in src, 'run not found'
def score(s):
    p.write_bytes(s.encode('latin1')); subprocess.run(['ninja','build/GHEE91/src/avetcp/%s.o'%unit],capture_output=True)
    o=subprocess.run(['python3','tools/codegen/odiff.py','main/avetcp/'+unit,fn],capture_output=True,text=True).stdout
    m=re.search(r'match ([\d.]+)%',o); return float(m.group(1)) if m else 0
base=score(src); best=(base,src)
for perm in itertools.permutations(sts):
    s=src.replace(old,nl.join('    '+x for x in perm))
    # keep dependency: a statement using a name must follow its assignment
    ok=True
    for a,x in enumerate(perm):
        for y in perm[a+1:]:
            lhs=y.split('=')[0].strip()
            if re.search(r'\b%s\b'%re.escape(lhs),x.split('=',1)[1]): ok=False
    if not ok: continue
    sc=score(s)
    if sc>best[0]: best=(sc,s)
p.write_bytes(best[1].encode('latin1')); subprocess.run(['ninja','build/GHEE91/src/avetcp/%s.o'%unit],capture_output=True)
print(fn,base,'->',best[0])
