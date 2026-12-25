// The golem "ace" jumps out (alone and client): after a delay it leaps from
// one point to another over 45 frames, spinning and growing from half
// size, with an effect and a sound at the start.
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/Effect.h"

extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// main.dol's angle wrapper (game/angle.cpp).
struct Angle {
    f32 value;
    Angle(f32 v) : value(v) {}
    Angle& operator+=(f32 d);
};

// Unreferenced in this unit; kept as in the original.
static const u32 sGolemAceOutUnk[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};
static const EffectSpec sJumpSpec = {0x5CE, 0, 0, 1.0f, 0, 1, 0, 0, 1, 1};

class MotionStateCCGolemAceOut : public MotionStateCCreature {
public:
    MotionStateCCGolemAceOut(const Vec2& from, const Vec2& to, s16 delay);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();

    /* 0x04 */ int mPhase;
    /* 0x08 */ Vec2 mFrom;
    /* 0x10 */ Vec2 mTo;
    /* 0x18 */ f32 mDx;
    /* 0x1C */ f32 mDy;
    /* 0x20 */ f32 mSpeed;
    /* 0x24 */ s16 mFrames;
};

MotionStateCCGolemAceOut::MotionStateCCGolemAceOut(const Vec2& from, const Vec2& to, s16 delay) {
    mFrom = from;
    mTo = to;
    mFrames = delay;
    mPhase = 0;
}

void MotionStateCCGolemAceOut::Update(CCreature* owner) {
    switch (mPhase) {
    case 0:
        mFrames--;
        int frames = mFrames;
        if ((s16)frames > 0) {
            break;
        }
        if ((s16)frames != 0) {
            break;
        }
        {
            owner->mFlags36D &= ~1;
            EffectSpec spec = sJumpSpec;
            DropIfDead(new (4) EffectCCr(&spec, owner));
            PlaySoundAtPosition(0x9C, owner->GetPosition(), 100, 0, 1);
            mPhase = 1;
            mDx = (mTo.x - mFrom.x) / 45.0f;
            mDy = (mTo.y - mFrom.y) / 45.0f;
            mFrames = 45;
            mSpeed = 0.05f * (mFrames / 2);
        }
        break;
    case 1:
        if (owner->mMover.mActive) {
            owner->ToIdleMotion();
            break;
        }
        {
            Angle facing(owner->mFacing);
            Angle& turned = facing += -0.5235988f;
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = turned.value;
            }
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing2E8 = owner->mFacing;
            }
        }
        owner->mPos.x += mDx;
        owner->mPos.y += mDy;
        owner->mModel->SetScale(0.5f + (f32)(45 - mFrames) / 90.0f);
        owner->mHeight = mSpeed + owner->mHeight;
        mSpeed -= 0.05f;
        if (--mFrames == 0) {
            owner->ToIdleMotion();
        }
        break;
    }
}

void MotionStateCCGolemAceOut::Enter(CCreature* owner) {
    owner->mFlags21 &= ~0x10;
    owner->mFlags22 &= ~4;
    owner->mFlags36D |= 1;
    owner->mPos.x = mFrom.x;
    owner->mPos.y = mFrom.y;
    owner->mHeight = 0.0f;
    owner->mWarpCount++;
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
}

void MotionStateCCGolemAceOut::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mHeight = 0.0f;
    owner->mPos.x = mTo.x;
    owner->mPos.y = mTo.y;
    owner->mModel->SetScale(1.0f);
    if (owner->mType & 0x20) {
        owner->OnLanded();
    }
    owner->mWarpCount--;
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
}

int MotionStateCCGolemAceOut::GetId() {
    return 0x11;
}

int MotionStateCCGolemAceOut::Unk18() {
    return 1;
}
