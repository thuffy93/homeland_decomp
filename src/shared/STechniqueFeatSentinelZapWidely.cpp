// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

class STechniqueFeatSentinelZapWidely : public STechnique {
public:
    STechniqueFeatSentinelZapWidely(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatSentinelZapWidely::STechniqueFeatSentinelZapWidely(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatSentinelZapWidely::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x5F, owner->mModelId);
}

void STechniqueFeatSentinelZapWidely::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    s16 power = VariantB(0x5F, owner->mModelId);
    PhenomenonFire damage(0, 0xCD, power);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &damage, &result);
    msg->Add(&result);
}

int STechniqueFeatSentinelZapWidely::V20(SCreature* owner, SCreature* target, bool flag) {
    PhenomenonFire fire(0, 0xCD, 0);
    return target->WouldReceive(owner, mId, &fire, flag ? 1 : 0);
}

int STechniqueFeatSentinelZapWidely::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateSentinelZapWidely(SCreature* owner, bool flag) {
    TechniqueParam param;
    param.mId = 0x86;
    param.mKind = gTechniqueInfo[0x86].mClass;
    param.mTarget = 0xFFFF;
    STechniqueFeatSentinelZapWidely technique(param);
    return technique.Rate(owner, flag);
}
