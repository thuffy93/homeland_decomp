# prep.py <unit>: writes <out>/<unit>.prep.s, the avetcp unit's asm with .L_ labels at
# its jump-table targets and the jump tables rewritten to use them, so m2c
# can follow the switches (dtk writes main.dol jump tables as fn+0xNN).
# prep.py <unit>: writes $S/av/<unit>.prep.s = the unit's asm with labels at
# jump-table targets, plus the jump tables as .4byte .L_ labels.
import re,sys,glob
import os; S=os.environ.get('AVETCP_OUT', 'build/avetcp_m2c')
u=sys.argv[1]
src=open('build/GHEE91/asm/avetcp/%s.s'%u).read().splitlines()
# function starts
fnaddr={}
cur=None
for i,l in enumerate(src):
    m=re.match(r'\.fn (\S+?),',l)
    if m:
        cur=m.group(1)
        for k in range(i+1,len(src)):
            mm=re.match(r'/\* ([0-9A-F]{8}) ',src[k])
            if mm: fnaddr[cur]=int(mm.group(1),16); break
jt=[]
targets=set()
for f in glob.glob('build/GHEE91/asm/auto_07_*.s'):
    t=open(f).read()
    for m in re.finditer(r'\.obj (jumptable_\w+), \w+\n(.*?)\.endobj',t,re.S):
        ents=re.findall(r'\.4byte (\w+)\+0x([0-9A-F]+)',m.group(2))
        if ents and all(e[0] in fnaddr for e in ents):
            labs=[]
            for fn,off in ents:
                a=fnaddr[fn]+int(off,16); targets.add(a); labs.append('.L_%08X'%a)
            jt.append((m.group(1),labs))
out=[]
for l in src:
    mm=re.match(r'/\* ([0-9A-F]{8}) ',l)
    if mm and int(mm.group(1),16) in targets:
        lab='.L_%08X:'%int(mm.group(1),16)
        if not (out and out[-1].strip()==lab): out.append(lab)
    out.append(l)
out.append('.section .data')
for name,labs in jt:
    out.append('.obj %s, global'%name)
    out+=['\t.4byte %s'%x for x in labs]
    out.append('.endobj %s'%name)
os.makedirs(S, exist_ok=True)
open('%s/%s.prep.s'%(S,u),'w').write('\n'.join(out)+'\n')
print(u,len(jt),'jump tables')
