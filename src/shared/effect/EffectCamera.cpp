// A camera effect (client and alone): from its delay on, the game camera
// looks through the camera node of an effect model (a single model, or a
// one-part model group, played backwards when mPersist is set) until its
// animation ends; deleting it gives the camera back.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CameraFollow.h"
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
void StopModelCamera(CameraFollow* f, EffectModel* model); // stop looking through it
}

static inline u32 CountOf(const EffectModelGroup* group) {
    return group->mCount;
}

// Hangs when a condition the code relies on is false.
static inline void Check(bool ok) {
    if (!ok) {
        while (true) {
        }
    }
}

EffectCamera::EffectCamera(const EffectSpec* spec) {
    Init(spec);
}

EffectCamera::~EffectCamera() {
    EffectModelRef it = EffectModelRef(this);
    if (it.Get()) {
        StopModelCamera(&gCamera.mFollow, it.Get());
    }
}

void EffectCamera::Init(const EffectSpec* spec) {
    mId = spec->mId;
    mDelay = spec->mStart;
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
        Check(CountOf(mModel) != 0);
        Check(CountOf(mModel) <= 1);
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
