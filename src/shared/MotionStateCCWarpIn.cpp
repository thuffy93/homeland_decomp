// A creature warps in (alone and client): starts as a thin column of light
// and widens back to normal size over 14 frames, with a sound/effect at its
// position.
#include "game/StateCC.h"

extern "C" double pow(double, double);
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sWarpInUnk[2] = {0xEBEBEBE6, 0x10101010};

class MotionStateCCWarpIn : public MotionStateCCreature {
public:
    MotionStateCCWarpIn();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x04 */ s16 mFrame;
    /* 0x08 */ f32 mScaleX;
    /* 0x0C */ f32 mScaleY;
    /* 0x10 */ f32 mScaleZ;
};

MotionStateCCWarpIn::MotionStateCCWarpIn() {}

void MotionStateCCWarpIn::Enter(CCreature* owner) {
    mFrame = 0;
    f32 shrink = pow(0.7f, 10.0);
    mScaleX = mScaleZ = 1.2f * shrink;
    mScaleY = 6.0f;
    owner->mFlags21 &= ~0x10;
    owner->mFlags22 &= ~4;
    owner->mFlags36D |= 1;
    PlaySoundAtPosition(0x127, owner->GetPosition(), 0x55, 0, 1);
}

void MotionStateCCWarpIn::Update(CCreature* owner) {
    if (mFrame >= 14) {
        owner->ToIdleMotion();
        return;
    }
    if (mFrame < 10) {
        mScaleX = mScaleZ = mScaleZ / 0.7f;
        mScaleY -= 0.5f;
    } else {
        mScaleX = mScaleZ = mScaleZ - 0.05f;
    }
    owner->mModel->SetScale3(mScaleX, mScaleY, mScaleZ);
    owner->mFlags36D &= ~1;
    mFrame++;
}

void MotionStateCCWarpIn::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mModel->SetScale(1.0f);
}

int MotionStateCCWarpIn::GetId() {
    return 8;
}
