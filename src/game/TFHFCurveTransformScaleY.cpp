#include "game/main/TFHFCurve.h"

void TFHFCurveTransformScaleY::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        TFHVec3 v = node->mScale;
        v.y = Evaluate(&mData, state, time);
        node->mScale = v;
    }
}
