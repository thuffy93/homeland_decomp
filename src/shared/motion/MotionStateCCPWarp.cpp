// A player warps to a point (alone and client): rises for 10 frames,
// moves and turns at the top, then sinks back down for 10 frames.
#include "game/StateCC.h"
#include "game/StateCCP.h"

class MotionStateCCPWarp : public MotionStateCCreature {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    void Arrive(CCreature* owner) {
        owner->mPos.x = mX;
        owner->mPos.y = mY;
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = mFacing;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
    }

    /* 0x04 */ f32 mX;
    /* 0x08 */ f32 mY;
    /* 0x0C */ f32 mFacing;
    /* 0x10 */ f32 mSpeed;
    /* 0x14 */ int mTimer;
};

void MotionStateCCPWarp::Enter(CCreature* owner) {
    owner->mHeight = 0.0f;
    mSpeed = 0.0f;
    mTimer = 20;
    owner->mWarpCount++;
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
}

void MotionStateCCPWarp::Exit(CCreature* owner) {
    owner->mHeight = 0.0f;
    Arrive(owner);
    owner->mWarpCount--;
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
}

void MotionStateCCPWarp::Update(CCreature* owner) {
    if (--mTimer < 0) {
        owner->ToIdleMotion();
        return;
    }
    if (mTimer > 10) {
        mSpeed -= 0.07f;
        owner->mHeight = mSpeed + owner->mHeight;
        return;
    }
    if (mTimer == 10) {
        Arrive(owner);
    }
    mSpeed += 0.07f;
    owner->mHeight -= mSpeed;
}

int MotionStateCCPWarp::GetId() {
    return 0x1B;
}
