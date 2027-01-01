// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

#include "shared/technique/STechniqueDirectAttack.inc"

// Whether the owner can strike from afar now (STechnique.cpp; placeholder).
u8 CanStrikeFar(SCreature* owner);

// A wind blow at a creature out of reach, costing power like a direct
// attack.
class STechniqueFeatRemoteAttack : public STechnique {
public:
    STechniqueFeatRemoteAttack(TechniqueParam& param);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void OnStart(SCreature* owner);
    virtual void Execute(SCreature* owner, s16* time);
    int Rate(SCreature* owner, bool flag);

    /* 0x10 */ u8 mError; // why CanUse failed (sent by OnStart)
};

STechniqueFeatRemoteAttack::STechniqueFeatRemoteAttack(TechniqueParam& param) : STechnique(param) {
    mError = 0;
}

u8 STechniqueFeatRemoteAttack::CanUse(SCreature* owner, int arg) {
    if (!CanStrikeFar(owner)) {
        mError = 0x10;
        return 0;
    }
    return CanUseImpl(owner, arg, 0);
}

void STechniqueFeatRemoteAttack::OnStart(SCreature* owner) {
    SendTechniqueError(owner, mError);
}

void STechniqueFeatRemoteAttack::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    *time = VariantB(0x1C, owner->mModelId);
    PhenomenonDamage* phenomenon = new PhenomenonWind(1, (s16)owner->Base()->GetAttack(0), *(u16*)time, 1,
                                                      (u8)owner->Base()->GetAgility(),
                                                      AttackInfo(0x14A, 3, 0x1A4, 2, 0x1FE, 1));
    phenomenon->SetCritical(CriticalChance(owner->Base()));
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg.Add(&result);
    delete phenomenon;
    if (owner->Base()->mPower >= (s16)AttackCost(owner->mRank, (u8)owner->mLevel)) {
        ((CCreature*)owner)->AddPower(-(s16)AttackCost(owner->mRank, (u8)owner->mLevel));
    }
    Send(owner, &msg);
}

int STechniqueFeatRemoteAttack::Rate(SCreature* owner, bool flag) {
    SCreature* target = owner->mZone->Find(mTarget);
    PhenomenonDamage* phenomenon = owner->MakeAttack(0, 0, 0, 1);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateRemoteAttack(SCreature* owner, SCreature* target, bool flag) {
    if (!CanStrikeFar(owner)) {
        return 0;
    }
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = 0x2A;
    param.mKind = gTechniqueInfo[0x2A].mClass;
    param.mTarget = target->mId;
    STechniqueFeatRemoteAttack technique(param);
    return technique.Rate(owner, flag);
}
