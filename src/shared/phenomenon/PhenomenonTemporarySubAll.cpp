// Temporarily lowers all three parameters (STR, AGI, INT) of the target;
// the result holds the new values and how much each changed (-0x80: none).
// Placeholder names.
#include "game/Phenomenon.h"

class PhenomenonTemporarySubAll : public Phenomenon {
public:
    PhenomenonTemporarySubAll(int* amounts, int* times);
    PHENOMENON_DECLARE();

    /* 0x10 */ int mAmounts[3];
    /* 0x1C */ int mTimes[3];
};

PhenomenonTemporarySubAll::PhenomenonTemporarySubAll(int* amounts, int* times) : Phenomenon(0x5A, 0x21) {
    for (int i = 0; i < 3; i++) {
        mAmounts[i] = amounts[i];
        mTimes[i] = times[i];
    }
}

void PhenomenonTemporarySubAll::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    PhenomenonResult results[3];
    results[0].mFlags = 0;
    results[0].mDamageResult = 0;
    results[1].mFlags = 0;
    results[1].mDamageResult = 0;
    results[2].mFlags = 0;
    results[2].mDamageResult = 0;
    s8 before[3];
    before[0] = mTarget->mParams.mParams[0];
    before[1] = mTarget->mParams.mParams[1];
    before[2] = mTarget->mParams.mParams[2];
    PhenomenonTemporarySubStr str(mAmounts[0], mTimes[0]);
    mTarget->Receive(&str, &results[0], mSource);
    PhenomenonTemporarySubAgi agi(mAmounts[1], mTimes[1]);
    mTarget->Receive(&agi, &results[1], mSource);
    PhenomenonTemporarySubInt in(mAmounts[2], mTimes[2]);
    mTarget->Receive(&in, &results[2], mSource);
    // mBytes[0-2]: the new values; [3-5]: the changes
    out->mBytes[0] = results[0].mBytes[0];
    out->mBytes[1] = results[1].mBytes[0];
    out->mBytes[2] = results[2].mBytes[0];
    for (int i = 0; i < 3; i++) {
        out->mBytes[3 + i] = out->mBytes[i] - before[i];
        if (out->mBytes[3 + i] == 0) {
            out->mBytes[3 + i] = -0x80;
        }
    }
}

PHENOMENON_DEFINE(PhenomenonTemporarySubAll, 0x22)
