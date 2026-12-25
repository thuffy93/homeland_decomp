// Weapons: their attacks' damage and side effects, and the charge some
// swords build up. Placeholder names.
#include "game/SCreature.h"
#include "game/STechnique.h"
#include "game/HostMsg.h"

// Drains the experience of the players around (SCreature.cpp; placeholder).
int DrainPlayers(SCreature* c, u8 a, u8 b); // fn_2_A983C

static int AddClamped(int* value, int add, int lo, int hi);

SWeapon::SWeapon(int id) : SEquipment(id) {}

bool SWeapon::Use(SCreature* user, int* arg, u16 target, s16* time) {
    if (mId == 0x33) {
        DrainPlayers(user, 1, 1);
        if (*arg == 4) {
            mDevilForm = 1;
            *time = VariantB(0x98, user->mModelId);
        } else {
            mDevilForm = 0;
            *time = VariantB(0x97, user->mModelId);
        }
        UseAndSend(user, arg, target, 0);
    } else {
        SEquipment::Use(user, arg, target, time);
    }
    return 0;
}

u8 SWeapon::CanUse(SCreature* user, int* arg, u16 target, int* msg) {
    if (!SEquipment::CanUse(user, arg, target, msg)) {
        return 0;
    }
    if (mId == 0x33 && *arg == 4 && !user->V68(0x68)) {
        return 0;
    }
    return 1;
}

void SWeapon::OnEquip(SCreature* owner, u8 on, bool notify) {
    SEquipment::OnEquip(owner, on, notify);
    SEquipSlots* slots = owner->GetEquipSlots();
    if (!slots) {
        HANG();
    }
    if (on) {
        slots->mWeapon = this;
    } else {
        slots->mWeapon = 0;
    }
    switch (mId) {
    case 0x30:
    case 0x31:
        *owner->GetCharge() = 0;
        if (notify) {
            SendCharge(owner);
        }
        break;
    }
}

PhenomenonDamage* SWeapon::MakeDamage(SCreature* user, s16 amount, u8 crit, s16 power, u8 flags) {
    PhenomenonDamage* p;
    switch (mId) {
    case 0x14: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, amount, power);
        p = damage;
        damage->SetCondition(0xA, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1), 0, (u8)user->Base()->GetMind() - 5);
        break;
    }
    case 0x24: {
        PhenomenonDamage* damage = new PhenomenonLightning(1, amount, power, (u8)user->Base()->GetAgility(), AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
        p = damage;
        damage->SetCritical(crit);
        break;
    }
    case 0x22: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, amount, power);
        p = damage;
        damage->SetCondition(0xB, AttackInfo(0x7FFF, 1), 0, (u8)user->Base()->GetAgility());
        break;
    }
    case 0x27: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, amount, power);
        p = damage;
        damage->SetCondition(0xC, AttackInfo(0x7FFF, 1), 0, (u8)user->Base()->GetAgility());
        break;
    }
    case 0x20: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, amount, power);
        p = damage;
        damage->SetCondition(1, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1), 0, (u8)user->Base()->GetMind() - 5);
        break;
    }
    case 0x29: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, amount, power);
        p = damage;
        damage->SetCondition(4, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1), 0, (u8)user->Base()->GetMind() - 5);
        break;
    }
    case 0x1E: {
        PhenomenonDamage* damage = new PhenomenonDamageNormal(1, amount, power);
        p = damage;
        damage->mDeathResist = (u8)user->Base()->GetAgility();
        break;
    }
    case 0x33:
        p = new PhenomenonDamageNormal(1, amount, power);
        flags |= kRandomVsSentinels;
        break;
    default:
        p = new PhenomenonDamageNormal(1, amount, power);
        break;
    }
    p->SetCritical(crit);
    p->mDamageFlags = flags;
    return p;
}

void SItem::OnHit(SCreature* owner, SCreature* target, PhenomenonResult* result) {
    if (owner->GetStatus()->mState == 0x21) {
        switch (mId) {
        case 0x30:
            AddClamped(owner->GetCharge(), 0.2f * result->mDamage, 0, 100);
            ((SWeapon*)this)->SendCharge(owner);
            break;
        case 0x31:
            AddClamped(owner->GetCharge(), 0.2f * result->mDamage, 0, 100);
            ((SWeapon*)this)->SendCharge(owner);
            break;
        }
    }
}

u8 SWeapon::Finish(SCreature* user, int arg) {
    switch (mId) {
    case 0x30:
        *user->GetCharge() = 0;
        SendCharge(user);
        break;
    case 0x31:
        *user->GetCharge() = 0;
        SendCharge(user);
        break;
    }
    return 0;
}

Phenomenon* SWeapon::MakePhenomenon(SCreature* user, SCreature* target) {
    Phenomenon* p = 0;
    switch (mId) {
    case 0x17:
        p = new PhenomenonHealHp(100, VariantB(0x9A, user->mModelId));
        break;
    case 0x21:
        p = new PhenomenonHealHp(150, VariantB(0x9A, user->mModelId));
        break;
    case 0x30:
        if (*user->GetCharge() != 0) {
            p = new PhenomenonHealHp(*user->GetCharge(), VariantB(0x9A, user->mModelId));
        }
        break;
    case 0x31:
        if (*user->GetCharge() != 0) {
            p = new PhenomenonHealPow(*user->GetCharge());
        }
        break;
    case 0x33:
        if (mDevilForm) {
            p = new PhenomenonDevilVeil((s8)DrainPlayers(user, 0, 0), 0);
        } else {
            p = new PhenomenonDeath(100000, VariantB(0x97, user->mModelId));
        }
        break;
    }
    return p;
}

void SWeapon::SendCharge(SCreature* owner) {
#ifdef MODULE_SERVER
    owner->mZone->Touch();
    int charge = *owner->GetCharge();
    u16 id = owner->mId;
#else
    u16 id;
    int charge;
    owner->mZone->Touch();
    charge = *owner->GetCharge();
    id = owner->mId;
#endif
    if (BeginHostMsg(0x215)) {
        HostWriteU16(id);
        HostWriteSize(charge);
        EndHostMsg();
    }
}

SWeapon::~SWeapon() {}

static int AddClamped(int* value, int add, int lo, int hi) {
    int v = *value + add;
    if (add < 0) {
        if (v < lo) {
            v = lo;
        }
    } else if (v > hi) {
        v = hi;
    }
    *value = v;
    return *value;
}
