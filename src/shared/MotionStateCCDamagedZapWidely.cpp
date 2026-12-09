// A creature is hit by a wide zap (alone and client): like Damaged, plus an
// optional knockback and the model flashing white/black every two frames.
// NONMATCHING: Enter: the original schedules "mr r3" before the lha of the
// knockback frames (one swapped pair). An empty `if (owner && owner && owner) {}`
// before the call (permuter) matches, perhaps a compiled-out assertion; local
// copies, an inline wrapper and comparison forms do not.
#include "game/StateCC.h"
#include "game/StateCCP.h"

void MotionEffectStart(int motion, CCreature* creature); // fn_3_5AC60 (placeholder)
void MotionEffectSound(int motion, CCreature* creature); // fn_3_5AD54 (placeholder)

class MotionStateCCDamagedZapWidely : public MotionStateCCMES {
public:
    MotionStateCCDamagedZapWidely(int motion, int damage, int reaction, s16 knockFrames, f32 knock, f32 knockPower);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);
    void ShowDamage(CCreature* owner);

    /* 0x98 */ int mDamage;
    /* 0x9C */ int mReaction; // 0x21 = none
    /* 0xA0 */ f32 mKnock;    // 0 = no knockback
    /* 0xA4 */ f32 mKnockPower;
    /* 0xA8 */ s16 mKnockFrames;
};

MotionStateCCDamagedZapWidely::MotionStateCCDamagedZapWidely(int motion, int damage, int reaction, s16 knockFrames,
                                                             f32 knock, f32 knockPower)
    : MotionStateCCMES(motion) {
    mDamage = damage;
    mReaction = reaction;
    mKnock = knock;
    mKnockPower = knockPower;
    mKnockFrames = knockFrames;
}

void MotionStateCCDamagedZapWidely::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    owner->mMover.mPaused = 1;
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
    if (0.0f != mKnock) {
        owner->Knockback(1, mKnockFrames, mKnock, mKnockPower);
    }
    owner->mHeight = 1.0f;
    ShowDamage(owner);
}

void MotionStateCCDamagedZapWidely::Update(CCreature* owner) {
    Color color;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    switch (mPlayer.mCurFrame % 4) {
    case 0:
    case 1:
        color = COLOR_WHITE;
        break;
    case 2:
    case 3:
        color = COLOR_BLACK;
        break;
    }
    owner->mModel->SetColor(1, &color);
    MotionStateCCMES::Update(owner);
}

void MotionStateCCDamagedZapWidely::Exit(CCreature* owner) {
    mPlayer.Stop();
    owner->mMover.mPaused = 0;
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
    owner->mModel->SetColor(0, &COLOR_WHITE);
    owner->mHeight = 0.0f;
}

void MotionStateCCDamagedZapWidely::ShowMessage(CCreature* owner) {
    ShowDamage(owner);
    MotionEffectStart(mMotion, owner);
    MotionEffectSound(mMotion, owner);
}

void MotionStateCCDamagedZapWidely::ShowDamage(CCreature* owner) {
    owner->mFloatText.ShowNumber(mDamage, 7);
    if (mReaction != 0x21) {
        owner->mCondition.Play(mReaction, 0);
    }
}

int MotionStateCCDamagedZapWidely::GetId() {
    return 0x69;
}
