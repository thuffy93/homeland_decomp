// A creature warps out (alone and client): it swells for 6 frames, then
// thins into a column of light and vanishes, with a sound/effect at its
// position.
#include "game/StateCC.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sWarpOutUnk[2] = {0xEBEBEBE6, 0x10101010};

class MotionStateCCWarpOut : public MotionStateCCreature {
public:
    MotionStateCCWarpOut(int motion);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x04 */ s16 mFrame;
    /* 0x08 */ f32 mScaleX;
    /* 0x0C */ f32 mScaleY;
    /* 0x10 */ f32 mScaleZ;
    /* 0x14 */ int mMotion; // 0xFF = none
};

MotionStateCCWarpOut::MotionStateCCWarpOut(int motion) {
    mMotion = motion;
}

void MotionStateCCWarpOut::Enter(CCreature* owner) {
    mFrame = 0;
    mScaleX = mScaleY = mScaleZ = 1.0f;
    if (mMotion != 0xFF) {
        CreatureEffect(owner, mMotion, 2, 0, 0, 0, 1);
    }
    PlaySoundAtPosition(0x128, owner->GetPosition(), 0x54, 0, 1);
}

void MotionStateCCWarpOut::Update(CCreature* owner) {
    if (mFrame >= 21) {
        owner->ToIdleMotion();
        return;
    }
    if (mFrame < 6) {
        mScaleX = mScaleZ = mScaleZ + 0.05f * mFrame;
    } else {
        mScaleX = mScaleZ *= 0.7f;
        mScaleY += 0.5f;
    }
    owner->mModel->SetScale3(mScaleX, mScaleY, mScaleZ);
    mFrame++;
}

void MotionStateCCWarpOut::Exit(CCreature* owner) {
    owner->mFlags21 |= 0x10;
    owner->mFlags22 |= 4;
    owner->mModel->SetScale(1.0f);
    if (mMotion != 0xFF) {
        owner->StopMotionEffect();
    }
}

int MotionStateCCWarpOut::GetId() {
    return 7;
}
