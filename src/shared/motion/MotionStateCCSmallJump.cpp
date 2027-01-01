// A small jump (alone and client): after a delay the creature hops to a
// point over 20 frames in an arc, fading out as it goes (unless condition
// slot 3 is 5); ShowMessage snaps it there unless its current motion state
// says otherwise.
#include "game/StateCC.h"
#include "game/StateCCP.h"

extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sSmallJumpUnk[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};

class MotionStateCCSmallJump : public MotionStateCCreature {
public:
    MotionStateCCSmallJump(const Vec2& to, const f32& facing, s16 delay);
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

MotionStateCCSmallJump::MotionStateCCSmallJump(const Vec2& to, const f32& facing, s16 delay) {
    mX = to.x;
    mY = to.y;
    mFacing = facing;
    mDelay = delay;
}

void MotionStateCCSmallJump::Enter(CCreature* owner) {
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
    owner->mWarpCount++;
    mPhase = 0;
    mFrame = 0;
}

void MotionStateCCSmallJump::Exit(CCreature* owner) {
    owner->mHeight = 0.0f;
    owner->mPos.x = mX;
    owner->mPos.y = mY;
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = mFacing;
    }
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing2E8 = owner->mFacing;
    }
    owner->mModel->SetColor(0, &COLOR_WHITE);
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
    owner->mWarpCount--;
}

void MotionStateCCSmallJump::Update(CCreature* owner) {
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
            mSpeed = 3.0f;
            mDx = (mX - owner->mPos.x) / 20.0f;
            mDy = (mY - owner->mPos.y) / 20.0f;
            PlaySoundAtPosition(0x11E, owner->GetPosition(), 100, 0, 1);
        }
        break;
    case 1:
        if (owner->mMover.mActive) {
            owner->ToIdleMotion();
            break;
        }
        owner->mHeight = mSpeed + owner->mHeight;
        mSpeed -= 0.3f;
        owner->mPos.x += mDx;
        owner->mPos.y += mDy;
        if (owner->mShownCondition.mSlots[3] != 5) {
            int alpha = 0xFF - mFrame * 16;
            if (alpha < 0) {
                alpha = 0;
            }
            Color color(0xFF, 0xFF, 0xFF, alpha);
            owner->mModel->SetColor(1, &color);
        }
        mFrame++;
        if (mFrame >= 20.0f) {
            owner->ToIdleMotion();
        }
        break;
    }
}

void MotionStateCCSmallJump::ShowMessage(CCreature* owner) {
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

int MotionStateCCSmallJump::GetId() {
    return 0x1E;
}

int MotionStateCCSmallJump::Unk18() {
    return 1;
}
