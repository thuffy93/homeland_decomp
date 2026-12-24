// main.dol 0x800091C0-0x80009558: a point on a Catmull-Rom spline through
// four control points. Names are guesses.
//
// NONMATCHING (86%): same instructions, stack slots and dataflow as the
// original; only the FPU scheduling and register numbers differ. The slots
// fix the statement order: m1's temporaries sit above m2's (the first
// statement gets the highest block), and the sum's at the bottom. Inlining
// h00 and h10 into the sum while naming h11 and h01 took it from 69% to 86%;
// every order of these declarations was scored (none better). In ours the x
// component of m1/m2 is scheduled last, in the original z: the constructor's
// parameter and assignment order shift which component goes late but none of
// the 36 orders reproduces the original (and none scores higher). Tried
// without gain: r.x = ... member assignment in the operators (copies),
// compound-assignment operators, free operator functions (temporaries stop
// being stored), operands by value, scheduling/optimisation pragmas, and
// GC/1.3.2-2.7 (identical code).
// Comparing value by value (every instruction as the expression it computes, registers
// ignored) shows the code after the 2.0 load is already the original's, in the same order; only
// the m1/m2 part is scheduled differently. There the original computes x and y first and
// z late, but stores x, y, z. Assigning z first in the constructor (z, x, y) gives the
// late z and the nearest order, but then z is also stored first and the score drops. Tried
// in that measure without a match, for all 36 constructor orders: the tangent or the whole
// sum as an inline, operator/ by 2, 0.5f * v, constructor parameters by reference,
// a Vec2 or Vec3 base class, the arithmetic inside the constructor, parameters by value.

struct SplineVec {
    f32 x, y, z;

    SplineVec() {}
    SplineVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}

    SplineVec operator+(const SplineVec& o) const {
        return SplineVec(x + o.x, y + o.y, z + o.z);
    }
    SplineVec operator-(const SplineVec& o) const {
        return SplineVec(x - o.x, y - o.y, z - o.z);
    }
    SplineVec operator*(f32 s) const {
        return SplineVec(x * s, y * s, z * s);
    }
};

extern "C" void fn_800091C0(const SplineVec& p0, const SplineVec& p1, const SplineVec& p2, const SplineVec& p3,
                            SplineVec* out, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    SplineVec m1 = (p1 - p0 + p2 - p1) * 0.5f;
    SplineVec m2 = (p2 - p1 + p3 - p2) * 0.5f;
    f32 h11 = t3 - t2;
    f32 h01 = -2.0f * t3 + 3.0f * t2;
    *out = p1 * (1.0f + (2.0f * t3 - 3.0f * t2)) + m1 * (t + (t3 - 2.0f * t2)) + m2 * h11 + p2 * h01;
}
