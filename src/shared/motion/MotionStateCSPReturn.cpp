// A creature returns (sinks away spinning) (alone and client): each frame
// the model turns and drops a little further.
#include "game/StateCC.h"

// main.dol's angle wrapper (game/angle.cpp).
struct Angle {
    f32 value;
    Angle& operator+=(f32 d);
};

class MotionStateCSPReturn : public MotionStateCCreature {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x4 */ Angle mAngle;
};

void MotionStateCSPReturn::Enter(CCreature* owner) {
    owner->mTurnFree = 0;
    owner->mHeight = 0.0f;
    mAngle.value = owner->mFacing2E8;
}

void MotionStateCSPReturn::Exit(CCreature* owner) {
    owner->mTurnFree = 1;
}

void MotionStateCSPReturn::Update(CCreature* owner) {
    mAngle += -0.2617994f;
    owner->mModel->SetAngle(mAngle.value);
    owner->mHeight -= 0.2f;
}

int MotionStateCSPReturn::GetId() {
    return 0x1C;
}
