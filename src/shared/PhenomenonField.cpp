// Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonField::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    mTarget->mParams.SetField(mField, mArg1, mArg2);
    out->mBytes[0] = mField;
    out->mBytes[1] = mTarget->mParams.mField;
}

PHENOMENON_DEFINE_CG(PhenomenonField, 0x32)
