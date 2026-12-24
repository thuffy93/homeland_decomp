#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureOffsetU::Apply(void* target, TFHFCurveState* state, f32 time) const {
    Vec2 uv;
    ((TFHMaterialTarget*)target)->GetTextureOffset(mIndex, uv);
    uv.x = Evaluate(&mData, state, time);
    ((TFHMaterialTarget*)target)->SetTextureOffset(mIndex, uv);
}
