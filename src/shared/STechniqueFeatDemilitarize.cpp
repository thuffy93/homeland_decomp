// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS_E(STechniqueFeatDemilitarize);

STechniqueFeatDemilitarize::STechniqueFeatDemilitarize(const TechniqueParam& param)
    : STechnique(0x72, 4, param.mTarget) {}

void STechniqueFeatDemilitarize::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    PhenomenonDemilitarize phenomenon;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&phenomenon, &result, owner);
    msg.Add(&result);
    Send(owner, &msg);
    *time = VariantB(0x12, owner->unk2);
}
