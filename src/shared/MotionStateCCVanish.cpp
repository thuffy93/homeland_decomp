// A creature vanishes (alone and client): it blinks out over 60 frames
// following a fixed 64-bit pattern, then stays hidden.
// NONMATCHING: Update (99.7%): the original builds the 64-bit mask's high
// half first.
#include "game/StateCC.h"

class MotionStateCCVanish : public MotionStateCCreature {
public:
    MotionStateCCVanish();
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x4 */ s16 mFrame;
};

MotionStateCCVanish::MotionStateCCVanish() {}

void MotionStateCCVanish::Enter(CCreature* owner) {
    mFrame = 0;
}

void MotionStateCCVanish::Update(CCreature* owner) {
    if (mFrame >= 60) {
        owner->ToIdleMotion();
        return;
    }
    if ((0x8000000000000000ULL >> mFrame) & 0xB77FFFFF82082112ULL) {
        owner->mFlags36D |= 1;
    } else {
        owner->mFlags36D &= ~1;
    }
    mFrame++;
}

void MotionStateCCVanish::Exit(CCreature* owner) {
    owner->mFlags36D |= 1;
}

int MotionStateCCVanish::GetId() {
    return 0x14;
}
