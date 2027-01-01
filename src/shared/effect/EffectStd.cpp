// A standalone effect at a position (alone and client): after a delay it
// creates either an animated model group or a single model, and ends when its
// duration runs out or, with no duration, when the animation ends.
#include "game/Effect.h"
#include "game/Camera.h"
#include "game/main/TFHSubstNode.h"

extern "C" EffectModel* CreateModuleInstance(u32 id, int a, int b, int c);       // create a model (main.dol)
extern "C" void AddToDrawList(EffectModel* model);                        // (main.dol)
extern "C" EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int c);  // create a model group (main.dol)
extern "C" void ModelGroupLoadModels(EffectModelGroup* group);                   // (main.dol)
extern "C" void StartAnimGroup(EffectModelGroup* group);                   // (main.dol)
extern "C" void ModelGroupSetPos(EffectModelGroup* group, const Vec3* pos);  // place (main.dol)
extern "C" void ModelGroupSetVariant(EffectModelGroup* group, u8 variant);       // (main.dol)
extern "C" void SetSubstanceVariant(EffectModel* model, u8 variant);            // (main.dol)

EffectStd::EffectStd(const EffectStdSpec* spec) {
    Init(spec);
}

void EffectStd::Init(const EffectStdSpec* spec) {
    mSpec = *spec;
    mNoShake = 0;
}

u8 EffectStd::Update() {
    u8 done = 0;
    if (mTime >= mSpec.mStart) {
        if (!mPlain && !mModel && (u32)mSpec.mId != 0xFFFFFFFF) {
            if (!mNoShake && Shake((Vec3*)&mSpec.mPos)) {
                return 1;
            }
            Start((Vec3*)&mSpec.mPos);
        }
        done = IsDone();
    }
    mTime++;
    return done;
}

void EffectStd::Start(const Vec3* pos) {
    EffectScale scale = {0.0f, 0.0f, 0.0f};
    scale.x = mSpec.mScale.x;
    scale.y = mSpec.mScale.y;
    scale.z = mSpec.mScale.z;
    mModel = CreateAnimGroup(mSpec.mId, 0, 0, 4);
    if (mModel) {
        ModelGroupLoadModels(mModel);
        if (!mModel->mCount) {
            return;
        }
        StartAnimGroup(mModel);
        ModelGroupSetPos(mModel, pos);
        ModelGroupSetVariant(mModel, mSpec.mVariant);
        for (u32 i = 0; i < mModel->mCount; i++) {
            EffectModel* part = mModel->Part(i);
            part->Instance()->mScale = scale;
            part->mFlag15 = mSpec.mAdditive != 0;
        }
        if (mPersist) {
            TFHSubstNodeAnimation* anim = mModel->mAnim;
            anim->mTime = anim->mNode->mEndTime;
            anim->WrapTime();
            mModel->mAnim->mSpeed = -1.0f;
        }
        if (mSpec.mDuration) {
            mModel->mAnim->mLoop = true;
        }
    } else {
        mPlain = CreateModuleInstance(mSpec.mId, 0, 0, 4);
        if (mPlain) {
            AddToDrawList(mPlain);
            *(Vec3*)&mPlain->Instance()->mPos = *pos;
            mPlain->Instance()->mScale = scale;
            SetSubstanceVariant(mPlain, mSpec.mVariant);
            mPlain->mFlag15 = mSpec.mAdditive != 0;
        }
    }
}

static inline u8 AnimEnded(EffectStd* e) {
    u8 done;
    if (!e->mPersist) {
        TFHSubstNodeAnimation* anim = e->mModel->mAnim;
        done = 0;
        if (!anim->mLoop && anim->mTime >= anim->mNode->mEndTime) {
            done = 1;
        }
    } else {
        done = 0.0f == e->mModel->mAnim->mTime;
    }
    return done;
}

u8 EffectStd::Finished() {
    if (!mPlain && (!mModel || !mModel->mCount)) {
        return 1;
    }
    if (mSpec.mDuration >= 0) {
        if (mSpec.mDuration == 0) {
            if (!mModel || AnimEnded(this)) {
                return 1;
            }
        } else if (mTime >= mSpec.mDuration + mSpec.mStart) {
            return 1;
        }
    }
    return 0;
}

u8 EffectStd::IsDone() {
    return Finished() != 0;
}

bool EffectStd::Shake(const Vec3* pos) {
    Vec2 at(pos->x, pos->z);
    return gCamera.mFollow.ShakeAt(&at, 37.5f);
}

EffectStd::~EffectStd() {}
