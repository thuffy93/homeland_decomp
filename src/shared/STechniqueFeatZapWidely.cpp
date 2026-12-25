// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

class STechniqueFeatZapWidely : public STechnique {
public:
    STechniqueFeatZapWidely(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    static Phenomenon* MakePhenomenon(SCreature* owner);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatZapWidely::STechniqueFeatZapWidely(TechniqueParam& param) : STechnique(param) {}

void STechniqueFeatZapWidely::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x5C, owner->mModelId);
}

void STechniqueFeatZapWidely::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueFeatZapWidely::MakePhenomenon(SCreature* owner) {
    s16 power = VariantB(0x5C, owner->mModelId);
    return new PhenomenonLightning(0, 0.8 * (s16)owner->Base()->GetAttack(1), power,
                                   (u8)owner->Base()->GetAgility(), AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
}

int STechniqueFeatZapWidely::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}

int STechniqueFeatZapWidely::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateZapWidely(SCreature* owner, bool flag) {
    TechniqueParam param;
    param.mId = 0x83;
    param.mKind = gTechniqueInfo[0x83].mClass;
    param.mTarget = 0xFFFF;
    STechniqueFeatZapWidely technique(param);
    return technique.Rate(owner, flag);
}
