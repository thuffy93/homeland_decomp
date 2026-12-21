// Walking through a waypoint: done once it is within a step, or after being
// stuck for a while. Placeholder names.
#include "game/SCreature.h"

extern "C" {
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
}

class MoveAlgorithmMoveVia : public MoveAlgorithm {
public:
    MoveAlgorithmMoveVia(SCreature* owner, const Vec2* point);
    virtual void Enter();
    virtual void Update();
    virtual void Exit();
    virtual int V14();

    /* 0x18 */ Vec2 mPoint;
    /* 0x20 */ s16 mStuck;
};

MoveAlgorithmMoveVia::MoveAlgorithmMoveVia(SCreature* owner, const Vec2* point) : MoveAlgorithm(owner) {
    mPoint = *point;
}

void MoveAlgorithmMoveVia::Enter() {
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

void MoveAlgorithmMoveVia::Update() {
    f32 distance;
    f32 facing;
    f32 angle;
    f32 dir;
    u32 frames = mOwner->mZone->mFrames;
    f32 step = (f32)frames * mOwner->Base()->WalkSpeed(0);
    f32 dist = Vec2Distance(&mOwner->mPos, &mPoint);
    distance = dist;
    bool passing = step > dist;
    fn_800087E0(&dir, &mOwner->mPos, &mPoint);
    facing = dir;
    SCreature* owner = mOwner;
    if (owner->V54(owner->mZone, step, &facing, &angle, &distance, 2, 0)) {
        MoveBy(&angle, distance);
        if (distance < 0.1f) {
            mStuck++;
        } else {
            mStuck = 0;
        }
    } else {
        mStuck++;
    }
    if (passing || step > Vec2Distance(&mOwner->mPos, &mPoint) || mStuck > 10) {
        ToNull();
    }
}

void MoveAlgorithmMoveVia::Exit() {}

int MoveAlgorithmMoveVia::V14() {
    return 7;
}
