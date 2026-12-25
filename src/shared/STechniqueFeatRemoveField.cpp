// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STECHNIQUE_CLASS_E(STechniqueFeatRemoveField);

STechniqueFeatRemoveField::STechniqueFeatRemoveField(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatRemoveField::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    PhenomenonCondition condition(0x20, 3);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->Receive(&condition, &result, owner);
    msg.Add(&result);
    Send(owner, &msg);
    *time = VariantB(0x46, owner->mModelId);
}
