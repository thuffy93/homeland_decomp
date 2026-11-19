#ifndef GAME_SCREATURE_H
#define GAME_SCREATURE_H

#include "game/CCreature.h"

#ifndef HANG
#define HANG() while (true) {}
#endif

// A creature on the host (alone and server; SCreature.cpp). It shares the
// "Creature" base (fields up to 0x54, vtable at +0x54, the stat getters in
// Creature_2) with the client's CCreature, which is how that base is named
// in this project, so Base() gives the CCreature view for those calls.
// Host fields past the base are placeholders found by the Phenomenon/StateS
// classes.
// TODO: the methods marked "(Creature base)" live in the shared Creature
// code (alone 0x1D000-0x21000) and belong on CCreature (CCreature.h).
class SCreature {
public:
    CCreature* Base() { return (CCreature*)this; }

    // (Creature base)
    void SetPower(int power); // alone fn_2_1E254 (placeholder)
    u8 IsHpFull();            // alone fn_2_2088C (placeholder)

    /* 0x000 */ u16 mId; // network object ID
    /* 0x002 */ u16 unk2;
    /* 0x004 */ u16 mType;
    /* 0x006 */ u8 unk6[8];
    /* 0x00E */ s16 mHp;
    /* 0x010 */ u8 unk10[0xA];
    /* 0x01A */ s16 mPower;
    /* 0x01C */ u8 unk1C[6];
    /* 0x022 */ u8 mFlags22;
    /* 0x023 */ u8 unk23[0x26];
    /* 0x049 */ s8 mActive49;
};

#endif
