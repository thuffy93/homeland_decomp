// The boomerangs: thrown at a target, each with its own damage. Placeholder
// names.
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/STechnique.h"

static inline u16 RandRange(u16 lo, u16 hi) {
    return RandomRangeU16(&lbl_801ACAA4, lo, hi);
}

SToolBoomerang::SToolBoomerang(int id) : SToolItem(id) {
    mKind = 2;
}

SToolBoomerang::~SToolBoomerang() {}

bool SToolBoomerang::Use(SCreature* user, int* arg, u16 target, s16* time) {
    TechniqueMsg msg;
    if (target == 0xFFFF) {
        HANG();
    }
    SCreature* to = user->mZone->Find(target);
    if (!to) {
        HANG();
    }
    user->Base()->AddPower(-(s16)V20());
    s16 power = VariantB(0x96, user->unk2);
    Phenomenon* p;
    switch (mId) {
    case 0x93: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, 10.0f + 0.5f * (s16)user->Base()->GetAttack(1), power);
        p = damage;
        damage->SetCritical(20);
        break;
    }
    case 0x94: {
        PhenomenonDamage* damage = new PhenomenonCold(1, RandRange(0, 10) + 10, power, (u8)user->Base()->GetMind(), AttackInfo(0x96, 1, 0xF0, 2, 0x14A, 1));
        damage->SetCritical(20);
        p = damage;
        break;
    }
    case 0x95: {
        PhenomenonDamage* damage = new PhenomenonWind(1, RandRange(0, 10) + 10, power, 1, (u8)user->Base()->GetAgility(), AttackInfo(300, 1));
        damage->SetCritical(20);
        p = damage;
        break;
    }
    case 0x96:
        p = new PhenomenonAbsorbLife(RandRange(0, 5) + 5);
        break;
    case 0x97: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, 30.0f + 0.5f * (s16)user->Base()->GetAttack(1), power);
        damage->SetCritical(50);
        p = damage;
        break;
    }
    default:
        HANG();
    }
    if (!p) {
        HANG();
    }
    user->OnTechniqueTarget(to);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    to->Receive(p, &result, user);
    delete p;
    msg.Add(&result);
    *time = power;
    SendItemResult(user, 0, target, mNetId, mId, &msg);
    return 0;
}

u8 SToolBoomerang::Finish(SCreature* user, int arg) {
    return 0;
}
