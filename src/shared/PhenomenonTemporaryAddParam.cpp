// Temporarily raises one of the target's parameters (STR, AGI or INT).
// Placeholder names.
#include "game/Phenomenon.h"
static inline int Min(int a, int b) { return a < b ? a : b; }

PhenomenonTemporaryAddParam::PhenomenonTemporaryAddParam(int amount, int time, int param)
    : Phenomenon(0x5A, 0x21), mAmount(amount), mTime(time), mParam(param) {
    if (mParam < 13 || mParam > 15) {
        HANG();
    }
}

void PhenomenonTemporaryAddParam::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    s8 before = mTarget->mParams.Param(mParam);
    if (mTarget->mParams.AddTemporary(mParam, mTime, mAmount)) {
        HANG();
    }
    ParamResult* result = ResultData(out);
    result->mValue = mTarget->mParams.Param(mParam);
    result->mDelta = mTarget->mParams.Param(mParam) - before;
}

int PhenomenonTemporaryAddParam::GetAmount(u8 clamp) const {
    if (clamp) {
        return Min(mAmount, 0x7F - mTarget->mParams.Param(mParam));
    }
    return mAmount;
}

int PhenomenonTemporaryAddParam::GetId() {
    return 0x41;
}
