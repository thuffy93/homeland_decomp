// NONMATCHING: Apply (99.4%): the second virtual call loads mIndex before
// the vtable in the original. Batch 60 tried (const u32)mIndex (the cast
// that closed BlendWeight), autowrap --pairs, and a 15-minute permuter run
// on an exact harness (no progress).
#include "game/main/TFHFCurve.h"

void TFHFCurveMaterialTextureOffsetV::Apply(void* target, TFHFCurveState* state, f32 time) {
    Vec2 uv;
    ((TFHMaterialTarget*)target)->GetTextureOffset(mIndex, uv);
    uv.y = Evaluate(&mData, state, time);
    ((TFHMaterialTarget*)target)->SetTextureOffset(mIndex, uv);
}
