// Restores the target's power to full. Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonHealPowComplete::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    ((CCreature*)mTarget)->SetPower(mTarget->Base()->GetMaxPower());
    out->mValue = mTarget->mPower;
}

PHENOMENON_DEFINE(PhenomenonHealPowComplete, 0x16)
