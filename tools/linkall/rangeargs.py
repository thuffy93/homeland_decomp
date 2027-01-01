#!/usr/bin/env python3
# rangeargs.py: compare, per function, the slot numbers passed to the
# KindRange/ObjectRange constructors (r5, r6) in the original and in our
# build. alone's gCamera has 0x30 creature slots (0x12 for players), the
# client's 0x41 (0x23): a range built with the client's numbers in alone runs
# past the slots (include/game/CameraOfs.h has CAM_PLAYER_SLOTS).
#
# usage: python3 tools/linkall/rangeargs.py [module ...]   (after ninja;
#        default alone client)
import os, re,subprocess,sys
from pathlib import Path
B=Path('build') / os.environ.get('HOMELAND_VERSION', 'GHEJ91'); OD='build/binutils/powerpc-eabi-objdump'
CT=re.compile(r'__ct__(9KindRange|11ObjectRange)Fv?P')
def collect(seq):
    out=[]; li={}
    for ins,ops,target in seq:
        if ins=='li':
            m=re.match(r'(r\d+),\s*(-?0x[0-9a-fA-F]+|-?\d+)$',ops)
            if m: li[m.group(1)]=int(m.group(2),0)
        elif ins=='bl':
            if target and CT.search(target): out.append((li.get('r5'),li.get('r6')))
            li={}
        elif ins in('blr','b'): li={}
        else:
            m=re.match(r'(r\d+),',ops)
            if m and ins not in ('stw','stb','sth','cmpwi','cmplwi','cmpw','cmplw'): li.pop(m.group(1),None)
    return out
def orig(mod):
    res={}
    for f in (B/mod/'asm').rglob('*.s'):
        fn=None;L=[]
        for l in f.read_text().splitlines():
            m=re.match(r'^\.fn (\S+),',l)
            if m: fn=m.group(1);L=[];continue
            if l.startswith('.endfn'):
                if fn: res[fn]=collect(L)
                fn=None;continue
            m=re.search(r'\*/\s+(\w+)\.?\s+(.*)$',l)
            if fn and m:
                ops=m.group(2).strip(); L.append((m.group(1),ops,ops if m.group(1)=='bl' else None))
    return res
def built(mod):
    res={}
    for o in (B/'src'/mod).rglob('*.o'):
        txt=subprocess.run([OD,'-dr',str(o)],capture_output=True,text=True).stdout
        fn=None;L=[]
        for l in txt.splitlines():
            m=re.match(r'^[0-9a-f]+ <(.+)>:$',l)
            if m:
                if fn: res[fn]=collect(L)
                fn=m.group(1);L=[];continue
            m=re.search(r'R_PPC_REL24\s+(\S+)',l)
            if m and L and L[-1][0]=='bl': L[-1]=('bl',L[-1][1],m.group(1)); continue
            m=re.match(r'^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*(\w+)\.?\s+(.*)$',l)
            if m and fn: L.append((m.group(1),re.sub(r',\s*',',',m.group(2).split('<')[0].strip()),None))
        if fn: res[fn]=collect(L)
    return res
for mod in sys.argv[1:] or ['alone','client']:
    O=orig(mod); N=built(mod)
    for fn in sorted(N):
        if fn in O and N[fn] and N[fn]!=O[fn]:
            print(mod,fn,'orig',O[fn],'ours',N[fn])
