# repfn.py <file> <name> <newfile>: replace the definition of function <name> with <newfile>'s text
import sys,re
f,name,new=sys.argv[1:4]
s=open(f).read(); n=open(new).read().rstrip()+'\n'
m=re.search(r'^[A-Za-z_][^\n;=()]*\b'+re.escape(name)+r'\([^;{]*\)\s*\{', s, re.M)  # a definition at column 0, not a call
assert m, name
i=m.start(); j=s.index('{',m.start()); d=0
while True:
    c=s[j]
    if c=='{': d+=1
    elif c=='}':
        d-=1
        if d==0: break
    j+=1
s=s[:i]+n+s[j+2:]
open(f,'w').write(s)
