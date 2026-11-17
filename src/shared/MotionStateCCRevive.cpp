// A creature revives (alone and client): shows the revive message, rises
// for 30 frames, then hovers; back to idle once it has life again.
#include "game/StateCC.h"

extern "C" double sin(double);
extern "C" const char* const gMsgRevive; // placeholder name

// Unreferenced in this unit; kept as in the original.
static const u32 sReviveUnk[2] = {0xEBEBEBE6, 0x10101010};

class MotionStateCCRevive : public MotionStateCCMES {
public:
    MotionStateCCRevive();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x98 */ f32 mFacing;
};

MotionStateCCRevive::MotionStateCCRevive() : MotionStateCCMES(0xE1) {
    mMotion = 0xCE;
}

void MotionStateCCRevive::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    mFacing = owner->mFacing;
}

void MotionStateCCRevive::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    owner->mHeight = 0.0f;
}

void MotionStateCCRevive::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == 0) {
        ShowMessage(owner);
    }
    if (frame <= 30) {
        owner->mHeight = 0.1f * frame;
    } else {
        f32 bob = sin(6.2831855f * (frame - 30) / 20.0f); // computed but unused
        owner->mHeight = 3.0f;
    }
    mPlayer.IsDone();
    if (owner->mHp > 0) {
        owner->ToIdleMotion();
    }
}

void MotionStateCCRevive::ShowMessage(CCreature* owner) {
    FloatText* text = &owner->mFloatText;
    text->ShowParamColored(gMsgRevive, gFloatTextColor);
}

int MotionStateCCRevive::GetId() {
    return 0x6B;
}
