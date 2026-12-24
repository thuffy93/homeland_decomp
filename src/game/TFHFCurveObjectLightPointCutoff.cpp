#include "game/main/TFHFCurve.h"
#include "PowerPC_EABI_Support/include/float.h"

void TFHFCurveObjectLightPointCutoff::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHLightTarget* light = (TFHLightTarget*)target;
    light->mCutoff = Evaluate(&mData, state, time);
    if (light->mCutoff <= 0.0f) {
        light->mCutoff = FLT_EPSILON;
    } else if (light->mCutoff > 1.5707964f) {
        light->mCutoff = 1.5707964f;
    }
}
