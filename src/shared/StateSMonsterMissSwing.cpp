// A monster swinging at a target that is not there: it turns toward it and
// the clients show the swing. Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"

StateSMonsterMissSwing::StateSMonsterMissSwing(SCreature* owner, u16 target) {
    mTarget = target;
    mKey.mActorId = owner->mId;
    mKey.mTargetId = 0xFFFF;
    mKey.mKind = 6;
}

void StateSMonsterMissSwing::Act(SCreature* owner) {
    SCreature* target = (SCreature*)owner->mZone->FindObject(mTarget);
    if (target) {
        Vec2* to = &target->mPos;
        if (target && owner->mPos != *to) {
            f32 angle;
            fn_800087E0(&angle, &owner->mPos, to);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = angle;
            }
        }
        owner->mZone->Touch();
        u16 id = owner->mId;
        u16 targetId = mTarget;
        if (BeginHostMsg(0x26A)) {
            HostWriteU16(id);
            HostWriteU16(targetId);
            EndHostMsg();
        }
    }
    mTimer = VariantB(0, owner->unk2);
}

int StateSMonsterMissSwing::GetId() {
    return 0xF;
}
