// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateS.h"

void SendTechniqueAs(SCreature* owner, int id, TechniqueMsg* msg); // STechnique.cpp (placeholder)

static inline int StateIdOf(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

// Pays a technique's power (placeholder).
static inline void PayPower(CCreature* c, int cost) {
    c->AddPower(-cost);
}

// The zone-moving spells: the targets jump out of the zone.
class STechniqueSpellMove : public STechnique {
public:
    STechniqueSpellMove(TechniqueParam& param);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual void V18(SCreature* owner);
    virtual int V1C(SCreature* owner);
    Phenomenon* MakeJump(int id, const SCreature* owner, SCreature* target);

    /* 0x10 */ int mArg;    // the jump destination (kind 3)
    /* 0x14 */ s8 mStarted;
};

STechniqueSpellMove::STechniqueSpellMove(TechniqueParam& param) : STechnique(param) {
    mArg = param.mModel;
    mStarted = 0;
}

void STechniqueSpellMove::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    int id = mId;
    switch (id) {
    case 0x96:
        *time = VariantB(0x70, owner->mModelId);
        break;
    case 0xAE:
    case 0xE0:
    case 0xE1:
        *time = VariantB(0x84, owner->mModelId);
        break;
    }
    SendTechniqueAs(owner, id, &msg);
    mStarted = 1;
}

Phenomenon* STechniqueSpellMove::MakeJump(int id, const SCreature* owner, SCreature* target) {
    if (!owner->mZone) {
        HANG();
    }
    switch (id) {
    case 0x96:
        return new PhenomenonZoneJumpOut(3, 0, mArg);
    case 0xAE:
    case 0xE0:
        return new PhenomenonZoneJumpOut(0, 0, 0);
    case 0x8A:
        return new PhenomenonZoneJumpOut(1, 0, 0);
    case 0xE1:
        return new PhenomenonZoneJumpOut(2, 0, 0);
    default:
        HANG();
    }
}

void STechniqueSpellMove::V18(SCreature* owner) {
    if (mStarted) {
        TechniqueMsg msg;
        ApplyToTargets(owner, &msg, 0x1E);
    }
}

void STechniqueSpellMove::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    if (target && StateIdOf(target) != 2 && !target->mAbsentFlags) {
        owner->OnTechniqueTarget(target);
        Phenomenon* phenomenon = MakeJump(mId, owner, target);
        if (phenomenon) {
            target->ReceiveTechnique(owner, mId, phenomenon, &result);
            delete phenomenon;
            if (!(u8)owner->ReportFailure(&result)) {
                SAccountPlayer* player = AsAccountPlayer(owner);
                if (player) {
                    PayPower(owner->Base(), -(s16)V1C(owner));
                    player->SetJumpCost(V1C(owner));
                }
            }
        }
    }
}

int STechniqueSpellMove::V1C(SCreature* owner) {
    if (mTarget == 0xFFFF) {
        HANG();
    }
    SCreature* target = owner->mZone->Find(mTarget);
    if (target && StateIdOf(target) != 2) {
        PhenomenonZoneJumpOut* jump = (PhenomenonZoneJumpOut*)MakeJump(mId, owner, target);
        jump->mSource = owner;
        jump->mTarget = target;
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        jump->Check(&result);
        delete jump;
        if (result.mSuccess) {
            return 0;
        }
    }
    return STechnique::V1C(owner);
}
