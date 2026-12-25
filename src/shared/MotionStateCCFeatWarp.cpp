// The "warp" feat (alone and client): the caster warps out (swell, then a
// column of light), moves to the target point on frame 21 and warps back
// in there, as in MotionStateCCWarpOut/WarpIn.
#include "game/StateCC.h"

extern "C" double pow(double, double);
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sFeatWarpUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};

class MotionStateCCFeatWarp : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();
    virtual void ShowMessage(CCreature* owner);

    /* 0x3F4 */ s16 mFrame;
    /* 0x3F8 */ f32 mScaleX;
    /* 0x3FC */ f32 mScaleY;
    /* 0x400 */ f32 mScaleZ;
};

void MotionStateCCFeatWarp::Enter(CCreature* owner) {
    mFrame = 0;
    mScaleX = mScaleY = mScaleZ = 1.0f;
    PlaySoundAtPosition(0x128, owner->GetPosition(), 0x54, 0, 1);
}

void MotionStateCCFeatWarp::Update(CCreature* owner) {
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    if (mFrame >= 35) {
        owner->ToIdleMotion();
        return;
    }
    if (mFrame < 6) {
        mScaleX = mScaleZ = mScaleZ + 0.05f * mFrame;
    } else if (mFrame < 21) {
        mScaleX = mScaleZ *= 0.7f;
        mScaleY += 0.5f;
    } else if (mFrame == 21) {
        const ActionTarget& target = mTargets[0];
        owner->mPos.x = target.mMove.mPos[0];
        owner->mPos.y = target.mMove.mPos[1];
        f32 shrink = pow(0.7f, 10.0);
        mScaleX = mScaleZ = 1.2f * shrink;
        mScaleY = 6.0f;
        PlaySoundAtPosition(0x127, owner->GetPosition(), 0x55, 0, 1);
    } else if (mFrame < 31) {
        mScaleX = mScaleZ = mScaleZ / 0.7f;
        mScaleY -= 0.5f;
    } else if (mFrame < 35) {
        mScaleX = mScaleZ = mScaleZ - 0.05f;
    }
    owner->mModel->SetScale3(mScaleX, mScaleY, mScaleZ);
    mFrame++;
}

void MotionStateCCFeatWarp::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mModel->SetScale(1.0f);
}

void MotionStateCCFeatWarp::ShowMessage(CCreature* owner) {
    const ActionTarget& target = mTargets[0];
    MotionStateCCreature* state = owner->mMotions.Current();
    u8 keep = state ? state->Unk18() : 0;
    if (!keep) {
        owner->mPos.x = target.mMove.mPos[0];
        owner->mPos.y = target.mMove.mPos[1];
    }
}

int MotionStateCCFeatWarp::GetId() {
    return 0x13;
}

int MotionStateCCFeatWarp::Unk18() {
    return 1;
}
