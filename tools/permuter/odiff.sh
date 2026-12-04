#!/bin/bash
# odiff.sh a.o b.o: instruction-level diff of two objects (symbol names masked).
# Use it to check harness fidelity: base.o vs target.o must show exactly the real near-miss.
ROOT="${HOMELAND_ROOT:-$(git rev-parse --show-toplevel)}"
OD="$ROOT/build/binutils/powerpc-eabi-objdump -d -EB -mpowerpc -M broadway"
diff <($OD "$1" | grep -P "^\s+[0-9a-f]+:" | cut -f3- | sed "s/<.*>//") <($OD "$2" | grep -P "^\s+[0-9a-f]+:" | cut -f3- | sed "s/<.*>//")
