// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: MakePhenomenon (97%): the range and the info pointer swap
// registers, the cold phenomenon's conversion temporaries take new stack
// slots (frame 0xC0, not 0xB0), and the model ID is loaded after GetMind.
#include "game/HostRodata.h"
#include "game/STechnique.h"
#include "game/StateCC.h"

// The damage (an inline: the conversions are its own temporaries).
static inline int FrostDamage(f32 base, u8 mind, f32 scale, u16 range, u8 middle) {
    int value = (int)base + mind * (int)scale / 0xFF + RandomRangeOrMiddle(&lbl_801ACAA4, -range, range, middle);
    return value & ~(value >> 31);
}

// The frost spells: cold damage from the owner's mind, and a chance of a
// condition.
class STechniqueSpellFrost : public STechnique {
public:
    STechniqueSpellFrost(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    Phenomenon* MakePhenomenon(SCreature* owner, int id, u8 middle);
    int Rate(SCreature* owner, bool flag);
};

STechniqueSpellFrost::STechniqueSpellFrost(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueSpellFrost::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x7C, owner->unk2);
}

void STechniqueSpellFrost::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, mId, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
}

#pragma push
#pragma opt_propagation off
Phenomenon* STechniqueSpellFrost::MakePhenomenon(SCreature* owner, int id, u8 middle) {
    u16 range;
    AttackInfo info;
    f32 base;
    f32 mind;
    f32 condition;
    switch (id) {
    default:
        HANG();
    case 0xC4:
        base = 40.0f;
        mind = 96.0f;
        condition = 0.01f;
        range = 10;
        info = AttackInfo(0xF0, 10, 0, 0, 0, 0);
        break;
    case 0xC5:
        base = 60.0f;
        mind = 140.0f;
        condition = 0.02f;
        range = 10;
        info = AttackInfo(0xF0, 5, 0x14A, 1, 0, 0);
        break;
    case 0xC6:
        base = 115.0f;
        mind = 193.0f;
        condition = 0.03f;
        range = 10;
        info = AttackInfo(0xF0, 3, 0x14A, 1, 0, 0);
        break;
    case 0xC7:
        base = 68.0f;
        mind = 150.0f;
        condition = 0.04f;
        range = 10;
        info = AttackInfo(0xF0, 10, 0, 0, 0, 0);
        break;
    case 0xC8:
        base = 90.0f;
        mind = 200.0f;
        condition = 0.05f;
        range = 10;
        info = AttackInfo(0xF0, 5, 0x14A, 1, 0, 0);
        break;
    }
    int amount = FrostDamage(base, owner->Base()->GetMind(), mind, range, middle);
    return new PhenomenonCold(2, amount, VariantB(0x7C, owner->unk2), condition * (u8)owner->Base()->GetMind(), info);
}
#pragma pop

int STechniqueSpellFrost::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner, mId, 1);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}

int STechniqueSpellFrost::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateSpellFrost(SCreature* owner, int id, SCreature* target, bool flag) {
    u16 targetId = 0xFFFF;
    if (target) {
        targetId = target->mId;
    }
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    STechniqueSpellFrost technique(id, gTechniqueInfo[id].mClass, targetId);
    return technique.Rate(owner, flag);
}
