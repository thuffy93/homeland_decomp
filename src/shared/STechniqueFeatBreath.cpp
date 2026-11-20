// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/Random.h"

class STechniqueFeatBreath : public STechnique {
public:
    STechniqueFeatBreath(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, u8 flag);
    Phenomenon* MakePhenomenon(SCreature* owner, u8 middle);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatBreath::STechniqueFeatBreath(TechniqueParam& param) : STechnique(param) {}

// Asks the target and frees the phenomenon. An inline (the target's register
// differs when written out in V20).
static inline int WouldReceiveOnce(SCreature* target, SCreature* owner, int id, Phenomenon* p, u8 flag) {
    int result = target->WouldReceive(owner, id, p, flag ? 1 : 0);
    delete p;
    return result;
}

void STechniqueFeatBreath::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x29, owner->unk2);
}

void STechniqueFeatBreath::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(phenomenon, &result, owner);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueFeatBreath::MakePhenomenon(SCreature* owner, u8 middle) {
    u16 power = VariantB(0x29, owner->unk2);
    int amount;
    switch (mId) {
    case 0x56:
        amount = fn_8001AB7C(&lbl_801ACAA4, 0, 0xF, middle) + 0x28;
        return new PhenomenonFire(0, amount, power);
    case 0x57:
        amount = fn_8001AB7C(&lbl_801ACAA4, 0, 0x19, middle) + 0x50;
        return new PhenomenonFire(0, amount, power);
    case 0x58:
        amount = fn_8001AB7C(&lbl_801ACAA4, 0, 0x14, middle) + 0x32;
        return new PhenomenonCold(0, amount, power, (u8)owner->Base()->GetMind(), AttackInfo(0x96, 2, 0xF0, 1, 0, 0));
    case 0x59:
        amount = fn_8001AB7C(&lbl_801ACAA4, 0, 0x1E, middle) + 0x5A;
        return new PhenomenonCold(0, amount, power, (u8)owner->Base()->GetMind(), AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
    default:
        HANG();
    }
}

int STechniqueFeatBreath::V20(SCreature* owner, SCreature* target, u8 flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner, 1);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}

int STechniqueFeatBreath::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (unk_145B70.cpp; placeholder).
int RateBreath(SCreature* owner, int id, SCreature* target, bool flag) {
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    param.mTarget = target->mId;
    STechniqueFeatBreath technique(param);
    return technique.Rate(owner, flag);
}
