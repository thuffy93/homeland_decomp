// The normal (idle) motion state (alone and client): it immediately hands
// over to the creature's idle motion.
#include "game/StateCC.h"

class MotionStateCCNormal : public MotionStateCCreature {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

void MotionStateCCNormal::Enter(CCreature* owner) {}

void MotionStateCCNormal::Update(CCreature* owner) {
    owner->ToIdleMotion();
}

int MotionStateCCNormal::GetId() {
    return 1;
}
