#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialColorA::Apply(void* target, TFHFCurveState* state, f32 time) const {
    ((TFHMaterialTarget*)target)->SetColorA(mIndex, 255.0f * Evaluate(&mData, state, time) + 0.5);
}
