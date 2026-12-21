// Brings a dead creature back to life, with a chance of failing.
// Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

void PhenomenonRevival::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (mTarget->mActive49 && mTarget->AliveStateId() == 2 && !(mTarget->mFlags22 & 0x80)) {
        if (RandomPercent(&lbl_801ACAA4, mChance)) {
            mTarget->Revive(0, mPower);
            out->mSuccess = 1;
        } else {
            out->mSuccess = 0;
        }
    } else {
        out->mFlags |= 1;
    }
}

PHENOMENON_DEFINE(PhenomenonRevival, 0x19)
