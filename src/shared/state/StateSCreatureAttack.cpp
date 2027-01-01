// A plain attack on the target. Placeholder names.
#include "game/StateS.h"
#include "game/STechnique.h"
#include "game/HostMsg.h"
#include "game/ManualMsgSender.h"

#include "shared/technique/STechniqueDirectAttack.inc"

f32 ReachDistance(CCreature* a, CCreature* b); // alone 0x1E3F4

class StateSCreatureAttack : public StateSCreatureDoAction {
public:
    StateSCreatureAttack(SCreature* owner, u16 target);
    virtual int GetId();
    virtual bool IsBlocked(SCreature* owner);
    virtual void Act(SCreature* owner);
};

StateSCreatureAttack::StateSCreatureAttack(SCreature* owner, u16 target) {
    mKey.mActorId = owner->mId;
    mKey.mTargetId = target;
    mKey.mKind = sAttackKind.mKind;
    mKey.mArg = sAttackKind.mArg;
}

bool StateSCreatureAttack::IsBlocked(SCreature* owner) {
    if (StateSCreatureDoAction::IsBlocked(owner)) {
        return 1;
    }
    if (IsTargetGone(owner)) {
        return 1;
    }
    SCreature* target = owner->mZone->Find(mKey.mTargetId);
    if (!target) {
        HANG();
    }
    if (((u8*)owner->V4C())[1] == 1) {
        if (ReachDistance(owner->Base(), target->Base()) > 4.0f && !target->CanGuard()) {
            return 1;
        }
    } else if (!owner->V64(target)) {
        return 1;
    }
    return 0;
}

// Takes the power an attack costs, if the owner has it.
static inline void PayAttackCost(SCreature* owner) {
    if (owner->Base()->mPower >= (s16)AttackCost(owner->mRank, (u8)owner->mLevel)) {
        ((CCreature*)owner)->AddPower(-(s16)AttackCost(owner->mRank, (u8)owner->mLevel));
    }
}

// Message 0x1B4: an attack and its result.
static inline void SendAttack(u16 id, u16 target, s16 power, TechniqueMsg& msg) {
    u8* data = msg.mWriter.Begin();
    u32 size = msg.mWriter.Size();
    if (BeginHostMsg(0x1B4)) {
        HostWriteU16(id);
        HostWriteU16(target);
        HostWriteS16(power);
        HostWriteSize(size);
        HostWriteData(data, size);
        EndHostMsg();
    }
}

static inline s16 PowerOf(const SCreature* c) { return c->mPower; }

void StateSCreatureAttack::Act(SCreature* owner) {
    s16 motion;
    s16 time;
    s16 stun;
    SCreature* target = (SCreature*)owner->mZone->FindObject(mKey.mTargetId);
    if (!target) {
        HANG();
    }
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->AttackTimes(&motion, &time);
    PhenomenonDamage* phenomenon = owner->MakeAttack(time, 1, 0, 0);
    target->Receive(phenomenon, &result, owner);
    delete phenomenon;
    PayAttackCost(owner);
    SItem* weapon = PlayerEquipped((SAccountPlayer*)owner, 0);
    if (weapon) {
        weapon->OnHit(owner, target, &result);
    }
    TechniqueMsg msg;
    msg.Add(&result);
    owner->mZone->Touch();
    SendAttack(owner->Base()->GetId(), mKey.mTargetId, PowerOf(owner), msg);
    if (ResultHit(&result)) {
        target->OnAttacked(owner, motion, &stun, result.mDamage);
        time = MaxS16(time, stun);
    }
    if (owner->mActionStates.Cur() != this) {
        return;
    }
    mTimer = time;
}

int StateSCreatureAttack::GetId() {
    return 4;
}
