// STechniqueFeatCancel and the PhenomenonDummy result it sends (the unit is
// named after the phenomenon's RTTI string). Placeholder names.
#include "game/STechnique.h"
#include "game/StateS.h"

static inline int ActionStateId(SCreature* c) {
    return c->mActionStates.mCurrent ? c->mActionStates.mCurrent->GetId() : 0;
}

// Cancels what the target is doing (halt, a spell, a guard).
class STechniqueFeatCancel : public STechnique {
public:
    STechniqueFeatCancel(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    void Cancel(SCreature* owner);

    /* 0x10 */ u8 mApplied;
};

STechniqueFeatCancel::STechniqueFeatCancel(int id, int kind, u16 target) : STechnique(id, kind, target) {
    mApplied = 0;
}

void STechniqueFeatCancel::Execute(SCreature* owner, s16* time) {
    *time = 0xF;
    if (mApplied) {
        if (ActionStateId(owner) != 8) {
            HANG();
        }
        Cancel(owner);
    } else {
        Broadcast(owner);
    }
}

void STechniqueFeatCancel::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    mApplied = 1;
    StateSCreatureDoAction* state = (StateSCreatureDoAction*)owner->mActionStates.mCurrent;
    state->mPhase = 0;
    state->mWait = VariantB(0x33, owner->unk2);
    PhenomenonDummy phenomenon;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&phenomenon, &result, owner);
    msg->Add(&result);
}

void STechniqueFeatCancel::Cancel(SCreature* owner) {
    SCreature* target = owner->mZone->Find(mTarget);
    switch (mId) {
    case 0x65:
        target->Halt(1, 1);
        break;
    case 0x66:
        target->StopSpell(1);
        break;
    case 0x67:
        if (target->unk4A) {
            target->StopGuard(1);
        } else if ((int)target->mState40 != 0) {
            target->StopState40(1);
        }
        break;
    default:
        HANG();
    }
}

Phenomenon* PhenomenonDummy::Clone() const {
    return new PhenomenonDummy(*this);
}

int PhenomenonDummy::GetId() {
    return 0;
}
