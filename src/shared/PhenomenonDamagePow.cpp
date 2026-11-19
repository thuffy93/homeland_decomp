// Drains the target's power; a target with enough INT resists (unless it
// drains itself). Placeholder names.
#include "game/Phenomenon.h"

PhenomenonDamagePow::PhenomenonDamagePow(int amount, int resist)
    : Phenomenon(0x5A, 0x21), mAmount(amount), mResist(resist) {}

void PhenomenonDamagePow::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (mTarget == mSource || (u8)mTarget->Base()->GetMind() < mResist) {
        mTarget->Base()->AddPower(-mAmount);
    } else {
        mAmount = 0;
    }
    out->mValue = mAmount;
    out->mValueC = mTarget->mPower;
}

PHENOMENON_DEFINE(PhenomenonDamagePow, 0x17)
