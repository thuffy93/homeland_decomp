// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonWarp::PhenomenonWarp() : Phenomenon(0x5A, 0x21) {}

void PhenomenonWarp::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mFailed = 1;
    if (mTarget->mNoWarp <= 0) {
        Vec2 pos;
        mTarget->mZone->GetWarpPos(mTarget->mModelId, &pos);
        mTarget->mPos = pos;
        out->mFailed = 0;
        out->mX = pos.x;
        out->mY = pos.y;
    }
}

PHENOMENON_DEFINE_CG(PhenomenonWarp, 0x2D)
