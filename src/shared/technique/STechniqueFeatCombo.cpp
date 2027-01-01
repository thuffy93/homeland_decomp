// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// Two hits and an elemental finish.
class STechniqueFeatCombo : public STechniqueFeatDirectAttackNTimes {
public:
    STechniqueFeatCombo(TechniqueParam& param);
    virtual int Count();
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, int hit);
    virtual s16 Power(SCreature* owner);
    virtual s16 Motion(SCreature* owner, int hit);

    /* 0x10 */ int unk10;
};

STechniqueFeatCombo::STechniqueFeatCombo(TechniqueParam& param) : STechniqueFeatDirectAttackNTimes(param) {}

PhenomenonDamage* STechniqueFeatCombo::MakeAttack(SCreature* owner, int hit) {
    PhenomenonDamage* phenomenon = 0;
    switch (hit) {
    case 0: {
        PhenomenonDamage* hitDamage = new PhenomenonDamageNormal(1, 0.6f * (s16)owner->Base()->GetAttack(1), Power(owner));
        phenomenon = hitDamage;
        hitDamage->SetCritical(CriticalChance(owner->Base()));
        break;
    }
    case 1: {
        PhenomenonDamage* hitDamage = new PhenomenonDamageNormal(1, 0.6f * (s16)owner->Base()->GetAttack(1), Power(owner));
        phenomenon = hitDamage;
        hitDamage->SetCritical(CriticalChance(owner->Base()));
        break;
    }
    case 2:
        switch (mId) {
        case 0x62: {
            int amount = (f32)(s16)owner->Base()->GetAttack(1);
            phenomenon = new PhenomenonFire(1, amount, Power(owner));
            break;
        }
        case 0x63: {
            int amount = (f32)(s16)owner->Base()->GetAttack(1);
            phenomenon = new PhenomenonLightning(1, amount, Power(owner), (u8)owner->Base()->GetAgility(), AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
            break;
        }
        case 0x64: {
            int amount = (f32)(s16)owner->Base()->GetAttack(1);
            phenomenon = new PhenomenonWind(1, amount, Power(owner), 1, (u8)owner->Base()->GetAgility(), AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
            break;
        }
        }
        break;
    default:
        HANG();
    }
    return phenomenon;
}

s16 STechniqueFeatCombo::Power(SCreature* owner) {
    return VariantB(0x1E, owner->mModelId);
}

s16 STechniqueFeatCombo::Motion(SCreature* owner, int hit) {
    switch (hit) {
    case 0:
        return 0xD;
    case 1:
        return 0x16;
    case 2:
        return VariantA(0x1E, owner->mModelId);
    default:
        return -1;
    }
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateCombo(SCreature* owner, int id, SCreature* target, bool flag) {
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
    STechniqueFeatCombo technique(param);
    return technique.Rate(owner, flag);
}

int STechniqueFeatCombo::Count() {
    return 3;
}
