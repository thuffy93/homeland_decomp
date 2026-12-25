// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

void GiftPrepare(SCreature* owner); // alone 0xF526C (placeholder)

static const u32 sUnused[4] = {0, 0, 6, 0};

// The condition techniques: each gives its target a condition (poison,
// sleep, confusion...).
class STechniqueChangeCondition : public STechnique {
public:
    STechniqueChangeCondition(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    Phenomenon* MakePhenomenon(SCreature* owner, SCreature* target, int id);
    int Rate(SCreature* owner, bool flag);

    /* 0x10 */ u8 mRated; // targets rated by V20 (Rate averages over them)
};

int ConditionVariant(int id);

STechniqueChangeCondition::STechniqueChangeCondition(TechniqueParam& param) : STechnique(param) {}

void STechniqueChangeCondition::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(ConditionVariant(mId), owner->mModelId);
}

void STechniqueChangeCondition::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    if (mId == 0xDF) {
        GiftPrepare(target);
    }
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, target, mId);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
    u8 caught = 0;
    if (!(result.mFlags & 1) && !(result.mFlags & 4)) {
        switch ((u8)result.mBytes[1]) {
        case 0:
        case 1:
            if (!result.mBytes[2]) {
                caught = 1;
            }
            break;
        case 2:
        case 3:
            if (!result.mBytes[2]) {
                caught = 1;
            }
            break;
        }
    }
    if (caught) {
        target->mActionDelay = VariantA(ConditionVariant(mId), owner->mModelId);
    }
}

Phenomenon* STechniqueChangeCondition::MakePhenomenon(SCreature* owner, SCreature* target, int id) {
    switch (id) {
    case 0xD8:
        return new PhenomenonCondition(3, 0, (u8)owner->Base()->GetMind(), AttackInfo(0x14A, 8, 0x276, 4, 0, 0));
    case 0xD9:
        return new PhenomenonCondition(4, 0, (u8)owner->Base()->GetMind(), AttackInfo(0xF0, 7, 0x14A, 1, 0, 0));
    case 0xDA:
        return new PhenomenonCondition(0xA, 0, (u8)owner->Base()->GetMind(), AttackInfo(0x12C, 1, 0x1C2, 1, 0x258, 1));
    case 0xDB:
        return new PhenomenonCondition(2, 0, (u8)owner->Base()->GetMind(), AttackInfo(0x1C2, 1, 0x2EE, 1, 0x41A, 1));
    case 0x23:
        return new PhenomenonCondition(1, 0, (u8)owner->Base()->GetMind() + 0x14, AttackInfo(0x21C, 1, 0x2D0, 1, 0x384, 1));
    case 0x24:
        return new PhenomenonCondition(1, 0, (u8)owner->Base()->GetMind() + 0xA, AttackInfo(0x21C, 1, 0x2D0, 1, 0x384, 1));
    case 0x25:
        return new PhenomenonCondition(1, 0, (u8)owner->Base()->GetMind() + 0xA, AttackInfo(0x21C, 1, 0x2D0, 1, 0x384, 1));
    case 0x50:
        return new PhenomenonCondition(7, 0, (u8)owner->Base()->GetForce(), AttackInfo(0x7FFF, 1));
    case 0x74:
        return new PhenomenonCondition(1, 0, (u8)owner->Base()->GetForce() + 0x14, AttackInfo(0x14A, 5, 0x1FE, 3, 0, 0));
    case 0x75:
        return new PhenomenonCondition(1, 0, (u8)owner->Base()->GetForce() + 0x14, AttackInfo(0x14A, 5, 0x1FE, 3, 0x2B2, 3));
    case 0x76:
        return new PhenomenonCondition(6, 0, (u8)owner->Base()->GetForce() + 0xA, AttackInfo(0x14A, 5, 0x1E0, 3, 0x276, 3));
    case 0x77:
        return new PhenomenonCondition(6, 0, (u8)owner->Base()->GetForce(), AttackInfo(0xF0, 5, 0x14A, 2, 0, 0));
    case 0x78:
        return new PhenomenonCondition(4, 0, (u8)owner->Base()->GetForce(), AttackInfo(0xF0, 5, 0x14A, 2, 0, 0));
    case 0x79:
        return new PhenomenonCondition(0xA, 0, (u8)owner->Base()->GetForce(), AttackInfo(0xF0, 5, 0x14A, 5, 0, 0));
    case 0x7A:
        return new PhenomenonCondition(0xB, 0, (u8)owner->Base()->GetForce(), AttackInfo(0x7FFF, 1));
    case 0x7B:
        return new PhenomenonCondition(0xC, 0, (u8)owner->Base()->GetForce(), AttackInfo(0x7FFF, 1));
    case 0x90:
        return new PhenomenonCondition(6, 0, (u8)owner->Base()->GetForce() + 0xFF, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
    case 0x7C:
        return new PhenomenonCondition(6, 0, (u8)owner->Base()->GetForce() + 0xFF, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
    case 0x41:
    case 0x42:
    case 0xA5: {
        s16 power;
        if (id == 0x41 || id == 0xA5) {
            power = 900;
        } else if (id == 0x42) {
            power = 30.0f * (10.0f + 10.0f * ((u8)owner->Base()->GetMind() / 255.0f));
        }
        return new PhenomenonCondition(5, 1, 0, AttackInfo(power, 1));
    }
    case 0x44: {
        int strength = target->GetStatus()->mKindD == 0x17 ? 3 : 1;
        return new PhenomenonCondition(0x17, strength, 0, AttackInfo(0x7FFF, 1));
    }
    }
    switch (id) {
    case 0xDC:
        return new PhenomenonCondition(0xB, 2);
    case 0xDD:
        return new PhenomenonCondition(0xB, 3);
    case 0xB:
    case 0xA2:
    case 0xDE:
        return new PhenomenonCondition(0x1D, 3);
    case 0x43:
    case 0xA6:
    case 0xDF:
        return new PhenomenonCondition(5, 3);
    default:
        HANG();
    }
}

// The motion variant of a condition technique.
int ConditionVariant(int id) {
    static const int sVariants[0x11][2] = {
        {0x74, 0x4C}, {0x75, 0x4E}, {0x76, 0x4D}, {0x77, 0x4F}, {0x78, 0x50}, {0x79, 0x51},
        {0x43, 0x4A}, {0xA6, 0x4A}, {0x44, 0x4B}, {0x50, 0x35}, {0x0B, 0x3D}, {0xA2, 0x3D},
        {0x90, 0x6D}, {0x7C, 0x6B}, {0x23, 0x17}, {0x24, 0x18}, {0x25, 0x19},
    };
    int variant = 0x89;
    for (int i = 0; i < 0x11; i++) {
        if (id == sVariants[i][0]) {
            variant = sVariants[i][1];
        }
    }
    return variant;
}

int STechniqueChangeCondition::Rate(SCreature* owner, bool flag) {
    mRated = 0;
    int rate = RateImpl(owner, flag);
    if (mRated == 0) {
        return 0;
    }
    return rate / mRated;
}

int STechniqueChangeCondition::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* p = MakePhenomenon(owner, target, mId);
    int result = target->WouldReceive(owner, mId, p, flag ? 1 : 0);
    delete p;
    mRated++;
    return result;
}

// The AI's rating of a condition technique (TechniqueRates145B70.cpp).
int RateChangeCondition(SCreature* owner, int id, SCreature* target, bool flag) {
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    if (target) {
        param.mTarget = target->mId;
    } else {
        param.mTarget = 0xFFFF;
    }
    STechniqueChangeCondition technique(param);
    return technique.Rate(owner, flag);
}
