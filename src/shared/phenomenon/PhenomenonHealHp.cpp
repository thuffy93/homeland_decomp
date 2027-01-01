// Heals the target; creatures that healing hurts take the amount as damage
// instead. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonHealHp::PhenomenonHealHp(s16 amount, s16 power) : Phenomenon(0x5A, 0x21), mAmount(amount), mNoHarm(0) {
    if (amount < 0) {
        HANG();
    }
    mPower = power;
}

void PhenomenonHealHp::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    SCreature* target = mTarget;
    if (mNoHarm || !target->Base()->IsUndead()) {
        mTarget->Heal(mAmount, mSource, mPower);
        out->mValue = mAmount;
        out->mValueC = mTarget->mHp;
    } else {
        u8 result;
        mTarget->Damage(mSource, mAmount, mPower, &result, 1);
        out->mDamageResult = result;
        out->mValue = -mAmount;
        out->mValueC = mTarget->mHp;
    }
}

PHENOMENON_DEFINE(PhenomenonHealHp, 0x10)
