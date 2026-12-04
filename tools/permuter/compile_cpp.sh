#!/bin/bash
# usage: compile_cpp.sh input.c -o output.o  (copy or symlink as compile.sh into a permuter case dir)
# Compiles the C input as C++ inside extern "C" so the permuter's C source gets
# C++ codegen. If prelude.hpp sits next to this script's copy, it is prepended
# (C++ classes for virtual calls). In the C source, write a virtual call as
#   V_<Class>_<method>(obj, args...)   ->   ((Class*)(obj))->method(args...)
#   V_<Class>_<method>(obj)            ->   ((Class*)(obj))->method()
# and declare it as a C function (`int V_Class_method(void*, ...);`); lines that
# declare V_ functions are dropped, and so are declarations of P_<name>
# functions (define those in prelude.hpp, e.g. the real inline helpers). CFLAGS_EXTRA adds compiler flags (e.g. a pragma).
INPUT="$(realpath "$1")"
OUTPUT="$(realpath -m "$3")"
DIR="$(cd "$(dirname "$0")" && pwd)"
ROOT="${HOMELAND_ROOT:-$(git -C "$DIR" rev-parse --show-toplevel)}"
TMP="$(mktemp --suffix=.cpp)"
{
[ -f "$DIR/prelude.hpp" ] && cat "$DIR/prelude.hpp"
echo 'extern "C" {'
sed -E '/^\s*(extern )?[A-Za-z_][A-Za-z0-9_]*[ *]+(V_[A-Za-z0-9]+_[A-Za-z0-9]+|P_[A-Za-z0-9_]+)\s*\(.*\);\s*$/d' "$INPUT" |
  sed -E 's/\bV_([A-Za-z0-9]+)_([A-Za-z0-9]+)\(([^,()]+)\)/((\1*)(\3))->\2()/g; s/\bV_([A-Za-z0-9]+)_([A-Za-z0-9]+)\(([^,()]+), */((\1*)(\3))->\2(/g'
echo '}'
} > "$TMP"
cd "$ROOT"
build/tools/wibo build/compilers/GC/2.6/mwcceppc.exe -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,s -inline on -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI on -fp_contract off -str reuse -sdata 0 -sdata2 0 $CFLAGS_EXTRA -lang=c++ -c "$TMP" -o "$OUTPUT"
R=$?
[ -n "$KEEP" ] && cp "$TMP" "$KEEP"
rm -f "$TMP"
exit $R
