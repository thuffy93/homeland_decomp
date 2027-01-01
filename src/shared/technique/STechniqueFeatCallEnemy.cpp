// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueFeatCallEnemy : public STechnique {
public:
    STechniqueFeatCallEnemy(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual void V18(SCreature* owner);
};

STechniqueFeatCallEnemy::STechniqueFeatCallEnemy(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatCallEnemy::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x66, owner->mModelId);
}

void STechniqueFeatCallEnemy::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {}

void STechniqueFeatCallEnemy::V18(SCreature* owner) {
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    SCreature* target = owner->mZone->Find(mTarget);
    if (target) {
        Phenomenon* phenomenon = new PhenomenonCallEnemy(owner, mTarget, 1);
        if (phenomenon) {
            target->ReceiveTechnique(owner, mId, phenomenon, &result);
            delete phenomenon;
        }
    }
}
