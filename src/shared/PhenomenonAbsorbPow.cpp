// Drains power from the target to the source; the chance rises with the
// source's INT over the target's. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

static f32 Chance(SCreature* source, SCreature* target);

PhenomenonAbsorbPow::PhenomenonAbsorbPow(int amount) : Phenomenon(0x5A, 0x21) {
    mAmount = amount;
}

void PhenomenonAbsorbPow::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    AbsorbResult* result = (AbsorbResult*)out;
    if (RandomChanceF32(&lbl_801ACAA4, Chance(mSource, mTarget))) {
        result->mSourceId = mSource->mId;
        int power;
        int amount = mAmount;
        amount *= MindRate(mSource, mTarget);
        amount *= mTarget->GetResistRate(4);
        power = (s16)mTarget->mPower;
        mTarget->Base()->AddPower(-amount);
        result->mAmount = (s16)power - mTarget->mPower;
        if (result->mAmount < 0) {
            HANG();
        }
        result->mTargetValue = mTarget->mPower;
        mSource->Base()->AddPower(result->mAmount);
        result->mSourceValue = mSource->mPower;
        result->mSuccess = 1;
    } else {
        result->mSuccess = 0;
    }
}

void PhenomenonAbsorbPow::ApplyQuiet(PhenomenonResult* out) {
    Phenomenon::ApplyQuiet(out);
    ((AbsorbResult*)out)->mSuccess = 0;
}

static f32 Chance(SCreature* source, SCreature* target) {
    f32 xs[4] = {-35.0f, -10.0f, 10.0f, 45.0f};
    f32 ys[4] = {0.1f, 0.35f, 0.45f, 0.95f};
    return PhenomenonInterp(xs, ys, (u8)source->Base()->GetMind() - (u8)target->Base()->GetMind());
}

int PhenomenonAbsorbPow::GetAmount(u8 clamp) const {
    return 100.0f * Chance(mSource, mTarget);
}

PHENOMENON_DEFINE_CG(PhenomenonAbsorbPow, 0xC)
