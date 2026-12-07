// The "attack twice" feat (alone and client): two hits on fixed frames
// (later for creature kinds 0x73/0x74), with a glow on the attacker.
#include "game/StateCC.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp

class MotionStateCCFeatAttackTwice : public MotionStateCCTechnique {
public:
    MotionStateCCFeatAttackTwice(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    int HitFrame(CCreature* owner, int i);
};

static void StartGlow(CCreature* owner);

MotionStateCCFeatAttackTwice::MotionStateCCFeatAttackTwice(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mMotion = 0x1B;
}

void MotionStateCCFeatAttackTwice::Enter(CCreature* owner) {
    Prepare(owner);
    if (owner->Kind() != 0x73 && owner->Kind() != 0x74) {
        StartGlow(owner);
    }
    for (int i = 0; i < mTargets.mCount; i++) {
        mTargets[i].Apply(owner, HitFrame(owner, i), &mParam);
    }
}

void MotionStateCCFeatAttackTwice::Exit(CCreature* owner) {}

void MotionStateCCFeatAttackTwice::Update(CCreature* owner) {
    if (owner->Kind() != 0x73 && owner->Kind() != 0x74 && mPlayer.mCurFrame == 15) {
        StartGlow(owner);
    }
    int count = mTargets.mCount;
    for (int i = 0; i < count; i++) {
        s16 frame = mPlayer.CurFrame();
        if (frame == (s16)HitFrame(owner, i)) {
            mTargets[i].Trigger(owner);
        }
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatAttackTwice::HitFrame(CCreature* owner, int i) {
    if (owner->Kind() == 0x73 || owner->Kind() == 0x74) {
        s16 frames[2] = {20, 35};
        return frames[i];
    }
    s16 frames[2] = {5, 20};
    return frames[i];
}

static void StartGlow(CCreature* owner) {
    CreatureEffect(owner, 9, 1, 1, 1, 0, 1);
    owner->mModel->SetGlow(2.0f);
}

int MotionStateCCFeatAttackTwice::GetId() {
    return 0x36;
}
