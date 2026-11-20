// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/Random.h"

// A spell's damage: a base, a part scaled by the owner's mind and a random
// spread (placeholder names).
struct SpellPower {
    u16 mBase;
    u16 mMind;
    u16 mRandom;
};

struct SpellPowerEntry {
    u8 mId;
    SpellPower mPower;
};

class STechniqueSpellFire : public STechnique {
public:
    STechniqueSpellFire(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, u8 flag);
    Phenomenon* MakePhenomenon(SCreature* owner, u8 middle);
    u16 Power(SCreature* owner, u8 middle);
    static const SpellPower* FindPower(int id);
    int Rate(SCreature* owner, u8 flag);
};

static const SpellPowerEntry sPower[6] = {
    {0xB5, {0x19, 0x40, 0x05}},
    {0xB6, {0x46, 0x96, 0x0A}},
    {0xB7, {0x78, 0xDC, 0x10}},
    {0xB8, {0x16, 0x30, 0x08}},
    {0xB9, {0x64, 0xC8, 0x0C}},
    {0xF1, {0x46, 0x32, 0x14}},
};

// Asks the target and frees the phenomenon.
static inline int WouldReceiveOnce(SCreature* target, SCreature* owner, int id, Phenomenon* p, u8 flag) {
    int result = target->WouldReceive(owner, id, p, flag ? 1 : 0);
    delete p;
    return result;
}

STechniqueSpellFire::STechniqueSpellFire(TechniqueParam& param) : STechnique(param) {}

void STechniqueSpellFire::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x77, owner->unk2);
}

void STechniqueSpellFire::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueSpellFire::MakePhenomenon(SCreature* owner, u8 middle) {
    u16 amount = Power(owner, middle);
    return new PhenomenonFire(2, amount, VariantB(0x77, owner->unk2));
}

// The damage: the base, the mind-scaled part and a random spread, at least 0.
// An inline (its parameters are evaluated right to left, which gives the
// original's load order and registers).
static inline int SpellDamage(int base, u8 mind, int scale, int range, u8 middle) {
    int value = base + mind * scale / 0xFF + fn_8001AB7C(&lbl_801ACAA4, -range, range, middle);
    return value & ~(value >> 31);
}

u16 STechniqueSpellFire::Power(SCreature* owner, u8 middle) {
    const SpellPower* power = FindPower(mId);
    return SpellDamage(power->mBase, owner->Base()->GetMind(), power->mMind, power->mRandom, middle);
}

const SpellPower* STechniqueSpellFire::FindPower(int id) {
    for (int i = 0; i < 6; i++) {
        if (id == sPower[i].mId) {
            return &sPower[i].mPower;
        }
    }
    HANG();
}

int STechniqueSpellFire::V20(SCreature* owner, SCreature* target, u8 flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner, 1);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}

int STechniqueSpellFire::Rate(SCreature* owner, u8 flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (unk_145B70.cpp; placeholder).
int RateSpellFire(SCreature* owner, int id, SCreature* target, u8 flag) {
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    param.mTarget = target->mId;
    STechniqueSpellFire technique(param);
    return technique.Rate(owner, flag);
}
