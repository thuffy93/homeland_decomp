// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/Random.h"

STECHNIQUE_CLASS_E(STechniqueFeatStealMoney);

STechniqueFeatStealMoney::STechniqueFeatStealMoney(TechniqueParam& param)
    : STechnique(0x73, 4, param.mTarget) {}

void STechniqueFeatStealMoney::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    u16 bonus = RandomRangeU16(&lbl_801ACAA4, 0, 5);
    PhenomenonStealMoney phenomenon(StealChance(owner->Base()->GetAgility(), bonus));
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&phenomenon, &result, owner);
    msg.Add(&result);
    Send(owner, &msg);
    *time = VariantB(0x10, owner->unk2);
}
