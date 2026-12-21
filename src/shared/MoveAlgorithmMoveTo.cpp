// Walking to a point at the creature's walking speed, going around
// obstacles; gives up after being stuck for a few frames. Placeholder names.
#include "game/SCreature.h"

extern "C" {
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
}

class MoveAlgorithmMoveTo : public MoveAlgorithm {
public:
    MoveAlgorithmMoveTo(SCreature* owner, const Vec2* point);
    virtual void Enter();
    virtual void Update();
    virtual void Exit();
    virtual int V14();

    /* 0x18 */ Vec2 mPoint;
    /* 0x20 */ s16 mStuck;
};

MoveAlgorithmMoveTo::MoveAlgorithmMoveTo(SCreature* owner, const Vec2* point) : MoveAlgorithm(owner) {
    mPoint = *point;
}

void MoveAlgorithmMoveTo::Enter() {
    SCreature* owner = mOwner;
    if (owner->mPos != mPoint) {
        f32 angle;
        fn_800087E0(&angle, &owner->mPos, &mPoint);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
    }
    mStuck = 0;
}

void MoveAlgorithmMoveTo::Update() {
    f32 dist = Vec2Distance(&mOwner->mPos, &mPoint);
    f32 distance = dist;
    if (dist <= 0.5f) {
        mOwner->mPos = mPoint;
        mOwner->StartAction();
        ToNull();
    } else {
        f32 facing;
        f32 angle;
        f32 dir;
        u32 frames = mOwner->mZone->mFrames;
        f32 step = (f32)frames * mOwner->Base()->WalkSpeed(0);
        fn_800087E0(&dir, &mOwner->mPos, &mPoint);
        facing = dir;
        if (step > distance) {
            step = distance;
        }
        SCreature* owner = mOwner;
        if (owner->V54(owner->mZone, step, &facing, &angle, &distance, 2, 0)) {
            MoveBy(&angle, distance);
            if (facing != angle) {
                mStuck++;
            } else {
                mStuck = 0;
            }
        } else {
            mStuck++;
        }
        if (mStuck > 5) {
            mOwner->StartAction();
            ToNull();
        }
    }
}

void MoveAlgorithmMoveTo::Exit() {}

int MoveAlgorithmMoveTo::V14() {
    return 6;
}
