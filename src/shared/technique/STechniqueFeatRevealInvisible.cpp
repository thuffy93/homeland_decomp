// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS(STechniqueFeatRevealInvisible);

STechniqueFeatRevealInvisible::STechniqueFeatRevealInvisible(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatRevealInvisible::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x2F, owner->mModelId);
}

void STechniqueFeatRevealInvisible::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    PhenomenonCondition condition(5, 3);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&condition, &result, owner);
    msg->Add(&result);
}
