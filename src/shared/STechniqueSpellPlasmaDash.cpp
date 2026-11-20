// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: Execute (90%): the original reloads the party index for the
// bounds check in the loop body; ours reuses the condition's load.
#include "game/STechnique.h"
#include "game/StateCC.h"

// An account player's party: a 4-slot ring of members (SAccountPlayer
// +0x504). Placeholder names.
struct PartyRing {
    /* 0x00 */ SCreature* mItems[4];
    /* 0x10 */ u32 mHead;
    /* 0x14 */ int mCount;

    SCreature* At(int i) {
        if (i >= mCount) {
            HANG();
        }
        u32 j = mHead + i;
        if (j >= 4) {
            j -= 4;
        }
        return mItems[j];
    }
};

struct PartyIter {
    PartyIter(PartyRing* ring) : mRing(ring), mIndex(0) {}
    bool Valid() { return mIndex < mRing->mCount; }
    SCreature* Get() { return mRing->At(mIndex); }
    void Next() {
        if (mIndex < mRing->mCount) {
            mIndex++;
        }
    }

    // A destructor keeps the iterator in memory, as in the original.
    ~PartyIter() {}

    PartyRing* mRing;
    int mIndex;
};


static inline PartyRing* Party(SAccountPlayer* p) {
    return (PartyRing*)((u8*)p + 0x504);
}

// Dashes the owner and its party in a direction.
class STechniqueSpellPlasmaDash : public STechnique {
public:
    STechniqueSpellPlasmaDash(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ f32 mAngle;
};

STechniqueSpellPlasmaDash::STechniqueSpellPlasmaDash(TechniqueParam& param) : STechnique(param) {
    mAngle = NormalizeAngle(param.mAngle);
}

void STechniqueSpellPlasmaDash::Execute(SCreature* owner, s16* time) {
    if ((u32)(gTechniqueClass[mKind].mFlags & 3) != 1) {
        HANG();
    }
    if (mTarget != owner->mId) {
        HANG();
    }
    TechniqueMsg msg;
    ApplyTo(owner, owner, &msg);
    SAccountPlayer* player = AsAccountPlayer(owner);
    if (player) {
        for (PartyIter it(Party(player)); it.Valid(); it.Next()) {
            ApplyTo(owner, it.Get(), &msg);
        }
    }
    Send(owner, &msg);
    *time = VariantB(0x82, owner->unk2);
}

void STechniqueSpellPlasmaDash::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    PhenomenonPlasmaDash phenomenon(mAngle, 150.0f);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &phenomenon, &result);
    msg->Add(&result);
}
