// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

STechniqueFeatProvide::STechniqueFeatProvide(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatProvide::Execute(SCreature* owner, s16* time) {
    Phenomenon* give;
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    int amount = Amount(owner, target);
    Phenomenon* take = MakeTake(amount);
    int before = Have(owner);
    PhenomenonResult takeResult;
    takeResult.mFlags = 0;
    takeResult.mDamageResult = 0;
    owner->Receive(take, &takeResult, owner);
    delete take;
    give = MakeGive(before - Have(owner));
    PhenomenonResult giveResult;
    giveResult.mFlags = 0;
    giveResult.mDamageResult = 0;
    target->Receive(give, &giveResult, owner);
    delete give;
    msg.Add(&giveResult);
    msg.Add(&takeResult);
    Send(owner, &msg);
    *time = VariantB(8, owner->mModelId);
}
