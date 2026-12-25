// main.dol 0x800091C0-0x80009558: a point on a Catmull-Rom spline through
// four control points. Names are guesses.
//
// The points are copied to locals before any arithmetic: the original loads them
// first (86% with the parameters used directly). b has to come before c.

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

extern "C" void CatmullRomPoint(const SplineVec& p0, const SplineVec& p1, const SplineVec& p2, const SplineVec& p3,
                            SplineVec* out, f32 t) {
    SplineVec a = p0;
    SplineVec b = p1;
    SplineVec c = p2;
    SplineVec d = p3;
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    SplineVec m1 = (b - a + c - b) * 0.5f;
    SplineVec m2 = (c - b + d - c) * 0.5f;
    *out = b * (1.0f + (2.0f * t3 - 3.0f * t2)) + m1 * (t + (t3 - 2.0f * t2)) + m2 * (t3 - t2) +
           c * (-2.0f * t3 + 3.0f * t2);
}
