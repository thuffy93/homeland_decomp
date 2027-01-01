// Packed ground positions (alone PackedPos144FFC, server PackedPos144FFC). A position
// is one word: x in bits 15-29 and z in bits 0-14, each a signed 15-bit
// count of 1/8 units. Also moving, facing, distance and blending between
// packed positions, and angle snapping. Names are placeholders.
#include "types.h"
#include "game/common.h"

f32 NormalizeAngle(f32 a);
bool IsAngleNear(f32 a, f32 b, f32 tolerance);

extern "C" {
double floor(double x);
f32 Vec2Distance(const Vec2* a, const Vec2* b);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);
}

u32 PackCoord(f32 v) {
    return (int)(8.0f * v) & 0x7FFF;
}

f32 UnpackCoord(u32 v) {
    int n = v & 0x3FFF;
    if (v & 0x4000) {
        n -= 0x4000;
    }
    return n / 8.0f;
}

u32 PackPos(f32 x, f32 z) {
    return (PackCoord(x) << 15) | PackCoord(z);
}

f32 PosX(u32 pos) {
    return UnpackCoord((pos >> 15) & 0x7FFF);
}

f32 PosZ(u32 pos) {
    return UnpackCoord(pos & 0x7FFF);
}

u32 SetPosX(u32 pos, f32 x) {
    return (pos & 0x7FFF) | (PackCoord(x) << 15);
}

u32 SetPosZ(u32 pos, f32 z) {
    return (pos & 0x3FFF8000) | PackCoord(z);
}

static inline Vec2 PosVec(u32 pos) {
    return Vec2(PosX(pos), PosZ(pos));
}

u32 MovePos(u32 pos, f32 angle, f32 distance) {
    Vec2 v = PosVec(pos);
    f32 a = NormalizeAngle(angle);
    StepAlongAnglePtr(&v, &a, distance);
    return PackPos(v.x, v.y);
}

f32 PosAngle(u32 from, u32 to) {
    f32 angle;
    Vec2 a = PosVec(from);
    Vec2 b = PosVec(to);
    fn_800087E0(&angle, &a, &b);
    return angle;
}

f32 PosDistance(u32 a, u32 b) {
    Vec2 va = PosVec(a);
    Vec2 vb = PosVec(b);
    return Vec2Distance(&va, &vb);
}

u32 BlendPos(u32 a, u32 b, f32 t) {
    f32 ax = PosX(a);
    f32 az = PosZ(a);
    f32 bx = PosX(b);
    f32 bz = PosZ(b);
    return PackPos(ax + t * (bx - ax), az + t * (bz - az));
}

u32 MovePosToward(u32 from, u32 to, f32 distance) {
    return MovePos(from, PosAngle(from, to), distance);
}

f32 SnapAngle(f32 angle) {
    f32 a = NormalizeAngle(0.7853982f + angle);
    return 1.5707964f * (f32)floor(a / 1.5707964f);
}

int AngleNear(f32 a, f32 b) {
    return IsAngleNear(NormalizeAngle(a), b, 0.017453292f);
}
