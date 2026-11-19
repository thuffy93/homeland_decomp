// A creature's appearance (alone and client): its model skeleton, placed
// and turned through the root bone, and tinted.
// NONMATCHING: SetPosition (the original loads the position before finding
// the root bone).
#include "game/CCreature.h"

extern "C" {
void fn_800370C8(ModelSkeleton* skeleton);                     // frees a skeleton (main.dol)
void fn_8003A888(ModelSkeleton* skeleton);                     // (main.dol)
void fn_8003A8D0(ModelSkeleton* skeleton, const Color* color); // tints a skeleton (main.dol)
}

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

Appearance::~Appearance() {
    if (mSkeleton) {
        fn_800370C8(mSkeleton);
        mSkeleton = 0;
    }
}

void Appearance::SetPosition(const Vec3* pos) {
    if (!mSkeleton) {
        while (true) {
        }
    }
    ModelBone* root = mSkeleton->Root();
    root->mPos[0] = pos->x;
    root->mPos[1] = pos->y;
    root->mPos[2] = pos->z;
}

void Appearance::SetAngle(f32 angle) {
    if (!mSkeleton) {
        while (true) {
        }
    }
    ModelBone* root = mSkeleton->Root();
    root->mRot.x = 0.0f;
    root->mRot.y = angle;
    root->mRot.z = 0.0f;
    root->mRot.x = WrapAngle(root->mRot.x);
    root->mRot.y = WrapAngle(root->mRot.y);
    root->mRot.z = WrapAngle(root->mRot.z);
}

void Appearance::SetColor(int on, const Color* color) {
    fn_8003A888(mSkeleton);
    fn_8003A8D0(mSkeleton, color);
    if (on == 0 && color->r == 0xFF && color->g == 0xFF && color->b == 0xFF && color->a == 0xFF) {
        mTinted = 0;
    } else {
        mTinted = 1;
    }
}
