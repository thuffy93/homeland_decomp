// The counter flash of a sentinel's shield (alone and client): drawn
// turned to the reflect angle.
#include "game/Effect.h"

extern "C" void ModelGroupSetRot(void* model, const EffectScale* rotation); // set a model's rotation (main.dol)

static const EffectSpec sSpec = {0x5D0, 0, 0, 1.0f, 0, 1, 2, 0, 1, 0};

EffectCCrSentinelCounter::EffectCCrSentinelCounter(CCreature* owner, f32 angle) : EffectCCr(&sSpec, owner) {
    mAngle = angle;
}

u8 EffectCCrSentinelCounter::Draw(void* scene) {
    if (!EffectCCr::Draw(scene)) {
        return 0;
    }
    if (!mModel) {
        return 0;
    }
    EffectScale rotation = {0.0f, 0.0f, 0.0f};
    rotation.y = mAngle;
    ModelGroupSetRot(mModel, &rotation);
    return 1;
}
