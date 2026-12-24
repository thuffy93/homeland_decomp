// NONMATCHING: Apply (99.4%) is exact as a const member (TFHFCurve.h: every curve's
// Apply, and Evaluate).
#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureTilingU::Apply(void* target, TFHFCurveState* state, f32 time) {
    Vec2 uv;
    ((TFHMaterialTarget*)target)->GetTextureTiling(mIndex, uv);
    uv.x = Evaluate(&mData, state, time);
    ((TFHMaterialTarget*)target)->SetTextureTiling(mIndex, uv);
}
