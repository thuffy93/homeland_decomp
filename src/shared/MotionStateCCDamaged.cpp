// A creature takes damage (alone and client): plays the hurt motion, shows
// the damage number and plays its reaction as it starts.
#include "game/StateCC.h"
#include "game/StateCCP.h"

void MotionEffectStart(int motion, CCreature* creature); // fn_3_5AC60 (placeholder)
void MotionEffectSound(int motion, CCreature* creature); // fn_3_5AD54 (placeholder)

class MotionStateCCDamaged : public MotionStateCCMES {
public:
    MotionStateCCDamaged(int motion, int damage, int reaction);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);
    void ShowDamage(CCreature* owner);

    /* 0x98 */ int mDamage;
    /* 0x9C */ int mReaction; // 0x21 = none
};

MotionStateCCDamaged::MotionStateCCDamaged(int motion, int damage, int reaction) : MotionStateCCMES(motion) {
    mDamage = damage;
    mReaction = reaction;
}

void MotionStateCCDamaged::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    owner->mMover.mPaused = 1;
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
    ShowDamage(owner);
}

void MotionStateCCDamaged::Exit(CCreature* owner) {
    mPlayer.Stop();
    owner->mMover.mPaused = 0;
    if (owner->mType == 0x4011 || owner->mType == 0x4012) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
}

void MotionStateCCDamaged::ShowMessage(CCreature* owner) {
    ShowDamage(owner);
    MotionEffectStart(mMotion, owner);
    MotionEffectSound(mMotion, owner);
}

void MotionStateCCDamaged::ShowDamage(CCreature* owner) {
    owner->mFloatText.ShowNumber(mDamage, 7);
    if (mReaction != 0x21) {
        owner->mCondition.Play(mReaction, 0);
    }
}

int MotionStateCCDamaged::GetId() {
    return 0x61;
}
