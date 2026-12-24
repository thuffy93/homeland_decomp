#include "game/main/TFHFCurve.h"

void TFHFCurveTransformPosX::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        TFHVec3 v = node->mPos;
        v.x = Evaluate(&mData, state, time);
        node->mPos = v;
    }
}
