#include "game/main/TFHFCurve.h"

void TFHFCurveTransformScaleZ::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        TFHVec3 v = node->mScale;
        v.z = Evaluate(&mData, state, time);
        node->mScale = v;
    }
}
