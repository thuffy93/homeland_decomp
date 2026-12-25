// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Makes a copy of the target.
class STechniqueSpellDoppelganger : public STechnique {
public:
    STechniqueSpellDoppelganger(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
    Phenomenon* MakePhenomenon(SCreature* owner, int id, u8 middle);
};

void DoppelgangerDone(SCreature* owner);

STechniqueSpellDoppelganger::STechniqueSpellDoppelganger(TechniqueParam& param) : STechnique(param) {}

u8 STechniqueSpellDoppelganger::CanUse(SCreature* owner, int arg) {
    if (owner->mZone->IsFull() || owner->mNoWarp > 0) {
        return 0;
    }
    return CanUseImpl(owner, arg, 0);
}

void STechniqueSpellDoppelganger::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x87, owner->mModelId);
    owner->SetNoWarp(*(u16*)time, DoppelgangerDone);
}

// Called when the owner can warp again.
void DoppelgangerDone(SCreature* owner) {
    owner->OnEscaped();
}

void STechniqueSpellDoppelganger::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = MakePhenomenon(owner, mId, 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    delete phenomenon;
    msg->Add(&result);
}

Phenomenon* STechniqueSpellDoppelganger::MakePhenomenon(SCreature* owner, int id, u8 middle) {
    s16 kind;
    switch (id) {
    default:
        HANG();
    case 0xEE:
        kind = 2;
        break;
    case 0xEF:
        kind = 3;
        break;
    }
    return new PhenomenonDoppelganger(kind, VariantB(0x87, owner->mModelId));
}
