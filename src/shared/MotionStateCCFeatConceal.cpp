// The "conceal" feat (alone and client): starts the conceal effect (0x63)
// on the first target.
#include "game/StateCC.h"

class MotionStateCCFeatConceal : public MotionStateCCTechnique {
public:
    MotionStateCCFeatConceal(int technique, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

MotionStateCCFeatConceal::MotionStateCCFeatConceal(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mMotion = 0x48;
}

void MotionStateCCFeatConceal::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    CCreature* target = FindCreature(mTargets[0].mId);
    EffectParam param(0x63, 0x21);
    param.unk8 = 0x49;
    param.mDelay = 0;
    target->StartEffect(&param);
}

int MotionStateCCFeatConceal::GetId() {
    return 0x3D;
}
