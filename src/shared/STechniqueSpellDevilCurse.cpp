// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

class STechniqueSpellDevilCurse : public STechnique {
public:
    STechniqueSpellDevilCurse(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);
};

STechniqueSpellDevilCurse::STechniqueSpellDevilCurse(TechniqueParam& param) : STechnique(param) {}

u8 STechniqueSpellDevilCurse::CanUse(SCreature* owner, int arg) {
    return CanUseImpl(owner, arg, 8);
}

void STechniqueSpellDevilCurse::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    SCreature* target = owner->mZone->Find(mTarget);
    if (target) {
        ApplyTo(owner, target, &msg);
    }
    Send(owner, &msg);
    if (!target->Base()->IsUndead() || (target->mParams.mSlots[0xC] != 0x21 && owner != target)) {
        *time = VariantB(0x85, owner->mModelId);
    } else {
        *time = VariantB(0x86, owner->mModelId);
    }
}

void STechniqueSpellDevilCurse::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    Phenomenon* phenomenon = new PhenomenonDevilCurse();
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->ReceiveTechnique(owner, mId, phenomenon, &result);
    msg->Add(&result);
    delete phenomenon;
}
