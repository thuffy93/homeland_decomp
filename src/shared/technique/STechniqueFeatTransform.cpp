// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Changes the owner (or the target's model onto the owner) into another
// model.
class STechniqueFeatTransform : public STechnique {
public:
    STechniqueFeatTransform(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ u8 mFlag; // set by technique 0x3A (sent in the result)
    /* 0x12 */ u16 mModel;
};

STechniqueFeatTransform::STechniqueFeatTransform(TechniqueParam& param)
    : STechnique(param.mId, param.mKind, param.mTarget) {
    mFlag = 0;
    mModel = param.mModel;
}

u8 STechniqueFeatTransform::CanUse(SCreature* owner, int arg) {
    if (!CanUseImpl(owner, arg, 0)) {
        return 0;
    }
    switch (mId) {
    case 0x39:
    case 0x3A:
        if (owner->CanGuard()) {
            return 0;
        }
        break;
    }
    return 1;
}

void STechniqueFeatTransform::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x21, owner->mModelId);
}

void STechniqueFeatTransform::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon = 0;
    u8 id = mId;
    switch (mId) {
    case 0x3E:
        phenomenon = new PhenomenonTransform(id, owner, 0, mModel);
        break;
    case 0x37:
    case 0x38:
        phenomenon = new PhenomenonTransform(id, owner, target, target->mModelId);
        break;
    case 0x3A:
        mFlag = 1;
    case 0x39:
    case 0x3B:
    case 0x3C:
    case 0x3D:
        phenomenon = new PhenomenonTransform(id, owner, owner, 0);
        break;
    }
    owner->OnTechniqueTarget(owner);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->Receive(phenomenon, &result, owner);
    result.mByteC = mFlag;
    msg->Add(&result);
    if (phenomenon) {
        delete phenomenon;
    }
}
