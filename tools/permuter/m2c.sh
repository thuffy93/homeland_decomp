#!/bin/bash
# Draft C++ for one function with m2c (github.com/matt-kempster/m2c, cloned
# into build/m2c; run with the venv that has pycparser).
#
# usage: tools/permuter/m2c.sh <function> [module] [extra m2c args...]
#   tools/permuter/m2c.sh fn_3_3C5B0
#   tools/permuter/m2c.sh fn_2_9B1EC alone --context build/GHEJ91/src/alone/CSocketPS.ctx
# Finds the dtk asm file that defines the function (in the given module, or
# any module) and prints m2c's draft.
set -e
cd "$(dirname "$0")/../.."
fn="$1"; shift || true
mod=""
if [ -n "$1" ] && [[ "$1" != -* ]]; then mod="$1"; shift; fi
PY=build/permuter-venv/bin/python
[ -x "$PY" ] || PY=python3
dirs="build/GHEJ91/${mod:-*}/asm"
f=$(grep -l -r --include='*.s' "^\.fn $fn," $dirs 2>/dev/null | grep -v '/auto_' | head -1)
[ -n "$f" ] || f=$(grep -l -r --include='*.s' "^\.fn $fn," $dirs 2>/dev/null | head -1)
if [ -z "$f" ]; then echo "function $fn not found under $dirs" >&2; exit 1; fi
echo "// $f" >&2
exec "$PY" build/m2c/m2c.py -t ppc-mwcc-c++ -f "$fn" "$@" "$f"
