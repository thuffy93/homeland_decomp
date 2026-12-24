#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialColorR::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHMaterialTarget*)target)->SetColorR(mIndex, 255.0f * Evaluate(&mData, state, time) + 0.5f);
}
