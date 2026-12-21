// A standalone effect at a position (alone and client): after a delay it
// creates either an animated model group or a single model, and ends when its
// duration runs out or, with no duration, when the animation ends.
// NONMATCHING: Init (98.8%): the six copied words alternate r7/r6 instead
// of r5/r6. The pre-regalloc scheduler hoists the mVariant byte load above
// the word copies (the float copy shows the same order), so it holds r5
// through them. Tried one 6-word struct copy, per-word u32/int copies,
// Words3 with a ctor, dtor or operator=, levels 1-4, scheduling/peephole
// off, the byte copies first or swapped, mNoShake first, a variant local;
// a C permuter harness (exact fidelity) stayed at 30 after 20k iterations.
#include "game/Effect.h"
#include "game/Camera.h"
#include "game/main/TFHSubstNode.h"

extern "C" EffectModel* CreateModuleInstance(u32 id, int a, int b, int c);       // create a model (main.dol)
extern "C" void AddToDrawList(EffectModel* model);                        // (main.dol)
extern "C" EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int c);  // create a model group (main.dol)
extern "C" void ModelGroupLoadModels(EffectModelGroup* group);                   // (main.dol)
extern "C" void StartAnimGroup(EffectModelGroup* group);                   // (main.dol)
extern "C" void ModelGroupSetPos(EffectModelGroup* group, const Vec3* pos);  // place (main.dol)
extern "C" void fn_80032728(EffectModelGroup* group, u8 variant);       // (main.dol)
extern "C" void fn_8003A418(EffectModel* model, u8 variant);            // (main.dol)

// The spec's vectors are copied as raw words.
struct Words3 {
    u32 a, b, c;
};

EffectStd::EffectStd(const EffectStdSpec* spec) {
    Init(spec);
}

#pragma push
#pragma optimization_level 3
void EffectStd::Init(const EffectStdSpec* spec) {
    mId = spec->mId;
    mDelay = spec->unk4;
    mDuration = spec->unk6;
    *(Words3*)&mPos = *(const Words3*)&spec->mPos;
    *(Words3*)&mScale = *(const Words3*)&spec->mScale;
    mVariant = spec->mVariant;
    mFlag31 = spec->unk21;
    mNoShake = 0;
}
#pragma pop

u8 EffectStd::Update() {
    u8 done = 0;
    if (mTime >= mDelay) {
        if (!mPlain && !mModel && mId != 0xFFFFFFFF) {
            if (!mNoShake && Shake((Vec3*)&mPos)) {
                return 1;
            }
            Start((Vec3*)&mPos);
        }
        done = IsDone();
    }
    mTime++;
    return done;
}

void EffectStd::Start(const Vec3* pos) {
    EffectScale scale = {0.0f, 0.0f, 0.0f};
    scale.x = mScale.x;
    scale.y = mScale.y;
    scale.z = mScale.z;
    mModel = CreateAnimGroup(mId, 0, 0, 4);
    if (mModel) {
        ModelGroupLoadModels(mModel);
        if (!mModel->mCount) {
            return;
        }
        StartAnimGroup(mModel);
        ModelGroupSetPos(mModel, pos);
        fn_80032728(mModel, mVariant);
        for (u32 i = 0; i < mModel->mCount; i++) {
            EffectModel* part = mModel->Part(i);
            part->Instance()->mScale = scale;
            part->mFlag15 = mFlag31 != 0;
        }
        if (mPersist) {
            TFHSubstNodeAnimation* anim = mModel->mAnim;
            anim->mTime = anim->mNode->mEndTime;
            anim->WrapTime();
            mModel->mAnim->mSpeed = -1.0f;
        }
        if (mDuration) {
            mModel->mAnim->mLoop = true;
        }
    } else {
        mPlain = CreateModuleInstance(mId, 0, 0, 4);
        if (mPlain) {
            AddToDrawList(mPlain);
            *(Vec3*)&mPlain->Instance()->mPos = *pos;
            mPlain->Instance()->mScale = scale;
            fn_8003A418(mPlain, mVariant);
            mPlain->mFlag15 = mFlag31 != 0;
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
    if (mDuration >= 0) {
        if (mDuration == 0) {
            if (!mModel || AnimEnded(this)) {
                return 1;
            }
        } else if (mTime >= mDuration + mDelay) {
            return 1;
        }
    }
    return 0;
}

u8 EffectStd::IsDone() {
    return Finished() != 0;
}

u8 EffectStd::Shake(const Vec3* pos) {
    Vec2 at(pos->x, pos->z);
    return gCamera.mFollow.ShakeAt(&at, 37.5f);
}

EffectStd::~EffectStd() {}
