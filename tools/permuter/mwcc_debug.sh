#!/bin/bash
# Dump MWCC's internal passes and register allocation for one function
# (github.com/cadmic/mwcc-debugger, run under the gdb-stub branch of
# github.com/encounter/retrowin32; both cloned and built into build/).
#
# usage: tools/permuter/mwcc_debug.sh <module>/<Unit> <mangled function> [outdir]
#   tools/permuter/mwcc_debug.sh client/MotionStateCCFeatSentinelBeam \
#       Update__29MotionStateCCFeatSentinelBeamFP9CCreature
# Output (default build/mwcc-debug/<function>/):
#   regalloc-{gpr,fpr}-pass-N-assigned.txt  allocation order (highest priority
#                                           first) and the register each got
#   backend-16-before-regalloc.txt          PCode with virtual registers, to
#                                           tell which variable is which
#   frontend-*.txt / backend-*.txt          the other passes
# Needs gdb (with Python).
set -e
cd "$(dirname "$0")/../.."
unit="$1"; fn="$2"
out="${3:-build/mwcc-debug/$fn}"
[ -n "$unit" ] && [ -n "$fn" ] || { sed -n 2,16p "$0"; exit 1; }
obj="build/GHEE91/src/$unit.o"
cmd=$(ninja -t commands "$obj" | tail -1 \
    | grep -o 'build/compilers/GC/[^ ]*/mwcceppc.exe.*' \
    | sed -e 's/ && .*//' -e 's/ -MMD//' -e 's/ -o [^ ]*//')
[ -n "$cmd" ] || { echo "no compile command for $obj" >&2; exit 1; }
mkdir -p "$out"
exec python3 build/mwcc-debugger/mwcc_debugger.py \
    -e build/retrowin32/target/lto/retrowin32 \
    -a "$cmd -o $out/out.o" "$fn" "$out"
