#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialColorG::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHMaterialTarget*)target)->SetColorG(mIndex, 255.0f * Evaluate(&mData, state, time) + 0.5f);
}
