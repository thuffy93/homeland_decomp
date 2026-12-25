// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Revives the target.
class STechniqueSpellRevival : public STechnique {
public:
    STechniqueSpellRevival(TechniqueParam& param);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
};

Phenomenon* MakeRevival(int id, SCreature* owner, SCreature* target);
s8 RevivalChance(u8 level);

STechniqueSpellRevival::STechniqueSpellRevival(TechniqueParam& param) : STechnique(param) {}

u8 STechniqueSpellRevival::CanUse(SCreature* owner, int arg) {
    if (!CanUseImpl(owner, arg, 4)) {
        return 0;
    }
    SCreature* target = owner->mZone->Find(mTarget);
    if (!target || !target->mActive49) {
        return 0;
    }
    if (target->AliveStateId() == 3) {
        return 0;
    }
    return 1;
}

void STechniqueSpellRevival::Execute(SCreature* owner, s16* time) {
    SCreature* target = owner->mZone->Find(mTarget);
    TechniqueMsg msg;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakeRevival(mId, owner, target);
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg.Add(&result);
    Send(owner, &msg);
    switch (mId) {
    case 10:
        *time = VariantB(0x3F, owner->mModelId);
        break;
    default:
        *time = VariantB(0x89, owner->mModelId);
        break;
    }
}

static inline int SumPower(s16 a, s16 b) { return a + b; }

// The revival's power: the spell's bonus plus the target's (inlines; they
// fix the evaluation order).
static inline s16 RevivalPower(int motion, SCreature* target, u16 kind) {
    return SumPower(VariantA(motion, kind), VariantB(0xCE, target->mModelId));
}

Phenomenon* MakeRevival(int id, SCreature* owner, SCreature* target) {
    s16 power;
    switch (id) {
    case 0xBF:
    case 0xC0:
        power = RevivalPower(0x89, target, owner->mModelId);
        break;
    case 10:
        power = RevivalPower(0x3F, target, owner->mModelId);
        break;
    }
    switch (id) {
    case 0xBF:
        return new PhenomenonRevival(power, RevivalChance(target->mLevel));
    case 10:
    case 0xC0:
        return new PhenomenonRevivalAbsolute(power);
    default:
        HANG();
    }
}

// The chance of a revival: 70% at level 1, less at higher levels.
s8 RevivalChance(u8 level) {
    return 70 - (level - 1) * 40 / 49;
}
