#ifndef GAME_CCREATURE_H
#define GAME_CCREATURE_H

#include "types.h"

// Facing angle from one point toward another (main.dol, atan2-based).
extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);

class CCreature;

// Moves a creature to a point (creature+0x88); the 0x188 move message
// drives it too. Placeholder names.
class CreatureMover {
public:
    void Start(CCreature* creature, const Vec2* to, const f32* angle, int a, int b, int c, f32 speed);
};

// A creature on the client (CCreature.cpp): players, monsters, citizens,
// objects. Only the fields used so far; it has a vtable at +0x54 that is not
// declared yet.
class CCreature {
public:
    void SetModelFlag(u8 value); // byte in the object at +0x300 (fn_3_206A8)

    /* 0x000 */ u16 mId;   // network object ID
    /* 0x002 */ u8 unk2[2];
    /* 0x004 */ u16 mType; // e.g. 0x4011 for the local player kind
    /* 0x006 */ u8 unk6[0x22];
    /* 0x028 */ Vec2 mPos;
    /* 0x030 */ u8 unk30[0x58];
    /* 0x088 */ CreatureMover mMover;
    /* 0x089 */ u8 unk89[0x19];
    /* 0x0A2 */ s8 mMoving; // non-zero while the mover runs
    /* 0x0A3 */ u8 unkA3[0x25D];
    /* 0x300 */ void* mModel;
};

#endif
