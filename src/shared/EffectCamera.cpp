// A camera effect (client and alone): from its delay on, the game camera
// looks through the camera node of an effect model (a single model, or a
// one-part model group, played backwards when mPersist is set) until its
// animation ends; deleting it gives the camera back.
// NONMATCHING: Start (98.8%): the original reloads mCount for Part(0)'s
// bounds check; tried a local model pointer, typed re-reads (*(u32*)&,
// *(int*)&), a count local, the checks in an inline (with or without the
// Part call), a count getter, a switch, >= 2, autowrap --pairs.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_0172C4.h"
#endif
#include "game/Effect.h"
#include "game/Camera.h"
#include "game/main/TFHSubstNode.h"

extern "C" {
EffectModel* CreateModuleInstance(u32 id, int a, int b, int heap); // create a model
void AddToDrawList(EffectModel* model);
EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int heap); // create a model group
void StartAnimGroup(EffectModelGroup* group);
void ModelGroupLoadModels(EffectModelGroup* group);
void UseModelCamera(CameraFollow* f, EffectModel* model); // look through the model's camera
void fn_3_17664(CameraFollow* f, EffectModel* model); // stop looking through it
}

EffectCamera::EffectCamera(const EffectSpec* spec) {
    Init(spec);
}

EffectCamera::~EffectCamera() {
    EffectModelRef it = EffectModelRef(this);
    if (it.Get()) {
        fn_3_17664(&gCamera.mFollow, it.Get());
    }
}

void EffectCamera::Init(const EffectSpec* spec) {
    mId = spec->mId;
    mDelay = spec->unk4;
}

u8 EffectCamera::Update() {
    u8 done = 0;
    if (mTime >= mDelay) {
        if (!mPlain && !mModel && (u32)mId != 0xFFFFFFFF) {
            Start();
        }
        done = IsDone();
    }
    mTime++;
    return done;
}

void EffectCamera::Start() {
    mModel = CreateAnimGroup(mId, 0, 0, 4);
    if (mModel) {
        ModelGroupLoadModels(mModel);
        if (!mModel->mCount) {
            return;
        }
        StartAnimGroup(mModel);
        if (mModel->mCount == 0) {
            while (true) {
            }
        }
        if (mModel->mCount > 1) {
            while (true) {
            }
        }
        mModel->Part(0);
        if (mPersist) {
            TFHSubstNodeAnimation* anim = mModel->mAnim;
            anim->mTime = anim->mNode->mEndTime;
            anim->WrapTime();
            mModel->mAnim->mSpeed = -1.0f;
        }
    } else {
        mPlain = CreateModuleInstance(mId, 0, 0, 4);
        if (!mPlain) {
            return;
        }
        AddToDrawList(mPlain);
    }
    EffectModelRef it = EffectModelRef(this);
    if (it.Done() || it.HasNext()) {
        while (true) {
        }
    }
    UseModelCamera(&gCamera.mFollow, it.Get());
}

u8 EffectCamera::Finished() {
    if (!mPlain && (!mModel || !mModel->mCount)) {
        return 1;
    }
    if (mModel) {
        TFHSubstNodeAnimation* anim;
        bool done;
        if (!mPersist) {
            anim = mModel->mAnim;
            done = 0;
            if (!anim->mLoop && anim->mTime >= anim->mNode->mEndTime) {
                done = 1;
            }
        } else {
            done = 0.0f == mModel->mAnim->mTime;
        }
        if (!done) {
            goto no;
        }
    }
    return 1;
no:
    return 0;
}

u8 EffectCamera::IsDone() {
    return Finished() != 0;
}
