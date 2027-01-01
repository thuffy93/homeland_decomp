// The flash of a field reflecting at its source (alone and client),
// turned toward the source.
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" void ModelGroupSetRot(void* model, const EffectScale* rotation); // set a model's rotation (main.dol)

static EffectSpec sSpec = {0x661, 0, 0, 1.0f, 3, 0, 1, 0, 1, 1};

EffectCCrFieldReflectSingle::EffectCCrFieldReflectSingle(CCreature* owner, CCreature* source, int kind,
                                                         s16 delay) {
    if (!owner) {
        HANG();
    }
    if (!source) {
        HANG();
    }
    mSource = source;
    sSpec.mStart = delay;
    sSpec.mVariant = gFieldVariants[kind - 0x13];
    Init(&sSpec, owner);
}

u8 EffectCCrFieldReflectSingle::IsDone() {
    if (EffectCCr::IsDone()) {
        return 1;
    }
    CCreature* owner = Owner();
    if (!owner) {
        return 1;
    }
    if (mModel) {
        EffectScale rotation = {0.0f, 0.0f, 0.0f};
        f32 a;
        AngleBetween(&a, owner, mSource);
        rotation.y = a;
        ModelGroupSetRot(mModel, &rotation);
    }
    return 0;
}

EffectCCrFieldReflectSingle::~EffectCCrFieldReflectSingle() {}
