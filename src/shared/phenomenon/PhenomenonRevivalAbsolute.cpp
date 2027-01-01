// Brings a dead creature back to life. Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonRevivalAbsolute::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (mTarget->mActive49 && mTarget->AliveStateId() == 2 && !((mTarget->mFlags22 >> 7) & 1)) {
        mTarget->Revive(0, mPower);
    } else {
        out->mFlags |= 1;
    }
}

PHENOMENON_DEFINE(PhenomenonRevivalAbsolute, 0x1A)
