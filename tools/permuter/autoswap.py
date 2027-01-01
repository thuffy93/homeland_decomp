#!/usr/bin/env python3
# autoswap.py <candidates.txt> [minpct] [apply]: for each candidate line
# "<unit> <symbol> <pct>" (unit as in report.json), swap independent local
# declarations (consecutive declaration lines only) and keep the variant that
# scores highest via fs.py, greedily. Prints WIN lines; with "apply" writes the
# winners into the source. Check the whole report afterwards: shared sources
# can lose an exact match in another module.
# Candidates, e.g.: units/functions at 97-100% from build/GHEE91/report.json.
# autoswap.py <regscan.txt> [minpct]: for each register-only near-miss, try swapping
# adjacent local declarations; report variants that raise the score.
import re,sys,subprocess,os
MIN=float(sys.argv[2]) if len(sys.argv)>2 else 99.0
APPLY=len(sys.argv)>3 and sys.argv[3]=='apply'
lines=[l.split() for l in open(sys.argv[1]) if l.strip()]
DECL=re.compile(r'^(\s+)(?:const |static )?(?:unsigned |signed )?[A-Za-z_][\w:<>]*(?:\s*\*+\s*|\s+)\**\s*(\w+)(?:\[[^\]]*\])?(?:\s*=\s*[^;]+)?;\s*$')
def fname(m):
    # mangled -> (class, name) best effort
    mm=re.match(r'^(\w+?)__(\d+)(\w+)',m)
    if mm: return mm.group(3)[:int(mm.group(2))]+'::'+mm.group(1)
    mm=re.match(r'^(\w+?)__F',m)
    if mm: return mm.group(1)
    if '__' not in m: return m
    return None
def srcfile(u):
    _,mod,unit=u.split('/')  # main/game/X lives in src/game/X
    cfg=open('configure.py').read()
    m=re.search(r'Object\(\w+, "%s/%s\.(cpp|c)"(?:, source="([^"]+)")?'%(mod,unit),cfg)
    if not m: return None
    p='src/'+(m.group(2) or '%s/%s.%s'%(mod,unit,m.group(1)))
    s=open(p,encoding='latin-1').read()
    inc=re.findall(r'#include "((?:shared|alone|client|server)/[^"]+\.cpp)"',s)
    if len(s)<600 and inc: p='src/'+inc[0]
    return p
def score(mod,unit,fn,umod=None):
    env=dict(os.environ,UMOD=umod) if umod else None
    o=subprocess.run(['python3','tools/permuter/fs.py',mod,unit,fn],capture_output=True,text=True,env=env).stdout.split()
    try: return float(o[1])
    except: return None
done=set()
import glob
ALIAS={}
for h in glob.glob('include/alone/*.h')+glob.glob('include/server/*.h')+glob.glob('src/shared/**/*.cpp', recursive=True):
    for a,b in re.findall(r'#define (\w+) (\w+)',open(h,encoding='latin-1').read()):
        ALIAS.setdefault(b,set()).add(a)
def names(fn):
    n=fname(fn)
    out=[n] if n else []
    if fn.startswith('__ct__'):
        mm=re.match(r'__ct__(\d+)(\w+?)F',fn)
        if mm: c=mm.group(2)[:int(mm.group(1))]; out.append(c+'::'+c)
    for a in ALIAS.get(fn,()): out.append(a)
    return out
for parts in lines:
    u,fn,pct=parts[0],parts[1],float(parts[2])
    if pct<MIN: continue
    cands=names(fn)
    if not cands: continue
    P=srcfile(u)
    if not P or not os.path.exists(P): continue
    base=open(P,newline='',encoding='latin-1').read()
    nl='\r\n' if '\r\n' in base else '\n'
    ms=[]
    for name in cands:
        pat=re.compile(r'(?m)^[^\n;]*?\b'+re.escape(name)+r'\([^;{]*\)\s*(?:const\s*)?(?::[^{;]*)?\{')
        ms=list(pat.finditer(base))
        if len(ms)==1: break
    if len(ms)!=1: print('NOSRC',u,fn,len(ms),flush=True); continue
    i=ms[0].start(); j=base.find(nl+'}'+nl,i)
    body=base[i:j].split(nl)
    umod,mod,unit=u.split('/')
    key=(P,i)
    if key in done: continue
    done.add(key)
    print('TRY',u,fn,pct,flush=True)
    best=pct; bestv=None; cur=body; applied=[]
    while True:
        rbest=best; rbody=None; rdesc=None
        idx=[k for k in range(1,len(cur)-1) if DECL.match(cur[k])]
        for x in range(len(idx)):
            for y in range(x+1,min(x+4,len(idx))):
                k1,k2=idx[x],idx[y]
                a=DECL.match(cur[k1]); b=DECL.match(cur[k2])
                if a.group(1)!=b.group(1): continue
                if not all(DECL.match(cur[t]) for t in range(k1,k2+1)): continue
                if any(re.search(r'\b'+a.group(2)+r'\b',cur[t]) for t in range(k1+1,k2+1)): continue
                if any(re.search(r'\b'+DECL.match(cur[t]).group(2)+r'\b',cur[k2]) for t in range(k1,k2) if DECL.match(cur[t])): continue
                nb=cur[:]; nb[k1],nb[k2]=cur[k2],cur[k1]
                try:
                    open(P,'w',newline='',encoding='latin-1').write(base[:i]+nl.join(nb)+base[j:])
                    sc=score(mod,unit,fn,umod)
                finally:
                    open(P,'w',newline='',encoding='latin-1').write(base)
                if sc is not None and sc>rbest+0.05: rbest=sc; rbody=nb; rdesc=(cur[k1].strip(),cur[k2].strip())
        if rbody is None: break
        best=rbest; cur=rbody; applied.append(rdesc); bestv=applied
        if best>=100: break
    if bestv and APPLY:
        base=base[:i]+nl.join(cur)+base[j:]
        open(P,'w',newline='',encoding='latin-1').write(base)
    if bestv: print('WIN',u,fn,pct,'->',best,P,bestv,flush=True)
subprocess.run(['ninja','-k','0'],capture_output=True)
