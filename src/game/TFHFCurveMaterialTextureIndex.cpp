#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureIndex::Apply(void* target, TFHFCurveState* state, f32 time) const {
    u32 index = Evaluate(&mData, state, time) + 0.5;
    ((TFHMaterialTarget*)target)->SetTextureIndex(mIndex, index);
}
