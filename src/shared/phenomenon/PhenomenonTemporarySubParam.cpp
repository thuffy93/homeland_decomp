// Temporarily lowers one of the target's parameters (STR, AGI or INT).
// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonTemporarySubParam::PhenomenonTemporarySubParam(int amount, int time, int param)
    : Phenomenon(0x5A, 0x21), mAmount(amount), mTime(time), mParam(param) {}

void PhenomenonTemporarySubParam::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    s8 before = mTarget->mParams.Param(mParam);
    if (mTarget->mParams.AddTemporary(mParam, mTime, -mAmount)) {
        HANG();
    }
    ParamResult* result = ResultData(out);
    result->mValue = mTarget->mParams.Param(mParam);
    result->mDelta = mTarget->mParams.Param(mParam) - before;
    if (result->mDelta == 0) {
        result->mDelta = -0x80;
    }
}

int PhenomenonTemporarySubParam::GetId() {
    return 0x41;
}

int PhenomenonTemporarySubParam::GetAmount(u8 clamp) const {
    return mAmount;
}
