// Small float helpers (alone FloatMath1470F0, server FloatMath1470F0). Names are
// placeholders.
#include "types.h"

void FloatMathNop() {}

f32 AddOneAndAHalf(int x) {
    return 1.5f + x;
}

int ScaleInt(int x, f32 scale) {
    return x * scale;
}
