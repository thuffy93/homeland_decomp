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

// Turns the owner toward a creature (unless its facing is locked).
static inline void FaceToward(SCreature* owner, SCreature* target) {
    if (target) {
        Vec2* to = &target->mPos;
        if (owner->mPos != *to) {
            f32 angle;
            fn_800087E0(&angle, &owner->mPos, to);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = angle;
            }
        }
    }
}

void StateSMonsterMissSwing::Act(SCreature* owner) {
    SCreature* target = (SCreature*)owner->mZone->FindObject(mTarget);
    if (target) {
        FaceToward(owner, target);
        owner->mZone->Touch();
#ifdef MODULE_SERVER
        u16 targetId;
        u16 id;
        id = owner->mId;
        targetId = mTarget;
#else
        u16 id;
        u16 targetId;
        targetId = mTarget;
        id = owner->mId;
#endif
        if (BeginHostMsg(0x26A)) {
            HostWriteU16(id);
            HostWriteU16(targetId);
            EndHostMsg();
        }
    }
    mTimer = VariantB(0, owner->mModelId);
}

int StateSMonsterMissSwing::GetId() {
    return 0xF;
}
