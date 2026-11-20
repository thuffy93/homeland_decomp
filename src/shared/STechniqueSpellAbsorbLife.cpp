// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

class STechniqueSpellAbsorbLife : public STechnique {
public:
    STechniqueSpellAbsorbLife(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, u8 flag);
    void Apply(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    Phenomenon* MakePhenomenon(SCreature* owner, u8 middle) const;
    int Rate(SCreature* owner, bool flag);
};

// Asks the target and frees the phenomenon.
static inline int WouldReceiveOnce(SCreature* target, SCreature* owner, int id, Phenomenon* p, u8 flag) {
    int result = target->WouldReceive(owner, id, p, flag ? 1 : 0);
    delete p;
    return result;
}

STechniqueSpellAbsorbLife::STechniqueSpellAbsorbLife(TechniqueParam& param) : STechnique(param) {}

void STechniqueSpellAbsorbLife::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    if (mTarget != 0xFFFF) {
        SCreature* target = owner->mZone->Find(mTarget);
        Apply(owner, target, &msg);
    } else {
        HANG();
    }
    Send(owner, &msg);
    *time = VariantB(0x89, owner->unk2);
}

void STechniqueSpellAbsorbLife::Apply(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}

Phenomenon* STechniqueSpellAbsorbLife::MakePhenomenon(SCreature* owner, u8 middle) const {
    int amount;
    switch (mId) {
    case 0xC9:
        amount = SpellDamage(0x2D, owner->Base()->GetMind(), 0x5A, 0xF, middle);
        break;
    case 0xCA:
        amount = SpellDamage(0x3C, owner->Base()->GetMind(), 0x78, 0x1E, middle);
        break;
    default:
        HANG();
    }
    return new PhenomenonAbsorbLife(amount);
}

int STechniqueSpellAbsorbLife::V20(SCreature* owner, SCreature* target, u8 flag) {
    Phenomenon* phenomenon = MakePhenomenon(owner, 1);
    return WouldReceiveOnce(target, owner, mId, phenomenon, flag);
}

int STechniqueSpellAbsorbLife::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (unk_145B70.cpp; placeholder).
int RateSpellAbsorbLife(SCreature* owner, int id, SCreature* target, bool flag) {
    TechniqueParam param;
    param.mId = id;
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    param.mKind = gTechniqueInfo[id].mClass;
    param.mTarget = target->mId;
    STechniqueSpellAbsorbLife technique(param);
    return technique.Rate(owner, flag);
}
