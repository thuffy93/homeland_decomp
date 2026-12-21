// A clone made by the "divide" feat (alone and client): hidden until its
// frame, then it appears at the leader and walks to its own spot.
#include "game/StateCC.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" f32 Vec2Distance(const Vec2* from, const Vec2* to);           // distance
extern "C" void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // move along an angle

void MotionStateCCDivideMove::Enter(CCreature* owner) {
    owner->mFlags36D |= 1;
    owner->mModel->SetVisible(0);
    owner->mMover.Stop(owner);
    CCreature* leader = FindCreature(mLeader);
    if (!leader) {
        HANG();
    }
    mFrom = leader->mPos;
}

void MotionStateCCDivideMove::Update(CCreature* owner) {
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    if (mFrame == mAppear) {
        owner->mFlags36D &= ~1;
        owner->mModel->SetVisible(1);
        CreatureEffect(owner, 8, 2, 1, 0, 0x1E, 1);
        CCreature* leader = FindCreature(mLeader);
        if (leader) {
            mFrom = leader->mPos;
        }
        owner->mPos = mFrom;
    } else if (mFrame > mAppear && mSteps >= 1) {
        f32 dir;
        f32 angle;
        fn_800087E0(&angle, &owner->mPos, &mTo);
        dir = angle;
        StepAlongAnglePtr(&owner->mPos, &dir, Vec2Distance(&owner->mPos, &mTo) / mSteps);
        mSteps--;
    }
    mFrame++;
}

void MotionStateCCDivideMove::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mModel->SetVisible(1);
}

int MotionStateCCDivideMove::GetId() {
    return 0x50;
}
