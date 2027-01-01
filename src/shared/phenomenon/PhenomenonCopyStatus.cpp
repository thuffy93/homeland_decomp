// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonCopyStatus::PhenomenonCopyStatus(int param) : Phenomenon(0x5A, 0x21), mParam(param) {}

void PhenomenonCopyStatus::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    switch (mParam) {
    case 0:
        mSource->mBaseParams[0] = mTarget->Base()->GetForce();
        break;
    case 1:
        mSource->mBaseParams[1] = mTarget->Base()->GetAgility();
        break;
    case 2:
        mSource->mBaseParams[2] = mTarget->Base()->GetMind();
        break;
    }
    out->mSuccess = mParam;
}

PHENOMENON_DEFINE_CG(PhenomenonCopyStatus, 0x33)
