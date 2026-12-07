// A monster plays dead (alone and client) for 90 frames; on exit it says
// its line.
#include "game/StateCC.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" const void* const gMsgFakeDeadEnd; // placeholder name

class MotionStateCMFakeDead : public MotionStateCCreature {
public:
    MotionStateCMFakeDead();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x4 */ s16 mTimer;
};

MotionStateCMFakeDead::MotionStateCMFakeDead() {
    mTimer = 90;
}

void MotionStateCMFakeDead::Enter(CCreature* owner) {
    owner->mWarpCount++;
    ShowMessage(owner);
}

void MotionStateCMFakeDead::Exit(CCreature* owner) {
    owner->mWarpCount--;
    owner->StopMotionEffect();
    owner->GetBalloon()->Set(gMsgFakeDeadEnd);
}

void MotionStateCMFakeDead::Update(CCreature* owner) {
    if (--mTimer < 0) {
        owner->ToIdleMotion();
    }
}

void MotionStateCMFakeDead::ShowMessage(CCreature* owner) {
    CreatureEffect(owner, 6, 1, 1, 0, 0, 1);
}

int MotionStateCMFakeDead::GetId() {
    return 0x5D;
}
