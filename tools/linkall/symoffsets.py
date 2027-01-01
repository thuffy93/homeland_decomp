#!/usr/bin/env python3
# symoffsets.py: compare, per function, the offsets a module's code applies to
# one data symbol in the original (build/GHEJ91/<m>/asm) and in our build
# (build/GHEJ91/src/<m>/*.o). A function that reaches other offsets reads or
# writes other fields, though objdiff may still score it near 100%: shared
# sources written against the client's layout and built for alone (alone's
# gCamera is 0x44 shorter past +0x104; see include/game/CameraOfs.h).
# "ours-only" offsets reached through another label in the original (a
# unit's bss base) are the same field; check those by hand.
#
# usage: python3 tools/linkall/symoffsets.py [symbol] [module]   (after ninja;
#        default gCamera alone)
import os, re, subprocess, sys
from collections import Counter
from pathlib import Path
B=Path('build') / os.environ.get('HOMELAND_VERSION', 'GHEJ91'); OD='build/binutils/powerpc-eabi-objdump'
SYM=sys.argv[1] if len(sys.argv)>1 else 'gCamera'
def scan(lines):
    # lines: (mnemonic, operands) per instruction, with marker for 'base loaded' via @l reloc
    res=Counter(); regs={}
    for ins,ops,isbase in lines:
        if isinstance(isbase,tuple):
            kind,add=isbase
            m=re.match(r'(r\d+),',ops)
            if kind=='base' and m:
                regs[m.group(1)]=add
                if add: res[add]+=1
            elif kind=='direct':
                res[add]+=1
            continue
        if isbase:
            m=re.match(r'(r\d+),',ops); regs[m.group(1)]=0 if m else None; continue
        m=re.match(r'(r\d+), (r\d+), (-?0x[0-9a-f]+|-?\d+)$',ops)
        if ins=='addi' and m and m.group(2) in regs:
            off=regs[m.group(2)]+int(m.group(3),0); res[off]+=1; regs[m.group(1)]=off; continue
        m=re.match(r'(r\d+|f\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',ops)
        if m and m.group(3) in regs:
            res[regs[m.group(3)]+int(m.group(2),0)]+=1
        m=re.match(r'(r\d+)',ops)
        if m and ins not in ('stw','stb','sth','stfs','stfd','cmpwi','cmplwi','cmpw','stwu') and m.group(1) in regs: del regs[m.group(1)]
    return res
def orig(mod):
    out={}
    for f in (B/mod/'asm').rglob('*.s'):
        fn=None;L=[]
        for l in f.read_text().splitlines():
            m=re.match(r'^\.fn (\S+),',l)
            if m: fn=m.group(1);L=[];continue
            if l.startswith('.endfn'):
                if fn: out[fn]=scan(L)
                fn=None;continue
            m=re.search(r'\*/\s+(\w+)\.?\s+(.*)$',l)
            if fn and m:
                ops=m.group(2).strip(); isb=f'{SYM}@l' in ops
                L.append((m.group(1).rstrip('.'),ops.replace(f'{SYM}@l','0'),isb))
    return out
def built(mod):
    out={}
    for o in (B/'src'/mod).rglob('*.o'):
        txt=subprocess.run([OD,'-dr',str(o)],capture_output=True,text=True).stdout
        fn=None;L=[];pend=False
        for l in txt.splitlines():
            m=re.match(r'^[0-9a-f]+ <(.+)>:$',l)
            if m:
                if fn: out[fn]=scan(L)
                fn=m.group(1);L=[];continue
            m=re.search(r'R_PPC_(ADDR16_LO|EMB_SDA21|ADDR16)\s+'+SYM+r'(?:\+(0x[0-9a-f]+))?$',l.strip())
            if m:
                add=int(m.group(2),16) if m.group(2) else 0
                if L:
                    ins,ops,_=L[-1]
                    if ins=='addi':
                        L[-1]=(ins,ops,('base',add))
                    else:  # a load/store straight off the symbol
                        L[-1]=(ins,ops,('direct',add))
                continue
            m=re.match(r'^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(\w+)\.?\s+(.*)$',l)
            if m and fn: L.append((m.group(1).rstrip('.'),re.sub(r',\s*',', ',m.group(2).split('<')[0].strip()),False))
        if fn: out[fn]=scan(L)
    return out
mod=sys.argv[2] if len(sys.argv)>2 else 'alone'
O=orig(mod); N=built(mod)
for fn in sorted(N):
    if fn in O and (N[fn] or O[fn]) and N[fn]!=O[fn]:
        a=sorted(set(O[fn])-set(N[fn])); b=sorted(set(N[fn])-set(O[fn]))
        if a or b: print(fn,'orig-only',[hex(x) for x in a],'ours-only',[hex(x) for x in b])
