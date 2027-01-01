// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueFeatWarp : public STechnique {
public:
    STechniqueFeatWarp(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
};

static void OnWarpEnd(SCreature* creature);

STechniqueFeatWarp::STechniqueFeatWarp(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatWarp::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x74, owner->mModelId);
}

void STechniqueFeatWarp::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Phenomenon* phenomenon = new PhenomenonWarp();
    if (phenomenon) {
        target->Receive(phenomenon, &result, owner);
        if (!result.mCondition) {
            s16 t = VariantB(0x74, owner->mModelId);
            target->SetNoWarp(t, OnWarpEnd);
        }
        msg->Add(&result);
        delete phenomenon;
    }
}

static void OnWarpEnd(SCreature* creature) {
    creature->OnEscaped();
}
