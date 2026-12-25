// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

class STechniqueFeatSentinelBeam : public STechnique {
public:
    STechniqueFeatSentinelBeam(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatSentinelBeam::STechniqueFeatSentinelBeam(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatSentinelBeam::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x5E, owner->mModelId);
}

void STechniqueFeatSentinelBeam::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    s16 power = VariantB(0x5E, owner->mModelId);
    PhenomenonDamageNormal damage(0, 0xEB, power);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, &damage, &result);
    msg->Add(&result);
}

int STechniqueFeatSentinelBeam::V20(SCreature* owner, SCreature* target, bool flag) {
    PhenomenonFire fire(0, 0xEB, 0);
    return target->WouldReceive(owner, mId, &fire, flag ? 1 : 0);
}

int STechniqueFeatSentinelBeam::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateSentinelBeam(SCreature* owner, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = 0x85;
    param.mKind = gTechniqueInfo[0x85].mClass;
    param.mTarget = target->mId;
    STechniqueFeatSentinelBeam technique(param);
    return technique.Rate(owner, flag);
}
