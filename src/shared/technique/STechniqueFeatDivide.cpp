// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueFeatDivide : public STechnique {
public:
    STechniqueFeatDivide(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
};

STechniqueFeatDivide::STechniqueFeatDivide(TechniqueParam& param) : STechnique(param) {}

u8 STechniqueFeatDivide::CanUse(SCreature* owner, int arg) {
    if (owner->mNoWarp > 0 || owner->mZone->IsFull()) {
        return 0;
    }
    return CanUseImpl(owner, arg, 0);
}

void STechniqueFeatDivide::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x69, owner->mModelId);
    owner->SetNoWarp(*(u16*)time, 0); // reloaded unsigned, then extended
}

void STechniqueFeatDivide::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    PhenomenonDivide phenomenon(VariantB(0x69, owner->mModelId));
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &phenomenon, &result);
    msg->Add(&result);
}
