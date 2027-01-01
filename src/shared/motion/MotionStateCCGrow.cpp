// A creature grows (alone and client): the model pulses for 45 frames, then
// steps toward the new size, flickering between two sizes on alternate
// frames. Also holds MotionStateCCMES's empty ShowMessage.
#include "game/StateCC.h"

extern "C" double sin(double);

// Unreferenced in this unit; kept as in the original.
static const u32 sGrowUnk[2] = {0xEBEBEBE6, 0x10101010};

class MotionStateCCGrow : public MotionStateCCMES {
public:
    MotionStateCCGrow(f32 scale);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x98 */ f32 mScale;
};

MotionStateCCGrow::MotionStateCCGrow(f32 scale) : MotionStateCCMES(0xD4) {
    mScale = scale;
}

void MotionStateCCGrow::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
}

void MotionStateCCGrow::Update(CCreature* owner) {
    int cur = mPlayer.CurFrame();
    s16 frame = cur;
    if (cur < 45) {
        f32 scale = 1.0 + 0.25 * sin(3.1415927f * (50.0 * frame / 180.0));
        owner->mModel->SetScale(scale);
    } else {
        static s8 sFlip = 0;
        f32 t = (f32)(mPlayer.mCurFrame - 45);
        t /= (f32)(mPlayer.GetLength() - 45);
        if (sFlip) {
            owner->mModel->SetScale(1.0 + 3.0 * t * (mScale - 1.0));
        } else {
            owner->mModel->SetScale(1.0 + t * (mScale - 1.0));
        }
        sFlip = 1 - sFlip;
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCGrow::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    owner->mModel->SetScale(mScale);
}

int MotionStateCCGrow::GetId() {
    return 5;
}

void MotionStateCCMES::ShowMessage(CCreature* owner) {}
