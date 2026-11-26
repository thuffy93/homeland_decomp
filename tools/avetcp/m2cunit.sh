#!/bin/bash
# m2cunit.sh <unit>: m2c drafts (as C) of every function of avetcp/<unit>,
# into build/avetcp_m2c/<unit>.m2c.c. Needs the m2c clone and venv in the
# main checkout's build/ (see the decomp-tooling notes).
set -e
cd "$(dirname "$0")/../.."
u=$1; shift
OUT=build/avetcp_m2c; mkdir -p $OUT
PY=/home/thuff/homeland_decomp/build/permuter-venv/bin/python
M=/home/thuff/homeland_decomp/build/m2c/m2c.py
AVETCP_OUT=$OUT python3 tools/avetcp/prep.py $u
out=$OUT/$u.m2c.c; : > $out
for fn in $(grep "^\.fn" build/GHEE91/asm/avetcp/$u.s | sed 's/\.fn \([^,]*\),.*/\1/'); do
  echo "// ==== $fn" >> $out
  $PY $M --target ppc-mwcc-c "$@" -f $fn $OUT/$u.prep.s >> $out 2>&1 || echo "// m2c failed" >> $out
done
wc -l $out
