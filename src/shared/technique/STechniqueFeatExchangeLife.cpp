// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueFeatExchangeLife : public STechnique {
public:
    STechniqueFeatExchangeLife(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    Phenomenon* MakePhenomenon(SCreature* owner, int arg);
};

STechniqueFeatExchangeLife::STechniqueFeatExchangeLife(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatExchangeLife::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x6E, owner->mModelId);
}

void STechniqueFeatExchangeLife::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueFeatExchangeLife::MakePhenomenon(SCreature* owner, int arg) {
    return new PhenomenonExchangeLife();
}
