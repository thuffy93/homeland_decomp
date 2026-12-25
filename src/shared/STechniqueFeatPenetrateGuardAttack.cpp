// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// An attack through the target's guard that does half as much again.
class STechniqueFeatPenetrateGuardAttack : public STechniqueFeatDirectAttack {
public:
    STechniqueFeatPenetrateGuardAttack(TechniqueParam& param);
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, s16* motion, s16* time);
};

STechniqueFeatPenetrateGuardAttack::STechniqueFeatPenetrateGuardAttack(TechniqueParam& param) : STechniqueFeatDirectAttack(param) {}

PhenomenonDamage* STechniqueFeatPenetrateGuardAttack::MakeAttack(SCreature* owner, s16* motion, s16* time) {
    u8 alt = owner->Base()->UseAltSwing();
    int id = 0x63;
    if (alt) {
        id = 0x62;
    }
    *motion = VariantA(id, owner->mModelId);
    *time = VariantB(id, owner->mModelId);
    PhenomenonDamage* phenomenon = owner->MakeAttack(*time, 1, 1, 0);
    phenomenon->mAmount = ClampDamage(1.5f * phenomenon->mAmount);
    return phenomenon;
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RatePenetrateGuardAttack(SCreature* owner, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = 0x18;
    param.mKind = gTechniqueInfo[0x18].mClass;
    param.mTarget = target->mId;
    STechniqueFeatPenetrateGuardAttack technique(param);
    return technique.Rate(owner, flag);
}
