// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueFeatDevilForceVeil : public STechnique {
public:
    STechniqueFeatDevilForceVeil(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
};

STechniqueFeatDevilForceVeil::STechniqueFeatDevilForceVeil(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatDevilForceVeil::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x6F, owner->mModelId);
}

void STechniqueFeatDevilForceVeil::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = new PhenomenonDevilVeil(0, 1);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    delete phenomenon;
    msg->Add(&result);
}

u8 STechniqueFeatDevilForceVeil::CanUse(SCreature* owner, int arg) {
    SMonster* monster = AsMonster(owner);
    if (monster && !monster->CanBeVeiled()) {
        return 0;
    }
    return CanUseImpl(owner, arg, 0);
}

int STechniqueFeatDevilForceVeil::V20(SCreature* owner, SCreature* target, bool flag) {
    SMonster* monster = AsMonster(owner);
    if (monster && monster->CanBeVeiled()) {
        return 100;
    }
    return 0;
}
