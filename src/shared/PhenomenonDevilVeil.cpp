// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonDevilVeil::PhenomenonDevilVeil(s16 time, s8 on) : Phenomenon(0x5A, 0x21), mTime(time), mOn(on) {}

void PhenomenonDevilVeil::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    mTarget->SetDevilVeil(mOn != 0, mTime);
    out->mSuccess = mOn;
}

PHENOMENON_DEFINE(PhenomenonDevilVeil, 0x3E)
