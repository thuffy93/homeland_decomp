// A creature is blown away (alone and client): after a delay it shows the
// damage and reaction, then (optionally) slides to a point over a number
// of frames, facing a given way.
#include "game/StateCC.h"
#include "game/StateCCP.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" f32 Vec2Distance(const Vec2* from, const Vec2* to);           // distance
extern "C" void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // move along an angle

class MotionStateCCBlown : public MotionStateCCreature {
public:
    MotionStateCCBlown(s8 move, const Vec2& to, const f32& facing, s16 frames, s8 showDamage, s16 damage,
                       u8 reaction, s16 delay);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();
    virtual void ShowMessage(CCreature* owner);

    /* 0x04 */ s8 mMove;
    /* 0x08 */ Vec2 mTo;
    /* 0x10 */ f32 mFacing;
    /* 0x14 */ s16 mFrames;
    /* 0x16 */ s8 mShowDamage;
    /* 0x18 */ s16 mDamage;
    /* 0x1A */ u8 mReaction; // 0x21 = none
    /* 0x1C */ int mPhase;
    /* 0x20 */ s16 mCount;
    /* 0x22 */ s16 mDelay;
};

MotionStateCCBlown::MotionStateCCBlown(s8 move, const Vec2& to, const f32& facing, s16 frames, s8 showDamage,
                                       s16 damage, u8 reaction, s16 delay) {
    mMove = move;
    mTo = to;
    mFacing = facing;
    mFrames = frames;
    mShowDamage = showDamage;
    mDamage = damage;
    mReaction = reaction;
    mDelay = delay;
    if (!mMove) {
        mFrames = 0;
    }
    if (mFrames < 0) {
        HANG();
    }
}

void MotionStateCCBlown::Enter(CCreature* owner) {
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
    owner->mWarpCount++;
    mPhase = 0;
    mCount = 0;
}

void MotionStateCCBlown::Exit(CCreature* owner) {
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
    owner->mWarpCount--;
    if (mMove) {
        owner->mPos.x = mTo.x;
        owner->mPos.y = mTo.y;
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = mFacing;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
    }
    owner->StopMotionEffect();
}

void MotionStateCCBlown::Update(CCreature* owner) {
    switch (mPhase) {
    case 0:
        mCount++;
        if (mCount >= mDelay) {
            mPhase = 1;
            mCount = 0;
            owner->mMover.Stop(owner);
            if (mShowDamage) {
                owner->mFloatText.ShowNumber(mDamage, 7);
                if (mReaction != 0x21) {
                    owner->mCondition.Play(mReaction, 0);
                }
            }
            CreatureEffect(owner, 5, 2, 1, 0, 0, 1);
        }
        break;
    case 1:
        if (owner->mMover.mActive) {
            owner->ToIdleMotion();
            break;
        }
        if (mFrames <= 0) {
            owner->ToIdleMotion();
            break;
        }
        if (mMove) {
            f32 dir;
            f32 angle;
            fn_800087E0(&angle, &owner->mPos, &mTo);
            dir = angle;
            StepAlongAnglePtr(&owner->mPos, &dir, Vec2Distance(&owner->mPos, &mTo) / mFrames);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing2E8 = mFacing;
            }
        }
        mFrames--;
        break;
    }
}

void MotionStateCCBlown::ShowMessage(CCreature* owner) {
    MotionStateCCreature* state = owner->mMotions.Current();
    u8 keep = state ? state->Unk18() : 0;
    if (!keep) {
        owner->mPos.x = mTo.x;
        owner->mPos.y = mTo.y;
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = mFacing;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
    }
}

int MotionStateCCBlown::GetId() {
    return 0x1D;
}

int MotionStateCCBlown::Unk18() {
    return 1;
}
