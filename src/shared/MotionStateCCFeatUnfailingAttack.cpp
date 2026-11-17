// The "unfailing attack" feat (alone and client): technique 0x18, motion
// 0x1D; its first target is triggered on the motion's first frame.
#include "game/StateCC.h"

class MotionStateCCFeatUnfailingAttack : public MotionStateCCTechnique {
public:
    MotionStateCCFeatUnfailingAttack(CCreature* caster, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

MotionStateCCFeatUnfailingAttack::MotionStateCCFeatUnfailingAttack(CCreature* caster, const ActionTargetList* targets)
    : MotionStateCCTechnique(0x18, targets) {
    mMotion = 0x1D;
}

void MotionStateCCFeatUnfailingAttack::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    if (owner->mType & 0x10) {
        owner->mModel->EffectOn();
    }
    owner->PlayAttackSound(mPlayer.GetEndFrame());
    owner->SetFlagPair(1, 1);
}

void MotionStateCCFeatUnfailingAttack::Update(CCreature* owner) {
    MotionStateCCMES::Update(owner);
    if (mPlayer.mTick == 0) {
        mTargets[0].Trigger(owner);
    }
}

void MotionStateCCFeatUnfailingAttack::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    if (owner->mType & 0x10) {
        owner->mModel->EffectOff();
    }
    owner->SetFlagPair(1, 0);
}

int MotionStateCCFeatUnfailingAttack::GetId() {
    return 0x30;
}
