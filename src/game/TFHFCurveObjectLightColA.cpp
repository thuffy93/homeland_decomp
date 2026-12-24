#include "game/main/TFHFCurve.h"

void TFHFCurveObjectLightColA::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHLightTarget*)target)->mColor.a = 255.0f * Evaluate(&mData, state, time) + 0.5;
}
