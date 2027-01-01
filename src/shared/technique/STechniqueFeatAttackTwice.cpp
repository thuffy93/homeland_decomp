// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// Two weaker hits.
class STechniqueFeatAttackTwice : public STechniqueFeatDirectAttackNTimes {
public:
    STechniqueFeatAttackTwice(TechniqueParam& param);
    virtual int Count();
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, int hit);
    virtual s16 Power(SCreature* owner);
    virtual s16 Motion(SCreature* owner, int hit);

    /* 0x10 */ int unk10;
};

STechniqueFeatAttackTwice::STechniqueFeatAttackTwice(TechniqueParam& param) : STechniqueFeatDirectAttackNTimes(param) {}

PhenomenonDamage* STechniqueFeatAttackTwice::MakeAttack(SCreature* owner, int hit) {
    PhenomenonDamage* phenomenon;
    switch (hit) {
    case 0:
        phenomenon = new PhenomenonDamageNormal(1, 0.65f * (s16)owner->Base()->GetAttack(1), Power(owner));
        phenomenon->SetCritical(CriticalChance(owner->Base()));
        phenomenon->mSource = owner;
        break;
    case 1:
        phenomenon = new PhenomenonDamageNormal(1, 0.65f * (s16)owner->Base()->GetAttack(1), Power(owner));
        phenomenon->SetCritical(CriticalChance(owner->Base()));
        phenomenon->mSource = owner;
        break;
    default:
        HANG();
    }
    return phenomenon;
}

s16 STechniqueFeatAttackTwice::Power(SCreature* owner) {
    return VariantB(0x1B, owner->mModelId);
}

s16 STechniqueFeatAttackTwice::Motion(SCreature* owner, int hit) {
    switch (hit) {
    case 0: {
        int kind = gCreatureKindTable[owner->mModelId];
        if (kind == 0x73 || kind == 0x74) {
            return 0x14;
        }
        return 5;
    }
    case 1:
        return VariantA(0x1B, owner->mModelId);
    default:
        return -1;
    }
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateAttackTwice(SCreature* owner, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = 0x61;
    param.mKind = gTechniqueInfo[0x61].mClass;
    param.mTarget = target->mId;
    STechniqueFeatAttackTwice technique(param);
    return technique.Rate(owner, flag);
}

int STechniqueFeatAttackTwice::Count() {
    return 2;
}
