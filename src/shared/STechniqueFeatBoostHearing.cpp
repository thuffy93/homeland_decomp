// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS_P(STechniqueFeatBoostHearing);

STechniqueFeatBoostHearing::STechniqueFeatBoostHearing(TechniqueParam& param)
    : STechnique(0x21, 4, param.mTarget) {}

void STechniqueFeatBoostHearing::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x16, owner->mModelId);
}

void STechniqueFeatBoostHearing::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    PhenomenonCondition condition(8, 1, AttackInfo(0x1518, 1, 0, 0, 0, 0));
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&condition, &result, owner);
    msg->Add(&result);
}
