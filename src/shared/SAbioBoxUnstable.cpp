// SAbioBoxUnstable (server and alone): a box of a kind from the box table
// (0x4A bytes each). It vanishes (message 0x270) after 840 frames or once
// its uses are spent, and is removed at 900. Opening it rolls one of its
// kind's weighted rewards (WorldStateQuery13C); an item that did not fit
// the opener's bag is kept for their next try. Placeholder names.
#ifdef MODULE_ALONE
#define lbl_4_rodata_17A58 lbl_2_rodata_50650 // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "types.h"
#include "game/SCreature.h"
#include "game/HostMsg.h"
#include "game/Random.h"

#ifdef MODULE_SERVER
#define sBoxTable lbl_4_rodata_17A58
#else
#define sBoxTable lbl_2_rodata_50650
#endif


extern "C" bool AbioBoxGiveItem(SAbioBox* box, SCreature* by, int item); // gives an item (SAbioBox.cpp)
u8 WorldStateQuery13C(void* obj, void* by, int kind, u16 a, s16 b);
extern "C" s16 RandomRangeS16(Random* r, s16 lo, s16 hi); // lo..hi (main.dol)

// One reward: taken when the roll is under mUpTo.
struct BoxReward {
    /* 0x0 */ s16 mUpTo;
    /* 0x2 */ u8 mKind;
    /* 0x4 */ u16 mValue;
    /* 0x6 */ s16 mArg;
};

// A kind's entry.
struct BoxKind {
    /* 0x00 */ u8 mOpenKind;
    /* 0x01 */ u8 mUsesLo;
    /* 0x02 */ u8 mUsesHi;
    /* 0x03 */ u8 mRewardCount;
    /* 0x04 */ s16 mOpenLo;
    /* 0x06 */ s16 mOpenHi;
    /* 0x08 */ s16 mTotal; // the rolls go from 0 to this
    /* 0x0A */ BoxReward mRewards[8];
};

extern const BoxKind sBoxTable[];


SAbioBoxUnstable::SAbioBoxUnstable(int a, int kind) : SAbioBox(a) {
    mPending = 0;
    mAge = 0;
    m16A = 1;
    SetKind(kind);
}

void SAbioBoxUnstable::SetKind(int kind) {
    mBoxKind = kind;
    BoxKind k = sBoxTable[kind];
    mState = RandomRangeU8(&lbl_801ACAA4, k.mUsesLo, k.mUsesHi);
    if (mState) {
        m44 = 0xFF;
    }
    Configure(k.mOpenKind, k.mOpenLo, k.mOpenHi);
}

// A frame: it vanishes at 840 frames and goes at 900.
void SAbioBoxUnstable::V94() {
    s16 age = mAge;
    mAge = age + mZone->mFrames;
    if (age < 840 && mAge >= 840) {
        Vanish();
    } else if (mAge >= 900) {
        EndHpZero();
    }
    SAbio::V94();
}

void SAbioBoxUnstable::OnAsk(SCreature* asker) {
    if (mAge < 840) {
        SAbioBox::OnAsk(asker);
    }
}

void SAbioBoxUnstable::Vanish() {
    mAge = 840;
    mZone->Touch();
    u16 id = mId;
    if (BeginHostMsg(0x270)) {
        HostWriteU16(id);
        EndHostMsg();
    }
    unk4B[0] = 1;
    mFlags22 |= 1;
}

// Opened: rolls a reward, or gives the item it is still holding.
void SAbioBoxUnstable::OnOpen(SCreature* by) {
    if (mPending == 0) {
        const BoxKind* k = &sBoxTable[mBoxKind];
        s16 roll = RandomRangeS16(&lbl_801ACAA4, 0, k->mTotal);
        for (int i = 0; i < k->mRewardCount; i++) {
            if (roll < k->mRewards[i].mUpTo) {
                WorldStateQuery13C(this, by, k->mRewards[i].mKind, k->mRewards[i].mValue, k->mRewards[i].mArg);
                return;
            }
        }
    } else {
        AbioBoxGiveItem(this, by, mPending);
    }
}

void SAbioBoxUnstable::OnItem(SCreature* by, int item, int result) {
    switch (result) {
    case 0:
    case 2:
        mPending = 0;
        Use();
        break;
    default:
        mPending = item;
        break;
    }
}

void SAbioBoxUnstable::OnSpawn(SCreature* by, SCreature* spawned) {
    mState = 1;
    Use();
}

void SAbioBoxUnstable::OnScore(SCreature* by, u16 score) {
    Use();
}

void SAbioBoxUnstable::OnPhenomenon(SCreature* by, int code, u8 done) {
    if (done) {
        Use();
    }
}

// One use spent: it vanishes after the last.
void SAbioBoxUnstable::Use() {
    if (--mState == 0) {
        m44 = 2;
        Vanish();
    }
}
