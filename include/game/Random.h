#ifndef GAME_RANDOM_H
#define GAME_RANDOM_H

#include "types.h"

// The game's random number generator (main.dol random.cpp).
struct Random {
    u32 s1;
    u32 s2;
    u32 s3;
};

extern "C" {
extern Random lbl_801ACAA4; // the game's generator
bool RandomPercent(Random* r, int percent);   // true with the given chance
bool RandomChanceF32(Random* r, f32 chance);    // true with the given chance (0-1)
s8 RandomRangeS8(Random* r, s8 lo, s8 hi);     // lo..hi
int fn_8001A938(Random* r, int lo, int hi); // lo..hi
u8 RandomRangeU8(Random* r, u8 lo, u8 hi);    // lo..hi
u16 RandomRangeU16(Random* r, u16 lo, u16 hi);  // lo..hi
u32 RandomRangeU32(Random* r, u32 lo, u32 hi); // lo..hi
int RandomRangeOrMiddle(Random* r, int lo, int hi, u8 middle); // lo..hi (middle: placeholder)
f32 RandomSpreadOrZero(Random* r, bool zero, f32 range); // a spread in -range..range (0 if zero)
f32 RandomRangeF32(Random* r, f32 lo, f32 hi); // lo..hi
}

#endif
