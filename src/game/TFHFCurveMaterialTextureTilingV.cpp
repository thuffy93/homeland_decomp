#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureTilingV::Apply(void* target, TFHFCurveState* state, f32 time) const {
    Vec2 uv;
    ((TFHMaterialTarget*)target)->GetTextureTiling(mIndex, uv);
    uv.y = Evaluate(&mData, state, time);
    ((TFHMaterialTarget*)target)->SetTextureTiling(mIndex, uv);
}
