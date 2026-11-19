#ifndef GAME_SCREATURE_H
#define GAME_SCREATURE_H

#include "game/CCreature.h"

#ifndef HANG
#define HANG() while (true) {}
#endif

class SCreature;

// A host creature's life state (SCreature+0x258; AliveStateSCreature*.cpp).
// Placeholder.
class AliveStateSCreature {
public:
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual int GetId(); // slot 0x14: 2 = dead (placeholder)
};

// The parameter block of a host creature (SCreature+0x16C). Parameter
// indices 13-15 are STR, AGI and INT. Placeholder names.
struct SCreatureParams {
    int AddTemporary(int param, s16 time, int amount); // fn_2_CB82C: nonzero on failure

    s8& Param(int i) {
        if (i < 13 || i > 15) {
            HANG();
        }
        return mParams[i - 13];
    }

    /* 0x00 */ u8 unk0[0x22];
    /* 0x22 */ s8 mParams[3]; // STR, AGI, INT
};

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
    u8 IsUndead();            // alone fn_2_2088C: healing hurts it (placeholder)

    // Host (SCreature.cpp); placeholders.
    void RestoreHp(SCreature* by, s16 power); // fn_2_A8828: heals to full
    int Damage(SCreature* by, s16 amount, s16 power, u8* result, u8 show); // fn_2_AB454
    void Revive(int a, s16 power);            // fn_2_ABC7C

    int AliveStateId() { return mAliveState ? mAliveState->GetId() : 0; }

    /* 0x000 */ u16 mId; // network object ID
    /* 0x002 */ u16 unk2;
    /* 0x004 */ u16 mType;
    /* 0x006 */ u8 unk6[8];
    /* 0x00E */ s16 mHp;
    /* 0x010 */ u8 unk10[0xA];
    /* 0x01A */ s16 mPower;
    /* 0x01C */ u8 unk1C[6];
    /* 0x022 */ u8 mFlags22; // 0x80: cannot be revived (placeholder)
    /* 0x023 */ u8 unk23[0x26];
    /* 0x049 */ s8 mActive49;
    /* 0x04A */ u8 unk4A[0x16C - 0x4A];
    /* 0x16C */ SCreatureParams mParams;
    /* 0x191 */ u8 unk191[0x258 - 0x191];
    /* 0x258 */ AliveStateSCreature* mAliveState;
};

#endif
