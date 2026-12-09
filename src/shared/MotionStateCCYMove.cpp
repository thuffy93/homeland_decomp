// NONMATCHING: the constructor (one lis scheduled differently) and Update
// (float register order around the height update).
// A creature moves vertically to a height (alone and client) on a
// ballistic arc: given a launch speed and gravity, Enter solves for the
// number of frames (if not given) and the speed that lands on time.
#include "game/StateCC.h"

extern "C" double __frsqrte(double);

// sqrtf with the Newton constants as literals (pooled with this unit's
// other constants, unlike the MSL inline's static locals).
static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

// Unreferenced in this unit; kept as in the original.
static const u32 sYMoveUnk[2] = {0xEBEBEBE6, 0x10101010};

class MotionStateCCYMove : public MotionStateCCreature {
public:
    MotionStateCCYMove(f32 height, s16 frames, u8 loop, int motion, f32 speed, f32 gravity);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();

    /* 0x04 */ f32 mHeight;
    /* 0x08 */ s16 mFrames; // < 0: solve from the speed
    /* 0x0A */ s8 mLoop;
    /* 0x0C */ int mMotion;
    /* 0x10 */ f32 mSpeed;
    /* 0x14 */ f32 mGravity;
};

MotionStateCCYMove::MotionStateCCYMove(f32 height, s16 frames, u8 loop, int motion, f32 speed, f32 gravity) {
    mHeight = height;
    mFrames = frames;
    mLoop = loop;
    mMotion = motion;
    mSpeed = speed;
    mGravity = gravity;
}

void MotionStateCCYMove::Enter(CCreature* owner) {
    owner->SnapToGround();
    f32 rise = mHeight - owner->GroundHeight();
    if (mFrames < 0) {
        f32 disc = mSpeed * mSpeed - 2.0f * mGravity * -rise;
        if (!(disc >= 0.0f)) {
            HANG();
        }
        f32 t1 = (-mSpeed + SqrtF(disc)) / mGravity;
        f32 t2 = (-mSpeed - SqrtF(disc)) / mGravity;
        if (t1 >= 0.0f) {
            mFrames = t1;
        }
        if (t2 >= 0.0f) {
            if (mFrames < 0 || t2 < mFrames) {
                mFrames = t2;
            }
        }
        if (!(mFrames >= 0.0f)) {
            HANG();
        }
    }
    mSpeed = 0.0f;
    if (0.0f != mFrames) {
        mSpeed = rise / mFrames - 0.5f * (mGravity * mFrames);
    }
}

void MotionStateCCYMove::Update(CCreature* owner) {
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    if (--mFrames > 0) {
        f32 gravity;
        f32 speed;
        gravity = mGravity;
        speed = mSpeed;
        f32 h = owner->mHeight + (speed + 0.5f * gravity);
        mSpeed = speed + gravity;
        owner->mHeight = h;
    } else {
        owner->ToIdleMotion();
    }
}

void MotionStateCCYMove::Exit(CCreature* owner) {
    owner->mHeight = mHeight;
    if (mLoop) {
        owner->PlayLoopMotion(mMotion);
    }
}

int MotionStateCCYMove::GetId() {
    return 3;
}

int MotionStateCCYMove::Unk18() {
    return 1;
}
