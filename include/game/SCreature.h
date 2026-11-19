#ifndef GAME_SCREATURE_H
#define GAME_SCREATURE_H

#include "game/CCreature.h"

#ifndef HANG
#define HANG() while (true) {}
#endif

class SCreature;
class SAccountPlayer;

// A host creature's life state (SCreature+0x258; AliveStateSCreature*.cpp).
// Placeholder.
class AliveStateSCreature {
public:
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual int GetId(); // slot 0x14: 2 = dead (placeholder)
};

// A host creature's conditions and parameter block (SCreature+0x16C;
// SCondition.cpp). Parameter indices 13-15 are STR, AGI and INT.
// Placeholder names.
struct SCondition {
    int AddTemporary(int param, s16 time, int amount); // fn_2_CB82C: nonzero on failure
    void SetField(u8 kind, u8 a, u8 b);               // fn_2_CBE60

    s8& Param(int i) {
        if (i < 13 || i > 15) {
            HANG();
        }
        return mParams[i - 13];
    }

    /* 0x00 */ u8 unk0[0x22];
    /* 0x22 */ s8 mParams[3]; // STR, AGI, INT
    /* 0x25 */ u8 unk25[0x52 - 0x25];
    /* 0x52 */ u8 mField; // placeholder
    /* 0x53 */ u8 unk53[0x60 - 0x53];
};

// The zone a host creature is in (SZone.cpp). Placeholder names.
class SZone {
public:
    void GetWarpPos(u16 model, Vec2* out); // fn_2_10335C
    SCreature* Find(u16 id);               // fn_2_103EFC
};

// Movement helpers (MoveAlgorithm.cpp). Placeholder names.
class MoveAlgorithm {
public:
    static void Call(SCreature* caller, SCreature* called, s8 near, f32 range); // fn_2_E1548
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
    void SetDevilVeil(u8 on, s16 time);       // fn_2_B013C
    void Heal(s16 amount, SCreature* by, s16 power); // fn_2_A8754
    // (Creature base)
    void AddPower(int amount); // alone fn_2_1E344 (placeholder)

    int AliveStateId() { return mAliveState ? mAliveState->GetId() : 0; }

    /* 0x000 */ u16 mId; // network object ID
    /* 0x002 */ u16 unk2;
    /* 0x004 */ u16 mType;
    /* 0x006 */ u8 unk6[8];
    /* 0x00E */ s16 mHp;
    /* 0x010 */ u8 unk10[5];
    /* 0x015 */ u8 mBaseParams[3]; // STR, AGI, INT (placeholder)
    /* 0x018 */ u8 unk18[2];
    /* 0x01A */ s16 mPower;
    /* 0x01C */ u8 unk1C[6];
    /* 0x022 */ u8 mFlags22; // 0x80: cannot be revived (placeholder)
    /* 0x023 */ u8 mFlags23; // 0x10: facing locked
    /* 0x024 */ u8 unk24[4];
    /* 0x028 */ Vec2 mPos;
    /* 0x030 */ u8 unk30[0x19];
    /* 0x049 */ s8 mActive49;
    /* 0x04A */ u8 unk4A[0x50 - 0x4A];
    /* 0x050 */ f32 mFacing;
    /* 0x054 */ // vtable (Creature's; placeholder names)
    virtual ~SCreature();
    virtual void V0C();
    virtual const char* GetName();          // slot 0x10
    virtual u8 IsFriendOf(SCreature* other); // slot 0x14
    virtual void SetHp(int hp);              // slot 0x18
    /* 0x058 */ u8 unk58[0x110 - 0x58];
    /* 0x110 */ SZone* mZone;
    /* 0x114 */ u8 unk114[0x16C - 0x114];
    /* 0x16C */ SCondition mParams;
    /* 0x1CC */ u8 unk1CC[0x258 - 0x1CC];
    /* 0x258 */ AliveStateSCreature* mAliveState;
    /* 0x25C */ u8 unk25C[0x458 - 0x25C];
    /* 0x458 */ s16 mNoWarp; // > 0: cannot warp (placeholder)
};

// Checks that a creature is an account player (type 0x8011; SAccountPlayer.cpp).
SAccountPlayer* ToAccountPlayer(SCreature* creature); // fn_2_C388C
// Summons a sub-player for an account player (unk_0C8F48.cpp). Placeholder.
void* SummonSubPlayer(int kind, SAccountPlayer* owner); // fn_2_C9728

#endif
