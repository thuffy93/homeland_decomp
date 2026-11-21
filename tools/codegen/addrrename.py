#!/usr/bin/env python3
"""addrrename.py <module> <addr>=<name> ...: renames the function at each
.text address (hex) in config/GHEE91/<module>/symbols.txt."""
import re,sys
from pathlib import Path
mod=sys.argv[1]; p=Path(f'config/GHEE91/{mod}/symbols.txt'); t=p.read_text()
for x in sys.argv[2:]:
    a,n=x.split('='); a=int(a,16)
    t,k=re.subn(r'^\S+ = (\.text:0x%08X; // type:function)'%a, n+r' = \1', t, flags=re.M)
    assert k==1,(mod,hex(a))
p.write_text(t)
