#ifndef GAME_ANGLE_H
#define GAME_ANGLE_H

#include "types.h"

// An angle in radians (main.dol angle.cpp; that file and a few others still
// declare their own copy). Names are guesses.
struct Angle {
    f32 value;
    bool Clamp(f32 lo, f32 hi);
    Angle& operator+=(f32 d);
    Angle& operator-=(f32 d);
    f32 Distance(const Angle& other) const;  // how far apart
    f32 Direction(const Angle& other) const; // which way to turn to other
};

#endif
