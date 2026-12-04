// A plain attack on the target. Placeholder names.
// NONMATCHING: Act (99%): register allocation only (the original gives the
// message data/size and the block pointer the top registers).
// Batch 58: the 0x1B4 message as an inline Send1B4(id, targetId, power, &msg)
// with data/size inside reaches 99.75/99.65; then only the AttackCost
// skill/base temps miss (the original needs them interleaved: id > skill >
// targetId > base > power in allocation order). Tried on top: AttackCost
// through wrappers (depth 2), a local AttackCost copy with s32/mask/int
// level/return forms, the message one level deeper, autowrap.py.
// Batch 59 (on top of Send1B4): skill read into named locals before each
// AttackCost, the cost or the owner's power as named locals, and the message
// data as a plain mBegin field into a named local (the StateHit fix; 99.62).
// In the original skill/base can't reuse r30/r29 (msg/data), so they must
// interfere with or be coloured after those; ours reuse them.
#include "game/StateS.h"
#include "game/STechnique.h"
#include "game/HostMsg.h"
#include "game/ManualMsgSender.h"

#include "shared/STechniqueDirectAttack.inc"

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

void StateSCreatureAttack::Act(SCreature* owner) {
    u32 size;
    u8* data;
    s16 motion;
    s16 time;
    s16 stun;
    u16 targetId;
    s16 power;
    u16 id;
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
    if (owner->Base()->mPower >= (s16)AttackCost(owner->mSkill20, (u8)owner->unk14)) {
        ((CCreature*)owner)->AddPower(-(s16)AttackCost(owner->mSkill20, (u8)owner->unk14));
    }
    SItem* weapon = PlayerEquipped((SAccountPlayer*)owner, 0);
    if (weapon) {
        weapon->OnHit(owner, target, &result);
    }
    TechniqueMsg msg;
    msg.Add(&result);
    owner->mZone->Touch();
    data = msg.mWriter.Begin();
    size = msg.mWriter.Size();
    power = owner->mPower;
    id = owner->mId;
    targetId = mKey.mTargetId;
    if (BeginHostMsg(0x1B4)) {
        HostWriteU16(id);
        HostWriteU16(targetId);
        HostWriteS16(power);
        HostWriteSize(size);
        HostWriteData(data, size);
        EndHostMsg();
    }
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
