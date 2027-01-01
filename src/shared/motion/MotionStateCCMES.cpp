// MotionStateCCMES: plays one motion, then returns the creature to its idle
// motion (alone and client). Base of MotionStateCCAction and most action
// motions.
#include "game/StateCC.h"

MotionStateCCMES::MotionStateCCMES(int motion) {
    mMotion = motion;
}

void MotionStateCCMES::Enter(CCreature* owner) {
    if (mMotion != 0xE1) {
        mPlayer.Start(mMotion, owner);
    }
}

void MotionStateCCMES::Update(CCreature* owner) {
    if (mMotion == 0xE1 || mPlayer.IsDone()) {
        owner->ToIdleMotion();
    }
}

void MotionStateCCMES::Exit(CCreature* owner) {
    if (mMotion != 0xE1) {
        mPlayer.Stop();
    }
}

int MotionStateCCMES::GetId() {
    return 0x16;
}
