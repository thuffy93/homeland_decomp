// A creature's appearance (alone and client): its model skeleton, placed
// and turned through the root bone, and tinted.
#include "game/CCreature.h"

extern "C" {
void DestroyInstance(ModelSkeleton* skeleton);                     // frees a skeleton (main.dol)
void SetSubstanceColorMode(ModelSkeleton* skeleton);                     // (main.dol)
void TintSubstanceMaterials(ModelSkeleton* skeleton, const Color* color); // tints a skeleton (main.dol)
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

// The position goes through the arguments (evaluated z first, as in the
// original).
static inline void PlaceBone(ModelBone* bone, f32 x, f32 y, f32 z) {
    bone->mPos[0] = x;
    bone->mPos[1] = y;
    bone->mPos[2] = z;
}

Appearance::~Appearance() {
    if (mSkeleton) {
        DestroyInstance(mSkeleton);
        mSkeleton = 0;
    }
}

void Appearance::SetPosition(const Vec3* pos) {
    if (!mSkeleton) {
        while (true) {
        }
    }
    PlaceBone(mSkeleton->Root(), pos->x, pos->y, pos->z);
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
    SetSubstanceColorMode(mSkeleton);
    TintSubstanceMaterials(mSkeleton, color);
    if (on == 0 && color->r == 0xFF && color->g == 0xFF && color->b == 0xFF && color->a == 0xFF) {
        mTinted = 0;
    } else {
        mTinted = 1;
    }
}
