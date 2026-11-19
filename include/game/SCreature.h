#ifndef GAME_SCREATURE_H
#define GAME_SCREATURE_H

#include "game/CCreature.h"

#ifndef HANG
#define HANG() while (true) {}
#endif

class SCreature;
class SAccountPlayer;
class Phenomenon;
struct PhenomenonResult;

class ActionStateSCreature;
class AliveStateSCreature;

// Runs one kind of a host creature's states (SCreature+0x244: action,
// +0x258: life). New states are built in whichever of the two buffers the
// current state is not using. The vtable pointer is at +0x10. Placeholder
// names.
template <class S>
struct SStateMachine {
    /* 0x00 */ S* mCurrent;
    /* 0x04 */ SCreature* mOwner;
    /* 0x08 */ u8* mBufA;
    /* 0x0C */ u8* mBufB;
    /* 0x10 */ // vtable
    virtual S* Current(); // slot 0x08

    // The buffer not in use (size: at most the buffers' size).
    u8* FreeBuffer(u32 size) {
        if (size > (u32)(mBufB - mBufA)) {
            HANG();
        }
        if (mCurrent != (S*)mBufA) {
            return mBufA;
        }
        return mBufB;
    }
};

// A host creature's life state (SCreature+0x258; AliveStateSCreature*.cpp).
// Placeholder.
class AliveStateSCreature {
public:
    // Built in the owner's free life-state buffer (unk_0DA074.cpp).
    static void* operator new(u32 size, SCreature* owner);
    // The current state, which must have the given ID.
    static AliveStateSCreature* Expect(SStateMachine<AliveStateSCreature>* machine, int id);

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
    int IsSealed(s16 kind);                           // fn_2_CBC3C (placeholder)
    u16 Seal(u16 letters);                            // fn_2_10F30 (unk_010E38.cpp; placeholder)

    s8& Param(int i) {
        if (i < 13 || i > 15) {
            HANG();
        }
        return mParams[i - 13];
    }

    /* 0x00 */ u8 mStatus[0x22]; // condition states (placeholder)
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

#ifdef MODULE_SERVER
    /* 0x000 */ u8 unk0[0x518];
#else
    /* 0x000 */ u8 unk0[0x4D8];
#endif
    /* 0x4D8 / 0x518 */ int mFrames; // frames this tick (placeholder)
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
class SCreature {
public:
    CCreature* Base() { return (CCreature*)this; }

    // The Creature-base methods (SetPower, AddPower, IsUndead, ...) are
    // CCreature's; call them through Base().

    // Host (SCreature.cpp); placeholders.
    void RestoreHp(SCreature* by, s16 power); // fn_2_A8828: heals to full
    int Damage(SCreature* by, s16 amount, s16 power, u8* result, u8 show); // fn_2_AB454
    void Revive(int a, s16 power);            // fn_2_ABC7C
    void SetDevilVeil(u8 on, s16 time);       // fn_2_B013C
    void Heal(s16 amount, SCreature* by, s16 power); // fn_2_A8754
    void Halt(int a, int b);                  // fn_2_A90B0
    void Kill(SCreature* by, s16 power);      // fn_2_AB4FC
    // Applies p to this creature (sets its target and source).
    void Receive(Phenomenon* p, PhenomenonResult* out, SCreature* by); // fn_2_ABF94
    void AddExp(int exp);                     // fn_2_AF870
    f32 GetResistRate(int kind);              // fn_2_A8900 (placeholder)

    int AliveStateId() { return mAliveStates.mCurrent ? mAliveStates.mCurrent->GetId() : 0; }

    /* 0x000 */ u16 mId; // network object ID
    /* 0x002 */ u16 unk2;
    /* 0x004 */ u16 mType;
    /* 0x006 */ u8 unk6[8];
    /* 0x00E */ s16 mHp;
    /* 0x010 */ int mExp;
    /* 0x014 */ u8 unk14;
    /* 0x015 */ u8 mBaseParams[3]; // STR, AGI, INT (placeholder)
    /* 0x018 */ u8 unk18[2];
    /* 0x01A */ s16 mPower;
    /* 0x01C */ u32 mResistFlags; // element guards (placeholder)
    /* 0x020 */ u8 unk20[2];
    /* 0x022 */ u8 mFlags22; // 0x80: cannot be revived (placeholder)
    /* 0x023 */ u8 mFlags23; // 0x10: facing locked
    /* 0x024 */ u8 unk24[4];
    /* 0x028 */ Vec2 mPos;
    /* 0x030 */ u8 unk30[0x10];
    /* 0x040 */ u8 mState40; // 1: invulnerable? (placeholder)
    /* 0x041 */ u8 unk41[8];
    /* 0x049 */ s8 mActive49;
    /* 0x04A */ s8 unk4A;
    /* 0x04B */ u8 unk4B[0x50 - 0x4B];
    /* 0x050 */ f32 mFacing;
    /* 0x054 */ // vtable (Creature's; placeholder names)
    virtual ~SCreature();
    virtual void V0C();
    virtual const char* GetName();          // slot 0x10
    virtual u8 IsFriendOf(SCreature* other); // slot 0x14
    virtual void SetHp(int hp);              // slot 0x18
    virtual int GetHitBonus();   // slot 0x1C (placeholder)
    virtual int GetEvadeBonus(); // slot 0x20 (placeholder)
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual CreatureWeapon* GetWeapon(); // slot 0x44
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual u8 V74(); // slot 0x74
    virtual u8 V78(); // slot 0x78
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void VE4();
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void Escape(); // slot 0xFC (placeholder)
    /* 0x058 */ u8 unk58[0x110 - 0x58];
    /* 0x110 */ SZone* mZone;
    /* 0x114 */ u8 unk114[0x16C - 0x114];
    /* 0x16C */ SCondition mParams;
    /* 0x1CC */ u8 unk1CC[0x244 - 0x1CC];
    /* 0x244 */ SStateMachine<ActionStateSCreature> mActionStates;
    /* 0x258 */ SStateMachine<AliveStateSCreature> mAliveStates;
    /* 0x26C */ u8 unk26C[0x458 - 0x26C];
    /* 0x458 */ s16 mNoWarp; // > 0: cannot warp (placeholder)
};

// A fellow (SFellow.cpp). Placeholder.
class SFellow {
public:
    /* 0x000 */ u8 unk0[0x500];
    /* 0x500 */ u32 mOwner; // placeholder
};
SFellow* FellowOf(SCreature* creature); // fn_2_C4B88 (SFellow.cpp; placeholder)

// An account player's money (SAccountPlayer.cpp). Placeholder names.
class SAccountPlayer : public SCreature {
public:
    void AddMoney(int amount, int a); // fn_2_BF2E0
    int GetMoney();                   // fn_2_BF238
};

inline SAccountPlayer* AsAccountPlayer(SCreature* c) {
    return c->mType == 0x8011 ? (SAccountPlayer*)c : 0;
}

// Checks that a creature is an account player (type 0x8011; SAccountPlayer.cpp).
SAccountPlayer* ToAccountPlayer(SCreature* creature); // fn_2_C388C
// Summons a sub-player for an account player (unk_0C8F48.cpp). Placeholder.
void* SummonSubPlayer(int kind, SAccountPlayer* owner); // fn_2_C9728

#endif
