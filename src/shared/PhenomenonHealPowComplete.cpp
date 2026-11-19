// Restores the target's power to full. Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonHealPowComplete::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    mTarget->SetPower(mTarget->Base()->GetMaxPower());
    out->mValue = mTarget->mPower;
}

int PhenomenonHealPowComplete::GetId() {
    return 0x16;
}

Phenomenon* PhenomenonHealPowComplete::Clone() const {
    return new PhenomenonHealPowComplete(*this);
}
