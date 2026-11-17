// A creature jumps to a point (alone and client): a parabola that peaks a
// given height above the higher end and lands after a number of frames;
// for the local player the camera moves to the landing point meanwhile.
// NONMATCHING: Enter: the camera focus height adds (ground + offset) with the
// operands the other way round (fadds f1, f1, f30).
#include "game/StateCC.h"
#include "game/Camera.h"

extern "C" double __frsqrte(double);
extern "C" void fn_80008E84(Vec3* out, const Vec2* in);  // (x, 0, y) from a Vec2
extern "C" Vec2* fn_80008738(Vec2* out, const Vec3* in); // (x, z) of a Vec3
f32 GroundYAt(const Vec2* pos);                          // fn_3_21318 (placeholder)

// Unreferenced in this unit; kept as in the original.
static const u32 sJumpUnk[2] = {0xEBEBEBE6, 0x10101010};

// sqrtf with literal Newton constants (see MotionStateCCYMove.cpp).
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

static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

class MotionStateCCJump : public MotionStateCCreature {
public:
    MotionStateCCJump(f32 height, s16 frames, const Vec2& to);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();

    /* 0x04 */ f32 mPeak;
    /* 0x08 */ s16 mFrames;
    /* 0x0C */ Vec3 mTo;
    /* 0x18 */ f32 mVx;
    /* 0x1C */ f32 mVy;
    /* 0x20 */ f32 mVz;
    /* 0x24 */ f32 mGravity;
};

MotionStateCCJump::MotionStateCCJump(f32 height, s16 frames, const Vec2& to) {
    mPeak = height;
    mFrames = frames;
    fn_80008E84(&mTo, &to);
    if (mFrames <= 0) {
        HANG();
    }
    mTo.y = gCamera.GetField()->GroundY(&mTo, -50.0f);
}

void MotionStateCCJump::Enter(CCreature* owner) {
    owner->SnapToGround();
    Vec3 from = owner->GetPosition();
    Vec3 to = mTo;
    mVx = (to.x - from.x) / mFrames;
    mVz = (to.z - from.z) / mFrames;
    f32 top = mPeak + Max(from.y, to.y);
    f32 rise = top - from.y;
    f32 ratio = SqrtF((rise - (to.y - from.y)) / rise);
    f32 t = mFrames / (1.0f + ratio);
    mVy = 2.0f * rise / t;
    mGravity = -mVy / t;
    CameraFollow* follow = &gCamera.mFollow;
    if (owner->mType == 0x4011 && follow->mHeld == 0) {
        f32 z = to.z;
        f32 height = follow->mHeight;
        Vec2 xz;
        Vec3 focus(to.x, GroundYAt(fn_80008738(&xz, &to)) + height, z);
        follow->MoveTo(&focus, mFrames - 1, -1);
    }
}

void MotionStateCCJump::Update(CCreature* owner) {
    if (owner->mMoving) {
        owner->ToIdleMotion();
        return;
    }
    if (--mFrames > 0) {
        Vec3 pos = owner->GetPosition();
        Vec3 next = pos;
        next.x += mVx;
        next.z += mVz;
        next.y += mVy + 0.5f * mGravity;
        mVy = mVy + mGravity;
        Vec2 xz;
        fn_80008738(&xz, &next);
        owner->mPos.x = xz.x;
        owner->mPos.y = xz.y;
        owner->mHeight = next.y - owner->GroundY();
    } else {
        owner->ToIdleMotion();
    }
}

void MotionStateCCJump::Exit(CCreature* owner) {
    Vec2 xz;
    fn_80008738(&xz, &mTo);
    owner->mPos.x = xz.x;
    owner->mPos.y = xz.y;
    owner->mHeight = mTo.y - owner->GroundY();
    CameraFollow* follow = &gCamera.mFollow;
    if (owner->mType == 0x4011 && follow->mHeld == 0) {
        follow->Follow(owner, &follow->mFocus, 0, 0);
    }
}

int MotionStateCCJump::GetId() {
    return 2;
}

int MotionStateCCJump::Unk18() {
    return 1;
}
