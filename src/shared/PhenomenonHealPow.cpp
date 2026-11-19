// Restores some of the target's power. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonHealPow::PhenomenonHealPow(s16 amount) : Phenomenon(0x5A, 0x21), mAmount(amount), unk12(0) {}

void PhenomenonHealPow::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    mTarget->Base()->AddPower(mAmount);
    out->mValue = mAmount;
    out->mValueC = mTarget->mPower;
}

PHENOMENON_DEFINE(PhenomenonHealPow, 0x15)

u8 PhenomenonHealPow::V14() {
    return unk12 != 0;
}
