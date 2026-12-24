#include "game/main/TFHFCurve.h"

void TFHFCurveTransformPosZ::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        TFHVec3 v = node->mPos;
        v.z = Evaluate(&mData, state, time);
        node->mPos = v;
    }
}
