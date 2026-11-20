#!/bin/bash
# show.sh <mod>/<unit>: a unit's asm without the standard __sinit body and frame boilerplate
cd "$(dirname "$0")/../.."
m=${1%%/*}; n=${1##*/}
echo "=== $1  $(grep -A6 "^$1.cpp:" config/GHEE91/$m/splits.txt | grep -E 'data|rodata|bss' | tr -s ' \t' ' ' | tr '\n' ' ')"
sed 's/^\/\* [0-9A-F]* [0-9A-F]*  [0-9A-F ]*\*\/\t//' build/GHEE91/$m/asm/$m/$n.s | awk '
/^\.fn /{buf=$0; fn=1; n=0; delete lines; next}
fn && /^\.endfn/{ if (!sinit) { print buf; for(i=0;i<n;i++) print lines[i]; print "--" } fn=0; sinit=0; next}
fn { if ($0 ~ /__ct__5ColorFUcUcUcUc/) sinit=1; lines[n++]=$0; next }
/^\.obj/{p=1} p && !/^#/ && !/^$/ {print}' | grep -v "^stwu r1, -0x10(r1)$\|^mflr r0$\|^stw r0, 0x14(r1)$\|^lwz r0, 0x14(r1)$\|^mtlr r0$\|^addi r1, r1, 0x10$\|^#\|^$\|^\.balign"
