// The meditation aura (alone and client): ends when its creature leaves
// the meditation motion (0x39).
#include "game/Effect.h"
#include "game/StateCC.h"

static EffectSpec sSpec = {0x5C1, 0, 0, 1.0f, 4, 0, 1, 0, 1, 0};

EffectCCrMeditate::EffectCCrMeditate(CCreature* on) : EffectCCr(&sSpec, on) {}

EffectCCrMeditate::~EffectCCrMeditate() {}

u8 EffectCCrMeditate::IsDone() {
    if (EffectCCr::IsDone()) {
        return 1;
    }
    CCreature* owner = Owner();
    if (!owner) {
        return 1;
    }
    MotionStateCCreature* state = owner->mMotions.Current();
    if ((state ? state->GetId() : 0) != 0x39) {
        return 1;
    }
    return 0;
}
