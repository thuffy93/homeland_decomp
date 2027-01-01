// A creature is dropped in (alone and client): it falls from above,
// growing from half size, for a number of frames.
#include "game/StateCC.h"
#include "game/StateCCP.h"

int DropFrames(int n); // fn_3_130C4 (placeholder)
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

class MotionStateCCDroped : public MotionStateCCreature {
public:
    MotionStateCCDroped();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();

    /* 0x4 */ f32 mSpeed;
    /* 0x8 */ s16 mFrames;
};

MotionStateCCDroped::MotionStateCCDroped() {}

void MotionStateCCDroped::Update(CCreature* owner) {
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    int total = DropFrames(10);
    owner->mFlags36D &= ~1;
    owner->mModel->SetScale(0.5f + (f32)(total - mFrames) / (f32)(total * 2));
    owner->mHeight = mSpeed + owner->mHeight;
    mSpeed -= 0.25f;
    if (--mFrames == 0) {
        owner->ToIdleMotion();
    }
}

void MotionStateCCDroped::Enter(CCreature* owner) {
    owner->mFlags21 &= ~0x10;
    owner->mFlags22 &= ~4;
    owner->mFlags36D |= 1;
    owner->mHeight = 0.0f;
    mFrames = DropFrames(10);
    mSpeed = 0.25f * (mFrames / 2);
    PlaySoundAtPosition(0xFD, owner->GetPosition(), 100, 0, 1);
    owner->mWarpCount++;
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
}

void MotionStateCCDroped::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mHeight = 0.0f;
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

int MotionStateCCDroped::GetId() {
    return 0x12;
}

int MotionStateCCDroped::Unk18() {
    return 1;
}
