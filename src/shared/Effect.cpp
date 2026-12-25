// The effect base (client and alone): an effect is one of the game's pooled
// objects (TaskObjectList.cpp), deleted when its Update reports it done. It
// shows either a single model or an animated model group; EffectModelRef
// walks the models.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/TaskObjectList.h"
#endif
#include "game/Effect.h"

extern "C" {
bool AddPooledObject(void* o);   // add to the object list (0: it is full)
void RemovePooledObject(void* o); // remove from the object list
void DestroyInstance(EffectModel* model);
void DestroyAnimGroup(EffectModelGroup* group);
}

static const u32 sUnused[2] = {0, 0};

Effect::Effect() {
    mAlive = 1;
    mPersist = 0;
    mTime = 0;
    mPlain = 0;
    mModel = 0;
    if (!AddPooledObject(this)) {
        mAlive = 0;
    }
}

Effect::~Effect() {
    RemovePooledObject(this);
    if (mPlain) {
        DestroyInstance(mPlain);
        mPlain = 0;
    }
    if (mModel) {
        DestroyAnimGroup(mModel);
        mModel = 0;
    }
}

EffectModelRef::EffectModelRef(Effect* effect) {
    mEffect = effect;
    mIndex = 0;
}

EffectModel* EffectModelRef::Get() {
    if (mIndex == -1) {
        return 0;
    }
    if (mEffect->mPlain) {
        return mEffect->mPlain;
    }
    if (mEffect->mModel && (u32)mIndex < mEffect->mModel->mCount) {
        return mEffect->mModel->Part(mIndex);
    }
    return 0;
}

void EffectModelRef::Next() {
    int i = mIndex;
    if (i == -1) {
        return;
    }
    Effect* e = mEffect;
    if (e->mPlain) {
        mIndex = -1;
        return;
    }
    if (e->mModel) {
        mIndex = i + 1;
        if ((u32)mIndex >= mEffect->mModel->mCount) {
            mIndex = -1;
        }
    }
}

u8 EffectModelRef::HasNext() {
    if (mIndex == -1) {
        return 0;
    }
    if (!mEffect->mPlain && mEffect->mModel && (u32)(mIndex + 1) < mEffect->mModel->mCount) {
        return 1;
    }
    return 0;
}

bool EffectModelRef::Done() {
    return Get() == 0;
}
