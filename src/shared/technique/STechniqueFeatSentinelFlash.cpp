// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/Random.h"

STECHNIQUE_CLASS_P(STechniqueFeatSentinelFlash);

// Heals the owner too. An inline taking the model as a parameter (it is
// loaded before the random call).
static inline void FlashHeal(STechnique* t, SCreature* owner, u16 kind, PhenomenonResult* result) {
    int amount = fn_8001A938(&gRandom, 0, 0x32);
    PhenomenonHealHp heal(amount + 200, VariantB(0x60, kind));
    owner->ReceiveTechnique(owner, t->mId, &heal, result);
}

STechniqueFeatSentinelFlash::STechniqueFeatSentinelFlash(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatSentinelFlash::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    ApplyToTargets(owner, &msg, 0x1C);
    ApplyTo(owner, owner, &msg);
    FlashHeal(this, owner, owner->mModelId, &result);
    msg.Add(&result);
    Send(owner, &msg);
    *time = VariantB(0x60, owner->mModelId);
}

void STechniqueFeatSentinelFlash::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    VariantB(0x60, owner->mModelId);
    PhenomenonCondition condition(0x1C, 3);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &condition, &result);
    msg->Add(&result);
}
