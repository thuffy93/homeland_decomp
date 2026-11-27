#!/bin/bash
# pipe.sh <unit>: m2cconv, arity/autofix rounds, stackbuf, ptrfix, then error count
u=$1
python3 tools/avetcp/m2cconv.py $u --force >/dev/null 2>&1 || python3 tools/avetcp/m2cconv.py $u >/dev/null 2>&1
for i in 1 2 3 4; do python3 tools/avetcp/arity.py $u >/dev/null 2>&1; python3 tools/avetcp/autofix.py $u >/dev/null 2>&1; done
python3 tools/avetcp/stackbuf.py $u >/dev/null 2>&1
python3 tools/avetcp/ptrfix.py $u >/dev/null 2>&1
echo "$u errors: $(bash tools/avetcp/cc.sh $u 2>&1 | grep -c 'Error:')"
