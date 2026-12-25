// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// An attack that cannot miss and does half as much again.
class STechniqueFeatUnfailingAttack : public STechniqueFeatDirectAttack {
public:
    STechniqueFeatUnfailingAttack(TechniqueParam& param);
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, s16* motion, s16* time);
};

STechniqueFeatUnfailingAttack::STechniqueFeatUnfailingAttack(TechniqueParam& param) : STechniqueFeatDirectAttack(param) {}

PhenomenonDamage* STechniqueFeatUnfailingAttack::MakeAttack(SCreature* owner, s16* motion, s16* time) {
    *motion = VariantA(0x1D, owner->mModelId);
    *time = VariantB(0x1D, owner->mModelId);
    PhenomenonDamage* phenomenon = owner->MakeAttack(*time, 1, 2, 0);
    phenomenon->mAmount = ClampDamage(1.5f * phenomenon->mAmount);
    return phenomenon;
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateUnfailingAttack(SCreature* owner, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = 0x28;
    param.mKind = gTechniqueInfo[0x28].mClass;
    param.mTarget = target->mId;
    STechniqueFeatUnfailingAttack technique(param);
    return technique.Rate(owner, flag);
}
