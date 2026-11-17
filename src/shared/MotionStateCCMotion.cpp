// Plays a given motion on a creature (alone and client), a number of times
// (0 = once/loop flag), through the creature's effect starter.
// NONMATCHING: Enter (75%): the original passes `count == 0` unnarrowed
// (srwi) and schedules the max(count, 0) computation differently.
#include "game/StateCC.h"

void CreatureEffect(CCreature* creature, int a, int b, int c, int d, int e, int f); // CCreature.cpp

struct MotionRequest {
    int mMotion;
    s16 mCount;
};

class MotionStateCCMotion : public MotionStateCCreature {
public:
    MotionStateCCMotion(const MotionRequest& request);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x4 */ MotionRequest mRequest;
};

MotionStateCCMotion::MotionStateCCMotion(const MotionRequest& request) : mRequest(request) {}

void MotionStateCCMotion::Enter(CCreature* owner) {
    s16 count = mRequest.mCount;
    CreatureEffect(owner, mRequest.mMotion, 2, 0, count == 0, count > 0 ? count : 0, 1);
}

void MotionStateCCMotion::Update(CCreature* owner) {
    owner->ToIdleMotion();
}

int MotionStateCCMotion::GetId() {
    return 0x15;
}

void MotionStateCCMotion::ShowMessage(CCreature* owner) {}
