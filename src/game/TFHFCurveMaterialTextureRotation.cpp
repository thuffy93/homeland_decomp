#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureRotation::Apply(void* target, TFHFCurveState* state, f32 time) {
    ((TFHMaterialTarget*)target)->SetTextureRotation(mIndex, Evaluate(&mData, state, time));
}
