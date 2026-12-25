// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS(STechniqueSpellRevealForce);

STechniqueSpellRevealForce::STechniqueSpellRevealForce(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueSpellRevealForce::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x83, owner->mModelId);
}

void STechniqueSpellRevealForce::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    PhenomenonRevealForce phenomenon;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &phenomenon, &result);
    msg->Add(&result);
}
