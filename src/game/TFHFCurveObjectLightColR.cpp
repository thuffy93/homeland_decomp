#include "game/main/TFHFCurve.h"

void TFHFCurveObjectLightColR::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHLightTarget*)target)->mColor.r = 255.0f * Evaluate(&mData, state, time) + 0.5;
}
