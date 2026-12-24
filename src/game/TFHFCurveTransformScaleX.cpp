#include "game/main/TFHFCurve.h"

void TFHFCurveTransformScaleX::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        TFHVec3 v = node->mScale;
        v.x = Evaluate(&mData, state, time);
        node->mScale = v;
    }
}
