// A field around a creature (alone and client): the variant follows the
// field kind; a shown field ends when its creature's field kind is reset
// (0x21), its shadow returns, or one of two creature checks fails.
#include "game/Effect.h"
#include "game/StateCC.h"

extern const u8 gFieldVariants[4] = {0, 3, 2, 1};

static EffectSpec sSpec = {0x69B, 0, 0, 1.0f, 0, 0, 3, 0, 0, 1};

EffectCCrField::EffectCCrField(CCreature* owner, int kind, int show, int start, s16 frames) {
    if (!owner) {
        HANG();
    }
    sSpec.mStart = start;
    if (frames) {
        sSpec.mDuration = frames;
    } else {
        sSpec.mDuration = 0;
    }
    sSpec.mVariant = gFieldVariants[kind - 0x13];
    Init(&sSpec, owner);
    mShow = show;
}

EffectCCrField::~EffectCCrField() {}

u8 EffectCCrField::IsDone() {
    if (EffectCCr::IsDone()) {
        return 1;
    }
    CCreature* owner = Owner();
    if (!owner) {
        return 1;
    }
    if (mShow) {
        if (((CreatureStatus*)owner->GetStatus())->mFieldKind == 0x21 || !owner->mModel->mShadowOn) {
            return 1;
        }
        if (!owner->FieldCheckA() || !owner->FieldCheckB()) {
            return 1;
        }
    }
    return 0;
}
