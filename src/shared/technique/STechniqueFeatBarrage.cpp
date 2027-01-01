// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// Four weaker hits.
class STechniqueFeatBarrage : public STechniqueFeatDirectAttackNTimes {
public:
    STechniqueFeatBarrage(TechniqueParam& param);
    virtual int Count();
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, int hit);
    virtual s16 Power(SCreature* owner);
    virtual s16 Motion(SCreature* owner, int hit);
};

STechniqueFeatBarrage::STechniqueFeatBarrage(TechniqueParam& param) : STechniqueFeatDirectAttackNTimes(param) {}

PhenomenonDamage* STechniqueFeatBarrage::MakeAttack(SCreature* owner, int hit) {
    PhenomenonDamage* phenomenon = owner->MakeAttack(Power(owner), 0, 0, 1);
    phenomenon->mAmount = ClampDamage(0.66f * phenomenon->mAmount);
    return phenomenon;
}

s16 STechniqueFeatBarrage::Power(SCreature* owner) {
    return VariantB(0x5D, owner->mModelId);
}

s16 STechniqueFeatBarrage::Motion(SCreature* owner, int hit) {
    switch (hit) {
    case 0:
        return 0xB;
    case 1:
        return 0x12;
    case 2:
        return 0x1F;
    case 3:
        return VariantA(0x5D, owner->mModelId);
    default:
        return -1;
    }
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateBarrage(SCreature* owner, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = 0x84;
    param.mKind = gTechniqueInfo[0x84].mClass;
    param.mTarget = target->mId;
    STechniqueFeatBarrage technique(param);
    return technique.Rate(owner, flag);
}

int STechniqueFeatBarrage::Count() {
    return 4;
}
