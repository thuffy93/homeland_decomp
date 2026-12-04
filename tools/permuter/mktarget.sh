#!/bin/bash
# mktarget.sh <asm-symbol> <module> <new-name>: build target.o (and fn.s/target.s)
# in the current directory from the original's dtk asm, renaming the function
# to <new-name> (the name base.c uses). <module> is alone/client/server/main/start.
ROOT="${HOMELAND_ROOT:-$(git rev-parse --show-toplevel)}"
ASM=$(grep -rl "^\.fn $1," "$ROOT/build/GHEE91/$2/asm" | head -1)
[ -n "$ASM" ] || { echo "no .fn $1 in build/GHEE91/$2/asm" >&2; exit 1; }
awk -v f="$1" '$1==".fn" && $2==f"," {p=1} p {print} p && /^\.endfn/ {exit}' "$ASM" > fn.s
{ echo '.include "macros.inc"'; echo '.text'; sed -e "s/$1/$3/g" fn.s; } > target.s
"$ROOT/build/binutils/powerpc-eabi-as" -mgekko -I "$ROOT/build/GHEE91/include" target.s -o target.o
"$ROOT/build/binutils/powerpc-eabi-objdump" -dr -EB -mpowerpc -M broadway target.o | head -20
