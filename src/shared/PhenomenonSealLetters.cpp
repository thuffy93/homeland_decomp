// Seals some of the target's letters; the chance falls with the target's
// INT. Placeholder names.
// NONMATCHING: Apply (99.5%): PhenomenonInterp's x gets f5 and y0/x0 f4/f3
// (original x f3, y0 f5, x0 f4). Batch 57 tried: sealed/rate declared up front
// in both orders, a float or int diff local, an s32 cast, a local copy of the
// inline with all 24 declare-up-front orders of y1/x1/y0/x0 (best 99.69%), dx/dy
// temporaries, a t = (x - x0) / (x1 - x0) form; decomp-permuter (C++ harness,
// 10 min) found nothing. PhenomenonDamage MindRate has the same swap.
#include "game/Phenomenon.h"
#include "game/Condition.h"
#include "game/Random.h"

static const f32 sResistDiff[4] = {-45.0f, -16.0f, 20.0f, 60.0f};
static const f32 sRate[4] = {0.9f, 0.92f, 0.96f, 1.0f};

PhenomenonSealLetters::PhenomenonSealLetters(u16 letters, int resist, s16 kind)
    : Phenomenon(0x5A, 0x21), mLetters(letters), mKind(kind), mResist(resist) {}

void PhenomenonSealLetters::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    u16 sealed = 0;
    f32 rate = PhenomenonInterp(sResistDiff, sRate, mResist - (u8)mTarget->Base()->GetMind());
    if (fn_8001A790(&lbl_801ACAA4, rate * mTarget->GetResistRate(0xA))) {
        SCondition* condition = &mTarget->mParams;
        if (condition->AddSeal(mKind) == 0) {
            sealed = condition->Seal(mLetters);
        }
    }
    out->mHalf8 = sealed;
}

PHENOMENON_DEFINE_CG(PhenomenonSealLetters, 0x25)
