#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureOffsetV::Apply(void* target, TFHFCurveState* state, f32 time) {
    TFHVec2 uv;
    ((TFHMaterialTarget*)target)->GetTextureOffset(mIndex, uv);
    uv.y = Evaluate(&mData, state, time);
    ((TFHMaterialTarget*)target)->SetTextureOffset(mIndex, uv);
}
