// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// The golems' punches: an attack with an element by technique.
class STechniqueFeatGolemPunch : public STechniqueFeatDirectAttack {
public:
    STechniqueFeatGolemPunch(TechniqueParam& param);
    virtual PhenomenonDamage* MakeAttack(SCreature* owner, s16* motion, s16* time);
};

STechniqueFeatGolemPunch::STechniqueFeatGolemPunch(TechniqueParam& param) : STechniqueFeatDirectAttack(param) {}

PhenomenonDamage* STechniqueFeatGolemPunch::MakeAttack(SCreature* owner, s16* motion, s16* time) {
    PhenomenonDamage* phenomenon;
    *motion = VariantA(0x37, owner->mModelId);
    *time = VariantB(0x37, owner->mModelId);
    int attack = owner->Base()->GetAttack(1);
    switch (mId) {
    case 0x69: {
        phenomenon = new PhenomenonDamageNormal(1, attack, *time);
        AttackInfo info(0x7FFF, 1);
        phenomenon->SetCondition(0xB, info, 0, (u8)owner->Base()->GetAgility() + 0xC);
        break;
    }
    case 0x6A: {
        phenomenon = new PhenomenonDamageNormal(1, attack, *time);
        AttackInfo info(0x7FFF, 1);
        phenomenon->SetCondition(0xC, info, 0, (u8)owner->Base()->GetAgility() + 0xC);
        break;
    }
    case 0x6B:
        phenomenon = new PhenomenonFire(1, attack, *time);
        break;
    case 0x6C:
        phenomenon = new PhenomenonLightning(1, attack, *time, (u8)owner->Base()->GetAgility(), AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
        break;
    case 0x6D:
        phenomenon = new PhenomenonCold(1, attack, *time, (u8)owner->Base()->GetMind(), AttackInfo(0x96, 1, 0xF0, 1, 0x14A, 1));
        break;
    case 0x6E:
        phenomenon = new PhenomenonDamageNormal(1, attack, *time);
        phenomenon->mDamageFlags = 2;
        break;
    default:
        HANG();
    }
    phenomenon->SetCritical(CriticalChance(owner->Base()));
    if (!phenomenon) {
        HANG();
    }
    return phenomenon;
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateGolemPunch(SCreature* owner, int id, SCreature* target, bool flag) {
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
    STechniqueFeatGolemPunch technique(param);
    return technique.Rate(owner, flag);
}
