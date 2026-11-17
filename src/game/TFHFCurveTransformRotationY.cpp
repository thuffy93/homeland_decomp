#include "game/main/TFHFCurve.h"

static inline void WrapAngle(f32& a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
}

void TFHFCurveTransformRotationY::Apply(void* target, TFHFCurveState* state, f32 time) {
    TFHTransformTarget* node = (TFHTransformTarget*)target;
    if (node->mAnimated) {
        Vec3 v = node->mRot;
        v.y = Evaluate(&mData, state, time);
        node->mRot = v;
        WrapAngle(node->mRot.x);
        WrapAngle(node->mRot.y);
        WrapAngle(node->mRot.z);
    }
}
