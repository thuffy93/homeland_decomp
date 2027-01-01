// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// The healing techniques: HP from the owner's mind (or a full heal).
class STechniqueSpellHealLife : public STechnique {
public:
    STechniqueSpellHealLife(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    Phenomenon* MakePhenomenon(SCreature* owner, int id);
    s16 Time(SCreature* owner);
};

int HealAmount(int id, SCreature* owner, u8 middle);

STechniqueSpellHealLife::STechniqueSpellHealLife(TechniqueParam& param) : STechnique(param) {}

void STechniqueSpellHealLife::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = Time(owner);
}

void STechniqueSpellHealLife::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, mId);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueSpellHealLife::MakePhenomenon(SCreature* owner, int id) {
    int amount = HealAmount(id, owner, 0);
    if (amount != 0xBB8) {
        return new PhenomenonHealHp(amount, Time(owner));
    }
    return new PhenomenonHealHpComplete(Time(owner));
}

s16 STechniqueSpellHealLife::Time(SCreature* owner) {
    switch (mId) {
    case 0x82:
        return VariantB(0x5B, owner->mModelId);
    case 5:
    case 6:
    case 7:
    case 0xA1:
        return VariantB(0x3D, owner->mModelId);
    case 8:
    case 9:
        return VariantB(0x3E, owner->mModelId);
    case 0xB3:
    case 0xB4:
        return VariantB(0x81, owner->mModelId);
    default:
        return VariantB(0x89, owner->mModelId);
    }
}

// How much a healing technique heals (0xBB8: completely).
int HealAmount(int id, SCreature* owner, u8 middle) {
    int amount;
    switch (id) {
    case 0xB0:
        amount = SpellDamage(0x30, owner->Base()->GetMind(), 0x43, 5, middle);
        break;
    case 0xB3:
        amount = SpellDamage(0x78, owner->Base()->GetMind(), 0xAF, 0xF, middle);
        break;
    case 0xB1:
        amount = SpellDamage(0x82, owner->Base()->GetMind(), 0xAF, 0xA, middle);
        break;
    case 5:
        amount = SpellDamage(0x2A, owner->Base()->GetMind(), 0x14F, 0xA, middle);
        break;
    case 8:
        amount = SpellDamage(0x3C, owner->Base()->GetMind(), 0x1A4, 0x14, middle);
        break;
    case 6:
    case 0xA1:
        amount = SpellDamage(0xAA, owner->Base()->GetMind(), 0x15E, 0x14, middle);
        break;
    case 9:
        amount = SpellDamage(0x78, owner->Base()->GetMind(), 0x1C2, 0x14, middle);
        break;
    case 0x82:
        amount = owner->Base()->GetMaxHp() / 4 + fn_8001A938(&gRandom, 0, 0x32);
        break;
    case 0xB2:
        amount = SpellDamage(0xEB, owner->Base()->GetMind(), 0x10E, 0x14, middle);
        break;
    case 0xB4:
        amount = SpellDamage(0xB4, owner->Base()->GetMind(), 0x10E, 0x19, middle);
        break;
    case 7:
        return 0xBB8;
    }
    return amount >= 999 ? 999 : amount;
}

// The amount for the AI (TechniqueRates145B70.cpp; placeholder).
int HealLifeAmount(SCreature* owner, int id) {
    return HealAmount(id, owner, 1);
}
