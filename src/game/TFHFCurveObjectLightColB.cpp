#include "game/main/TFHFCurve.h"

void TFHFCurveObjectLightColB::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHLightTarget*)target)->mColor.b = 255.0f * Evaluate(&mData, state, time) + 0.5;
}
