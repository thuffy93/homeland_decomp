// "Reveal force" (alone and client): an effect on the creature, coloured by
// how many condition slots are in use (red, yellow, green keys).
// NONMATCHING: ShowMessage (99.7%): r5/r6 swap in the colour table's runtime
// initialisation.
#include "game/StateCC.h"
#include "game/Effect.h"

void MotionEffectSound(int motion, CCreature* creature); // fn_3_5AD54 (placeholder)

struct ColorKey {
    f32 t; // -1: end
    u32 color;
};
extern "C" void fn_80007F40(Color* out, const ColorKey* keys, f32 t); // colour along keys (main.dol)

static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
// Unreferenced file statics (placeholders).
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

static const EffectSpec sSpec = {0x667, 0, 0, 1.0f, 6, 0, 0, 0, 0x100, 0};

class MotionStateCCPhRevealForce : public MotionStateCCMES {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);
};

void MotionStateCCPhRevealForce::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    ShowMessage(owner);
}

void MotionStateCCPhRevealForce::ShowMessage(CCreature* owner) {
    EffectSpec spec = sSpec;
    EffectPtr<EffectCCr> effect;
    effect.Set(new (4) EffectCCr(&spec, owner));
    if (effect.mEffect) {
        static ColorKey sKeys[] = {
            {0.2f, sRed},
            {0.5f, sYellow},
            {1.0f, sGreen},
            {-1.0f, 0xFFFFFFFF},
        };
        Color color;
        fn_80007F40(&color, sKeys, (f32)owner->mConditions.mCount / (f32)owner->mConditionMax);
        effect.mEffect->mColor = color;
    }
    MotionEffectSound(mMotion, owner);
}

int MotionStateCCPhRevealForce::GetId() {
    return 0x68;
}
