// Warp-out sparkles (alone and client): after a delay they swell for six
// frames, then shrink while rising.
#include "game/Effect.h"

EffectCCrWarpOut::EffectCCrWarpOut(const EffectSpec* spec, CCreature* on, int frames) : EffectCCr(spec, on) {
    mFrames = frames;
    mGrow.x = mGrow.y = mGrow.z = 1.0f;
    mSpec.mDuration = mFrames + 0x15;
}

EffectCCrWarpOut::~EffectCCrWarpOut() {}

u8 EffectCCrWarpOut::IsDone() {
    if (EffectCCr::IsDone()) {
        return 1;
    }
    EffectModelRef ref(this);
    EffectModel* model = ref.Get();
    if (!model) {
        return 1;
    }
    s16 t = mTime - mSpec.mStart - mFrames;
    if (t < 0) {
        return 0;
    }
    if (t < 6) {
        mGrow.x = mGrow.z = mGrow.z + 0.05f * t;
    } else {
        mGrow.x = mGrow.z *= 0.7f;
        mGrow.y += 0.5f;
    }
    EffectScale scale;
    GetScale(&scale);
    f32 x = scale.x * mGrow.x;
    scale.x = x;
    f32 y = scale.y * mGrow.y;
    scale.y = y;
    f32 z = scale.z * mGrow.z;
    scale.z = z;
    EffectModelInstance* inst = model->Instance();
    inst->mScale.x = x;
    inst->mScale.y = y;
    inst->mScale.z = z;
    return 0;
}
