// A creature leaves in a cyclone (alone and client): a cyclone effect and
// sound, then from frame 64 it swells briefly and thins into a column.
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sCycloneOutUnk[2] = {0xEBEBEBE6, 0x10101010};
static const EffectSpec sCycloneSpec = {0x6AB, 0, 0, 1.0f, 0, 1, 0, 0, 0, 0};

class MotionStateCCCycloneOut : public MotionStateCCreature {
public:
    MotionStateCCCycloneOut();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x04 */ s16 mFrame;
    /* 0x08 */ f32 mScaleX;
    /* 0x0C */ f32 mScaleY;
    /* 0x10 */ f32 mScaleZ;
};

MotionStateCCCycloneOut::MotionStateCCCycloneOut() {}

void MotionStateCCCycloneOut::Enter(CCreature* owner) {
    mFrame = 0;
    mScaleX = mScaleY = mScaleZ = 1.0f;
    EffectSpec spec = sCycloneSpec;
    DropIfDead(new (4) EffectCCr(&spec, owner));
    PlaySoundAtPosition(0x105, owner->GetPosition(), 0x5F, 0, 1);
}

void MotionStateCCCycloneOut::Update(CCreature* owner) {
    if (mFrame >= 85) {
        owner->ToIdleMotion();
        return;
    }
    if (mFrame >= 64) {
        if (mFrame < 70) {
            mScaleX = mScaleZ += 0.05f;
        } else if (mFrame < 85) {
            mScaleX = mScaleZ *= 0.7f;
            mScaleY += 0.5f;
        } else {
            owner->mFlags36D |= 1;
        }
    }
    owner->mModel->SetScale3(mScaleX, mScaleY, mScaleZ);
    mFrame++;
}

void MotionStateCCCycloneOut::Exit(CCreature* owner) {
    owner->mFlags21 |= 0x10;
    owner->mFlags22 |= 4;
    owner->mModel->SetScale(1.0f);
}

int MotionStateCCCycloneOut::GetId() {
    return 0xD;
}
