#include "game/main/TFHFCurve.h"

void TFHFCurveObjectLightColG::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHLightTarget*)target)->mColor.g = 255.0f * Evaluate(&mData, state, time) + 0.5;
}
