// The "penetrate guard" attack (alone and client): technique 0x18; if the
// target is guarding, its guard is broken (guard effect replayed) and
// restored on exit.
#include "game/StateCC.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp

class MotionStateCCFeatPenetrateGuardAttack : public MotionStateCCTechnique {
public:
    MotionStateCCFeatPenetrateGuardAttack(CCreature* caster, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

MotionStateCCFeatPenetrateGuardAttack::MotionStateCCFeatPenetrateGuardAttack(CCreature* caster,
                                                                             const ActionTargetList* targets)
    : MotionStateCCTechnique(0x18, targets) {
    if (caster->UseAltSwing()) {
        mMotion = 0x62;
    } else {
        mMotion = 0x63;
    }
}

void MotionStateCCFeatPenetrateGuardAttack::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    CCreature* target = FindCreature(mTargets[0].mId);
    if (!target) {
        HANG();
    }
    if (target->mGuarding) {
        target->StopMotionEffect();
        CreatureEffect(target, 4, 1, 1, 0, 0, 1);
    }
    if (owner->mType & 0x10) {
        owner->mModel->EffectOn();
    }
    owner->PlayAttackSound(mPlayer.GetEndFrame());
    owner->SetFlagPair(1, 1);
}

void MotionStateCCFeatPenetrateGuardAttack::Update(CCreature* owner) {
    MotionStateCCMES::Update(owner);
    if (mPlayer.mTick == 0) {
        mTargets[0].Trigger(owner);
    }
}

void MotionStateCCFeatPenetrateGuardAttack::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    CCreature* target = FindCreature(mTargets[0].mId);
    if (target && target->mGuarding) {
        CreatureEffect(target, 4, 2, 1, 0, 0, 1);
    }
    if (owner->mType & 0x10) {
        owner->mModel->EffectOff();
    }
    owner->SetFlagPair(1, 0);
}

int MotionStateCCFeatPenetrateGuardAttack::GetId() {
    return 0x30;
}
