// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS(STechniqueFeatUnbindize);

STechniqueFeatUnbindize::STechniqueFeatUnbindize(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatUnbindize::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x2d, owner->mModelId);
}

void STechniqueFeatUnbindize::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    AttackInfo info(0x258, 1);
    PhenomenonCondition condition(0x19, 1, info);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&condition, &result, owner);
    msg->Add(&result);
    if (owner->CanGuard()) {
        owner->OnEscaped();
    }
}
