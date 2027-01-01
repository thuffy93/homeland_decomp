// A technique (feat or spell) on the host. Placeholder names.
#include "game/HostRodata.h"
#include "game/STechnique.h"
#include "game/StateCC.h"

// Lowers all three of the target's parameters for a while (placeholder).
class PhenomenonTemporarySubAll : public Phenomenon {
public:
    PhenomenonTemporarySubAll(int* amounts, int* times);
    PHENOMENON_DECLARE();
    /* 0x10 */ int mAmounts[3];
    /* 0x1C */ int mTimes[3];
};

// The spells that raise or lower a parameter of the target for a while
// (longer with the owner's mind).
class STechniqueSpellTemporaryParam : public STechnique {
public:
    STechniqueSpellTemporaryParam(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    Phenomenon* MakePhenomenon(SCreature* owner, SCreature* target, int id);
    int Rate(SCreature* owner, bool flag);
};

// How long it lasts: base + scale by the owner's mind (0-255), in seconds.
#define MIND_TIME(base, scale) (30.0f * (base + scale * ((f32)(u8)owner->Base()->GetMind() / 255.0f)))

STechniqueSpellTemporaryParam::STechniqueSpellTemporaryParam(TechniqueParam& param) : STechnique(param) {}

void STechniqueSpellTemporaryParam::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    switch (mId) {
    case 0x81:
        *time = VariantB(0x5A, owner->mModelId);
        break;
    case 0x19:
    case 0xA8:
        *time = VariantB(0x64, owner->mModelId);
        break;
    case 0x1A:
    case 0xA9:
        *time = VariantB(0x65, owner->mModelId);
        break;
    default:
        *time = VariantB(0x89, owner->mModelId);
        break;
    }
}

void STechniqueSpellTemporaryParam::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, target, mId);
    if (!phenomenon) {
        HANG();
    }
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
}

Phenomenon* STechniqueSpellTemporaryParam::MakePhenomenon(SCreature* owner, SCreature* target, int id) {
    switch (id) {
    case 0xCD:
        return new PhenomenonTemporaryAddStr(0.25f * target->Base()->GetBaseForce(), MIND_TIME(14.0f, 5.0f));
    case 0xCE:
        return new PhenomenonTemporaryAddAgi(0.5f * target->Base()->GetBaseAgility(), MIND_TIME(14.0f, 5.0f));
    case 0xCF:
        return new PhenomenonTemporaryAddInt((f32)target->Base()->GetBaseMind(), MIND_TIME(14.0f, 5.0f));
    case 0xD0:
        return new PhenomenonTemporarySubStr(0.45f * target->Base()->GetBaseForce(), MIND_TIME(14.0f, 5.0f));
    case 0xD1:
        return new PhenomenonTemporarySubStr(0.45f * target->Base()->GetBaseForce(), MIND_TIME(10.0f, 10.0f));
    case 0xD2:
        return new PhenomenonTemporarySubAgi(0.6f * target->Base()->GetBaseAgility(), MIND_TIME(14.0f, 5.0f));
    case 0xD3:
        return new PhenomenonTemporarySubAgi(0.55f * target->Base()->GetBaseAgility(), MIND_TIME(10.0f, 10.0f));
    case 0xD4:
        return new PhenomenonTemporarySubInt(0.55f * target->Base()->GetBaseMind(), MIND_TIME(14.0f, 5.0f));
    case 0xD5:
        return new PhenomenonTemporarySubInt(0.5f * target->Base()->GetBaseMind(), MIND_TIME(10.0f, 5.0f));
    case 0x19:
    case 0xA8:
        return new PhenomenonTemporaryAddStr(0.25f * target->Base()->GetBaseForce(), MIND_TIME(30.0f, 10.0f));
    case 0x1A:
    case 0xA9:
        return new PhenomenonTemporaryAddStr(0.6f * target->Base()->GetBaseForce(), MIND_TIME(30.0f, 10.0f));
    case 0x81: {
        int amounts[3] = {0, 0, 0};
        amounts[0] = 0.5f * target->Base()->GetBaseForce();
        amounts[1] = 0.6f * target->Base()->GetBaseAgility();
        amounts[2] = 0.4f * target->Base()->GetBaseMind();
        int times[3] = {480, 480, 480};
        return new PhenomenonTemporarySubAll(amounts, times);
    }
    default:
        HANG();
    }
}

int STechniqueSpellTemporaryParam::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

int STechniqueSpellTemporaryParam::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner, target, mId);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateSpellTemporaryParam(SCreature* owner, int id, SCreature* target, bool flag) {
    if (!target) {
        HANG();
    }
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    param.mTarget = target->mId;
    STechniqueSpellTemporaryParam technique(param);
    return technique.Rate(owner, flag);
}
