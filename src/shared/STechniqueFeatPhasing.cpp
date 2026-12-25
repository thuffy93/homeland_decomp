// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS(STechniqueFeatPhasing);

STechniqueFeatPhasing::STechniqueFeatPhasing(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatPhasing::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x2e, owner->mModelId);
}

void STechniqueFeatPhasing::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    AttackInfo info(0x384, 1);
    PhenomenonCondition condition(0x18, 1, info);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&condition, &result, owner);
    msg->Add(&result);
}
