#include "game/main/TFHFCurve.h"

void TFHFCurveTransformVisibility::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        f32 v = Evaluate(&mData, state, time);
        node->mVisible = v > 0.5f ? true : (v < -0.5f ? true : false);
    }
}
