#include "game/main/TFHFCurve.h"

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

void TFHFCurveTransformRotationX::Apply(void* target, TFHFCurveState* state, f32 time) const {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        TFHVec3 v = node->mRot;
        v.x = Evaluate(&mData, state, time);
        node->mRot = v;
        node->mRot.x = WrapAngle(node->mRot.x);
        node->mRot.y = WrapAngle(node->mRot.y);
        node->mRot.z = WrapAngle(node->mRot.z);
    }
}
