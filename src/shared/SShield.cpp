// Shields: their effects when the owner guards, and their uses. Placeholder
// names.
// NONMATCHING (server only, 98.6%): OnGuard: the original keeps the new
// PhenomenonCondition in r27 and copies it into p (r26, shared with damage);
// ours coalesces them. Alone matched once the 0x1BA message became an inline
// with size as mCur - data (batch 58). Tried for server: `p = 0` up front.
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/STechnique.h"
#include "game/HostMsg.h"

// Drains the experience of the players around (SCreature.cpp; placeholder).
int DrainPlayers(SCreature* c, u8 a, u8 b);

SShield::SShield(int id) : SEquipment(id) {}

bool SShield::Use(SCreature* user, int* arg, u16 target, s16* time) {
    if (mId == 0x55) {
        DrainPlayers(user, 1, 0);
        *time = VariantB(0x99, user->unk2);
        UseAndSend(user, arg, target, 0);
    } else {
        SEquipment::Use(user, arg, target, time);
    }
    return 0;
}

void SShield::OnEquip(SCreature* owner, u8 on, bool notify) {
    SEquipment::OnEquip(owner, on, notify);
    SEquipSlots* slots = owner->GetEquipSlots();
    if (!slots) {
        HANG();
    }
    if (on) {
        slots->mShield = this;
    } else {
        slots->mShield = 0;
    }
}

static inline void Send1BA(SCreature* o, TechniqueMsg* m, s16 power) {
    u16 id = o->mId;
    u8* data = m->mWriter.Begin();
    u32 size = m->mWriter.mCur - data;
    if (BeginHostMsg(0x1BA)) {
        HostWriteU16(id);
        HostWriteS16(power);
        HostWriteSize(size);
        HostWriteData(data, size);
        EndHostMsg();
    }
}

void SShield::OnGuard(SCreature* owner, SCreature* attacker, s16 power, int a, int damage) {
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Phenomenon* p;
    switch (mId) {
    case 0x42:
        p = new PhenomenonDamageNormal(0, 0.6f * damage, power);
        attacker->Receive(p, &result, 0);
        break;
    case 0x48:
        p = new PhenomenonCondition(1, 0, (u8)owner->Base()->GetMind() - 5, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
        attacker->Receive(p, &result, 0);
        break;
    case 0x4D: {
        if (owner->mHp <= 0) {
            return;
        }
        PhenomenonHealPow* heal = new PhenomenonHealPow(0.15f * damage);
        heal->unk12 = 1;
        p = heal;
        owner->Receive(p, &result, 0);
        break;
    }
    case 0x41:
        p = new PhenomenonCondition(4, 0, (u8)owner->Base()->GetMind() - 5, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
        attacker->Receive(p, &result, 0);
        break;
    default:
        return;
    }
    if (p) {
        delete p;
        TechniqueMsg msg;
        msg.Add(&result);
        owner->mZone->Touch();
        Send1BA(owner, &msg, power);
    }
}

static inline int HealAmount(int mind, int r) {
    int amount = mind * 180 / 255 + r + 75;
    return amount < 0 ? 0 : amount;
}

Phenomenon* SShield::MakePhenomenon(SCreature* user, SCreature* target) {
    Phenomenon* p = 0;
    switch (mId) {
    case 0x4A: {
        int mind = (u8)user->Base()->GetMind();
        int amount = mind * 180 / 255 + RandomRangeOrMiddle(&lbl_801ACAA4, -30, 30, 0);
        amount += 75;
        amount = amount < 0 ? 0 : amount;
        p = new PhenomenonHealHp(amount, VariantB(0x9B, user->unk2));
        break;
    }
    case 0x40:
        p = new PhenomenonCondition(3, 0, (u8)user->Base()->GetMind() - 5, AttackInfo(0xF0, 3, 0x14A, 4, 0x1A4, 1));
        break;
    case 0x44:
        p = new PhenomenonTemporaryAddAgi(0.75f * (f32)user->Base()->GetBaseAgility(), 30.0f * (12.0f + 10.0f * ((f32)(u8)user->Base()->GetMind() / 255.0f)));
        break;
    case 0x52:
        p = new PhenomenonTemporaryAddInt((f32)user->Base()->GetBaseMind(), 30.0f * (12.0f + 10.0f * ((f32)(u8)user->Base()->GetMind() / 255.0f)));
        break;
    case 0x47:
        p = new PhenomenonTemporaryAddStr(0.85f * (f32)user->Base()->GetBaseForce(), 30.0f * (12.0f + 10.0f * ((f32)(u8)user->Base()->GetMind() / 255.0f)));
        break;
    case 0x55:
        if (target->mActive49) {
            p = new PhenomenonRevivalAbsolute(VariantB(0x99, user->unk2));
        } else {
            p = new PhenomenonHealHpComplete(VariantB(0x99, user->unk2));
        }
        break;
    }
    return p;
}

SShield::~SShield() {}
