# permfit.py <unit> <fn> [nfixed]: permutes the last five (or all after [nfixed]) of a function's leading plain
# declarations after the first <nfixed>, keeping the best score.
import itertools,subprocess,re,sys
from pathlib import Path
u,fn=sys.argv[1],sys.argv[2]; nfix=int(sys.argv[3]) if len(sys.argv)>3 else -1
p=Path('src/avetcp/%s.c'%u); base=p.read_text()
m=re.search(r'\n[^\n;]*\b%s\([^;{]*\)\s*\{\n'%fn, base)
if not m: print(fn,'nodef'); sys.exit()
i=m.end()
lines=[]
k=i
while True:
    e=base.index('\n',k)
    l=base[k:e+1]
    if re.match(r'    [A-Za-z_][\w ]*\*?\s*\**\w+(\[[^\]]*\])?( = [^;()]*(\([^;()]*\))?[^;()]*)?;\n$', l) and '(' not in l.split('=')[0]:
        lines.append(l); k=e+1
    else: break
block=''.join(lines)
def sc():
    if subprocess.run(['ninja','build/GHEE91/src/avetcp/%s.o'%u],capture_output=True).returncode: return 0
    o=subprocess.run(['python3','tools/codegen/odiff.py','main/avetcp/'+u,fn],capture_output=True,text=True).stdout
    mm=re.search(r'match ([\d.]+)',o); return float(mm.group(1)) if mm else 0
b0=sc(); best=(b0,lines)
if nfix<0: nfix=max(0,len(lines)-5)
if len(lines)-nfix<2: print(fn,'skip'); sys.exit()
fixed=lines[:nfix]; free=lines[nfix:]
for perm in itertools.permutations(free):
    t=base[:i]+''.join(fixed+list(perm))+base[i+len(block):]
    p.write_text(t); x=sc()
    if x>best[0]+1e-9: best=(x,fixed+list(perm))
    if x>=100: break
p.write_text(base[:i]+''.join(best[1])+base[i+len(block):])
print(fn,b0,'->',best[0]); print(''.join(best[1]))
sc()
