#ifndef GAME_COMMON_H
#define GAME_COMMON_H

#include "types.h"

// RGBA8 color. The constructor is out-of-line (fn_80007CF4).
struct ColorBytes {
    u8 r, g, b, a;
};
struct Color : ColorBytes {
    Color() {}
    Color(u8 r, u8 g, u8 b, u8 a);
};

struct Vec2 {
    f32 x, y;
    Vec2() {}
    Vec2(f32 x, f32 y) : x(x), y(y) {}
    Vec2(const Vec2& o) : x(o.x), y(o.y) {}
};

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
};

// Every game TU in main.dol has its own copy of these (one __sinit per TU),
// so they are file-static constants defined in a widely included header.
// Address order in .sbss is the reverse of declaration order.
static const Color COLOR_WHITE(255, 255, 255, 255);
static const Color COLOR_BLACK(0, 0, 0, 255);
static const Color COLOR_RED(255, 0, 0, 255);
static const Color COLOR_CLEAR(0, 0, 0, 0);
static const Color COLOR_DARK_RED(200, 64, 64, 255);
static const Color COLOR_SHADOW(0, 0, 0, 128);
static Vec2 VEC2_ZERO(0.0f, 0.0f);
static const Vec3 VEC3_ZERO(0.0f, 0.0f, 0.0f);

#endif
