// MotionStateCCAction: an action motion with targets (alone and client).
#include "game/StateCC.h"

MotionStateCCAction::MotionStateCCAction(const ActionTargetList* targets, const ActionParam* param, int motion,
                                         int mode)
    : MotionStateCCMES(motion) {
    mMode = mode;
    mTargets = *targets;
    mParam = *param;
}

ActionTargetList& ActionTargetList::operator=(const ActionTargetList& o) {
    ActionTargetArray::operator=(o);
    return *this;
}

ActionTargetArray& ActionTargetArray::operator=(const ActionTargetArray& o) {
    mCount = o.mCount;
    ActionTarget* dst = mItems;
    const ActionTarget* src = o.mItems;
    do {
        *dst = *src;
        dst++;
        src++;
    } while (dst < mItems + 30);
    return *this;
}

void MotionStateCCAction::Enter(CCreature* owner) {
    FaceTarget(owner);
    ApplyTargets(owner);
}

void MotionStateCCAction::FaceTarget(CCreature* owner) {
    f32 angle2;
    f32 angle1;
    MotionStateCCMES::Enter(owner);
    if (mMode != 0 && mTargets.mCount > 0 && !((Condition*)(owner->V4C()))->IsActionBlocked()) {
        CCreature* target = FindCreature(mTargets[0].mId);
        if (target && target != owner) {
            if (mMode == 1) {
                if (target) {
                    const Vec2& to = target->mPos;
                    if (owner->mPos != to) {
                        fn_800087E0(&angle1, &owner->mPos, &to);
                        if (!(owner->mFlags23 & 0x10)) {
                            owner->mFacing = angle1;
                        }
                    }
                }
            } else if (mMode == 2) {
                AngleBetween(&angle2, owner, target);
                if (!(owner->mFlags23 & 0x10)) {
                    owner->mFacing = angle2;
                }
                if (!(owner->mFlags23 & 0x10)) {
                    owner->mFacing2E8 = owner->mFacing;
                }
            }
        }
    }
}

void MotionStateCCAction::ApplyTargets(CCreature* owner) {
    int frame = mPlayer.GetFrame();
    for (int i = 0; i < mTargets.mCount; i++) {
        mTargets[i].Apply(owner, frame, &mParam);
    }
}

void MotionStateCCAction::ApplyDefault(CCreature* actor, ActionTargetArray* targets) {
    MotionPlayer player;
    player.Start(0x76, actor);
    ActionParam param = {1, 0x9C};
    int frame = player.GetFrame();
    (*targets)[0].Apply(actor, frame, &param);
    player.Stop();
}

int MotionStateCCAction::GetId() {
    return 0x18;
}
