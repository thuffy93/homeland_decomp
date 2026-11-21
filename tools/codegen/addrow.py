#!/usr/bin/env python3
"""addrow.py "<alone>\t<server>\t<ret>\t<params>" ...: adds or replaces callee
rows in config/GHEE91/script_callees.tsv, keeping its line endings (the
file is CRLF now, so sed edits miss)."""
import sys
from pathlib import Path
t=Path('config/GHEE91/script_callees.tsv'); b=t.read_bytes()
nl=b'\r\n' if b'\r\n' in b else b'\n'
lines=[l for l in b.split(nl) if l]
for r in sys.argv[1:]:
    key=r.split('\t')[0].encode()
    lines=[l for l in lines if not l.startswith(key+b'\t')]
    lines.append(r.encode())
h=[l for l in lines if l.startswith(b'#')]; rest=sorted(set(l for l in lines if not l.startswith(b'#')))
t.write_bytes(nl.join(h+rest)+nl)
