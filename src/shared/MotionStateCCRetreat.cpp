// A creature retreats (alone and client): after a delay it hops back to a
// point over 15 frames in an arc, with a sound; ShowMessage snaps it there
// unless its current motion state says otherwise.
#include "game/StateCC.h"

extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sRetreatUnk[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};

class MotionStateCCRetreat : public MotionStateCCreature {
public:
    MotionStateCCRetreat(const Vec2& to, const f32& facing, s16 delay);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();
    virtual void ShowMessage(CCreature* owner);

    /* 0x04 */ f32 mX;
    /* 0x08 */ f32 mY;
    /* 0x0C */ f32 mFacing;
    /* 0x10 */ f32 mSpeed;
    /* 0x14 */ f32 mDx;
    /* 0x18 */ f32 mDy;
    /* 0x1C */ int mPhase;
    /* 0x20 */ s16 mFrame;
    /* 0x22 */ s16 mDelay;
};

MotionStateCCRetreat::MotionStateCCRetreat(const Vec2& to, const f32& facing, s16 delay) {
    mX = to.x;
    mY = to.y;
    mFacing = facing;
    mDelay = delay;
}

void MotionStateCCRetreat::Enter(CCreature* owner) {
    if (owner->mType == 0x4011) {
        HANG();
    }
    if (owner->mType == 0x4012) {
        HANG();
    }
    owner->mWarpCount++;
    mPhase = 0;
    mFrame = 0;
}

void MotionStateCCRetreat::Exit(CCreature* owner) {
    owner->mHeight = 0.0f;
    owner->mPos.x = mX;
    owner->mPos.y = mY;
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = mFacing;
    }
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing2E8 = owner->mFacing;
    }
    owner->mWarpCount--;
}

void MotionStateCCRetreat::Update(CCreature* owner) {
    switch (mPhase) {
    case 0:
        mFrame++;
        if (mFrame >= mDelay) {
            mPhase = 1;
            mFrame = 0;
            owner->mMover.Stop(owner);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = mFacing;
            }
            owner->mHeight = 0.0f;
            mSpeed = 1.3333334f;
            mDx = (mX - owner->mPos.x) / 15.0f;
            mDy = (mY - owner->mPos.y) / 15.0f;
            PlaySoundAtPosition(0x11E, owner->GetPosition(), 100, 0, 1);
        }
        break;
    case 1:
        if (owner->mMover.mActive) {
            owner->ToIdleMotion();
            break;
        }
        owner->mHeight = mSpeed + owner->mHeight;
        mSpeed -= 0.17777778f;
        owner->mPos.x += mDx;
        owner->mPos.y += mDy;
        mFrame++;
        if (mFrame >= 15.0f) {
            owner->ToIdleMotion();
        }
        break;
    }
}

void MotionStateCCRetreat::ShowMessage(CCreature* owner) {
    MotionStateCCreature* state = owner->mMotions.Current();
    u8 keep = state ? state->Unk18() : 0;
    if (!keep) {
        owner->mHeight = 0.0f;
        owner->mPos.x = mX;
        owner->mPos.y = mY;
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = mFacing;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
    }
}

int MotionStateCCRetreat::GetId() {
    return 0x1F;
}

int MotionStateCCRetreat::Unk18() {
    return 1;
}
