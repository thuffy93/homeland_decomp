// A creature coming back to life after a delay. Placeholder names.
#include "game/StateS.h"

AliveStateSCreatureRevive::AliveStateSCreatureRevive(int arg, s16 frames) : mArg(arg), mTimer(frames) {
    mPhase = 0;
}

void AliveStateSCreatureRevive::Update(SCreature* owner) {
    switch (mPhase) {
    case 0:
        if (mTimer.IsDone()) {
            owner->OnRevive(mArg);
            mPhase = 1;
        }
        break;
    case 1:
        break;
    default:
        HANG();
    }
}

int AliveStateSCreatureRevive::GetId() {
    return 3;
}
