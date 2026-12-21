// Drains HP from the target to the source; the chance rises with the
// source's INT over the target's. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

PhenomenonAbsorbLife::PhenomenonAbsorbLife(int amount) : Phenomenon(0x5A, 0x21) {
    mAmount = amount;
}

void PhenomenonAbsorbLife::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    AbsorbResult* result = (AbsorbResult*)out;
    f32 xs[4] = {-45.0f, -10.0f, 10.0f, 45.0f};
    f32 ys[4] = {0.1f, 0.45f, 0.55f, 0.95f};
    f32 chance = PhenomenonInterp(xs, ys, (u8)mSource->Base()->GetMind() - (u8)mTarget->Base()->GetMind());
    if (RandomChanceF32(&lbl_801ACAA4, chance)) {
        int amount = CalcAmount(2);
        s16 hp = mTarget->mHp;
        if (amount > hp - 1) {
            amount = hp - 1;
        }
        u8 damage;
        mTarget->Damage(mSource, amount, 0, &damage, 1);
        result->mDamageResult = damage;
        result->mAmount = hp - mTarget->mHp;
        result->mTargetValue = mTarget->mHp;
        mSource->Heal(result->mAmount, mSource, mPower);
        result->mSourceId = mSource->mId;
        result->mSourceValue = mSource->mHp;
        result->mSuccess = 1;
    } else {
        result->mSuccess = 0;
    }
}

int PhenomenonAbsorbLife::CalcAmount(int mode) {
    f32 amount = mAmount;
    amount *= MindRate(mSource, mTarget);
    if (mode >= 1) {
        amount *= mTarget->GetResistRate(4);
    }
    if (amount > 999.0f) {
        amount = 999.0f;
    }
    if (amount > 999.0f) {
        amount = 999.0f;
    }
    return amount;
}

void PhenomenonAbsorbLife::ApplyQuiet(PhenomenonResult* out) {
    Phenomenon::ApplyQuiet(out);
    ((AbsorbResult*)out)->mSuccess = 0;
}

int PhenomenonAbsorbLife::GetAmount(u8 clamp) const {
    int amount = ((PhenomenonAbsorbLife*)this)->CalcAmount(clamp ? 1 : 0);
    int max = (s16)mTarget->Base()->GetMaxHp();
    return amount < max ? amount : max;
}

PHENOMENON_DEFINE_CG(PhenomenonAbsorbLife, 0xA)
