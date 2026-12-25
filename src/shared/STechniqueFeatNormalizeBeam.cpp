// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS(STechniqueFeatNormalizeBeam);

STechniqueFeatNormalizeBeam::STechniqueFeatNormalizeBeam(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatNormalizeBeam::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x33, owner->mModelId);
}

void STechniqueFeatNormalizeBeam::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    PhenomenonCondition condition(0x1C, 3);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&condition, &result, owner);
    msg->Add(&result);
}
