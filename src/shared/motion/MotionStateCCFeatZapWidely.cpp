// The "zap widely" feat (alone and client).
#include "game/StateCC.h"

class MotionStateCCFeatZapWidely : public MotionStateCCTechnique {
public:
    MotionStateCCFeatZapWidely(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

MotionStateCCFeatZapWidely::MotionStateCCFeatZapWidely(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {}

void MotionStateCCFeatZapWidely::Enter(CCreature* owner) {
    Prepare(owner);
    ApplyTargets(owner);
}

void MotionStateCCFeatZapWidely::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
}

void MotionStateCCFeatZapWidely::Update(CCreature* owner) {
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatZapWidely::GetId() {
    return 0x47;
}
