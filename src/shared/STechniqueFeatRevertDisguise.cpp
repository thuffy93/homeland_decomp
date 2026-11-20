// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

void ConditionClear(SCondition* cond, int kind); // alone 0x11414 (placeholder)
STechnique* CreateTechnique(int id, int kind, u16 target, int arg, void* buf, int size);

// Reverts the owner's disguise (0x3F, 0x40).
class STechniqueFeatRevertDisguise : public STechnique {
public:
    STechniqueFeatRevertDisguise(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
};

STechniqueFeatRevertDisguise::STechniqueFeatRevertDisguise(TechniqueParam& param)
    : STechnique(param.mId, param.mKind, param.mTarget) {}

u8 STechniqueFeatRevertDisguise::CanUse(SCreature* owner, int arg) {
    if (owner->mParams.mStatus[0xB] == 0x21) {
        return 0;
    }
    if (owner->mParams.mStatus[2] == 4 || owner->mParams.mStatus[2] == 3) {
        return 0;
    }
    return CanUseImpl(owner, arg, 3);
}

void STechniqueFeatRevertDisguise::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    ApplyTo(owner, target, &msg);
    Send(owner, &msg);
    int motion;
    switch (mId) {
    case 0x3F:
        motion = 0x23;
        break;
    case 0x40:
        motion = 0x24;
        break;
    }
    *time = VariantB(motion, owner->unk2);
}

void STechniqueFeatRevertDisguise::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    ConditionClear((SCondition*)owner->GetStatus(), 0xB);
    PhenomenonRevertDisguise* phenomenon = new PhenomenonRevertDisguise(mId, owner, owner, 0);
    if (mId != 0x40) {
        owner->OnTechniqueTarget(owner);
    }
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}

// Reverts the owner's disguise before it shows a gift (StateSCreatureShowGift).
void GiftPrepare(SCreature* owner) {
    if (((SCondition*)owner->GetStatus())->mStatus[0xB] != 0x21) {
        s16 time;
#ifdef MODULE_SERVER
        u8 buf[0x5C];
#else
        u8 buf[0x38];
#endif
        CreateTechnique(0x40, 1, owner->mId, 0, buf, sizeof(buf));
        ((STechnique*)buf)->Execute(owner, &time);
    }
}
