// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

class STechniqueSpellAbsorbPow : public STechnique {
public:
    STechniqueSpellAbsorbPow(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    int Rate(SCreature* owner, bool flag);

    /* 0x10 */ u8 mCount; // targets counted by V20 while rating
};

STechniqueSpellAbsorbPow::STechniqueSpellAbsorbPow(TechniqueParam& param) : STechnique(param) {}

void STechniqueSpellAbsorbPow::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x89, owner->unk2);
}

Phenomenon* MakeAbsorbPow(SCreature* owner, SCreature* target, int id, int middle);

void STechniqueSpellAbsorbPow::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakeAbsorbPow(owner, target, mId, 2);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}

static inline int SpellAmount(int base, int mind, int scale, int range, u8 middle) {
    int value = base + mind * scale / 0xFF + RandomRangeOrMiddle(&lbl_801ACAA4, -range, range, middle);
    return value & ~(value >> 31);
}

Phenomenon* MakeAbsorbPow(SCreature* owner, SCreature* target, int id, int middle) {
    return new PhenomenonAbsorbPow(SpellAmount(0x20, (u8)owner->Base()->GetMind(), 0x40, 0x10, middle ? 1 : 0));
}

int STechniqueSpellAbsorbPow::Rate(SCreature* owner, bool flag) {
    mCount = 0;
    int rate = RateImpl(owner, flag);
    if (mCount == 0) {
        return 0;
    }
    return rate / mCount;
}

int STechniqueSpellAbsorbPow::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakeAbsorbPow(owner, target, mId, flag ? 1 : 0);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    mCount++;
    return result;
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateSpellAbsorbPow(SCreature* owner, int id, SCreature* target, bool flag) {
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    if (target) {
        param.mTarget = target->mId;
    } else {
        param.mTarget = 0xFFFF;
    }
    STechniqueSpellAbsorbPow technique(param);
    return technique.Rate(owner, flag);
}
