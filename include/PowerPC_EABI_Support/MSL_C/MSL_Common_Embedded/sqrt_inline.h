#ifndef _MSL_SQRT_INLINE_H
#define _MSL_SQRT_INLINE_H

// Inline double sqrt (4 Newton steps on frsqrte), as inlined into this build's
// e_acos, e_asin and e_pow. From naari3/mkgp2-decomp include/MSL_C/sqrt_inline.h
// (CC0), adapted to the pikmin2-style math.h.

#include "math.h"

extern inline double sqrt(double x)
{
	if (x > 0.0) {
		double guess = __frsqrte(x);
		guess        = .5 * guess * (3.0 - guess * guess * x);
		guess        = .5 * guess * (3.0 - guess * guess * x);
		guess        = .5 * guess * (3.0 - guess * guess * x);
		guess        = .5 * guess * (3.0 - guess * guess * x);
		return x * guess;
	} else if (x == 0) {
		return 0;
	} else if (x) {
		return NAN;
	}
	return (*(f32*)__float_huge);
}

#endif
