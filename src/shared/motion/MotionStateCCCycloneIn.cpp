// A creature arrives in a cyclone (alone and client): it starts as a thin
// column and widens back to normal over 22 frames, with a persistent
// cyclone effect and a sound.
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" double pow(double, double);
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sCycloneInUnk[2] = {0xEBEBEBE6, 0x10101010};
static const EffectSpec sCycloneSpec = {0x6AB, 0, 0, 1.0f, 0, 1, 0, 0, 0, 0};

class MotionStateCCCycloneIn : public MotionStateCCreature {
public:
    MotionStateCCCycloneIn();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x04 */ s16 mFrame;
    /* 0x08 */ f32 mScaleX;
    /* 0x0C */ f32 mScaleY;
    /* 0x10 */ f32 mScaleZ;
};

MotionStateCCCycloneIn::MotionStateCCCycloneIn() {}

void MotionStateCCCycloneIn::Enter(CCreature* owner) {
    mFrame = 0;
    f32 shrink = pow(0.7f, 15.0);
    mScaleX = mScaleZ = 1.3f * shrink;
    mScaleY = 8.5f;
    owner->mFlags21 &= ~0x10;
    owner->mFlags22 &= ~4;
    owner->mFlags36D |= 1;
    owner->mModel->SetScale(1.0f);
    EffectSpec spec = sCycloneSpec;
    EffectCCr* cyclone = new (4) EffectCCr(&spec, owner);
    if (cyclone && !cyclone->mAlive) {
        delete cyclone;
        cyclone = 0;
    }
    if (cyclone) {
        cyclone->mPersist = 1;
    }
    PlaySoundAtPosition(0x105, owner->GetPosition(), 0x5F, 0, 1);
}

void MotionStateCCCycloneIn::Update(CCreature* owner) {
    if (mFrame >= 85) {
        owner->ToIdleMotion();
        return;
    }
    bool scaled = false;
    if (mFrame >= 1) {
        if (mFrame < 16) {
            scaled = true;
            owner->mFlags36D &= ~1;
            mScaleX = mScaleZ = mScaleZ / 0.7f;
            mScaleY -= 0.5f;
        } else if (mFrame < 22) {
            scaled = true;
            mScaleX = mScaleZ = mScaleZ - 0.05f;
        }
    }
    if (scaled) {
        owner->mModel->SetScale3(mScaleX, mScaleY, mScaleZ);
    }
    mFrame++;
}

void MotionStateCCCycloneIn::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mModel->SetScale(1.0f);
}

int MotionStateCCCycloneIn::GetId() {
    return 0xE;
}
