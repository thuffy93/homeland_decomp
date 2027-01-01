// The "remote attack" feat (alone and client): a shot from the attack
// motion's end to the single target, which is hit on arrival.
#include "game/StateCC.h"
#include "game/Effect.h"

s16 MotionLength(int motion, int kind); // fn_3_5B094 (placeholder)

static const EffectSpec sRemoteAttackSpec = {0x663, 0, -1, 1.0f, 0, 2, 1, 0, 0, 1};

class MotionStateCCFeatRemoteAttack : public MotionStateCCTechnique {
public:
    MotionStateCCFeatRemoteAttack(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    s16 HitFrame(CCreature* owner, CCreature* target);
};

MotionStateCCFeatRemoteAttack::MotionStateCCFeatRemoteAttack(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mMotion = 0x1C;
}

void MotionStateCCFeatRemoteAttack::Enter(CCreature* owner) {
    if (mTargets.mCount != 1) {
        HANG();
    }
    CCreature* target = FindCreature(mTargets[0].GetId());
    mMode = 2;
    Prepare(owner);
    EffectSpec spec = sRemoteAttackSpec;
    spec.mStart = MotionLength(1, owner->mModelId);
    spec.mVariant = 0;
    EffectPtr<EffectCCrShotRemoteAttack> shot;
    shot.Set(new (4) EffectCCrShotRemoteAttack(&spec, owner, target, 0));
    int kind = owner->mModelId;
    int travel = EffectCCrShotRemoteAttack::TravelFrames(owner, target);
    s16 len = MotionLength(1, kind);
    int frame = len + travel;
    mTargets[0].Apply(owner, frame, &mParam);
}

void MotionStateCCFeatRemoteAttack::Update(CCreature* owner) {
    CCreature* target = FindCreature(mTargets[0].GetId());
    s16 frame = mPlayer.CurFrame();
    if (frame == HitFrame(owner, target)) {
        mTargets[0].Trigger(owner);
    }
    MotionStateCCMES::Update(owner);
}

s16 MotionStateCCFeatRemoteAttack::HitFrame(CCreature* owner, CCreature* target) {
    int travel = EffectCCrShotRemoteAttack::TravelFrames(owner, target);
    int now = mPlayer.GetFrame();
    return now + travel;
}

int MotionStateCCFeatRemoteAttack::GetId() {
    return 0x35;
}
