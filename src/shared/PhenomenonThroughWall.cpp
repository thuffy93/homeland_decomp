// Placeholder names.
#include "game/Phenomenon.h"

extern f32 __float_min;

PhenomenonThroughWall::PhenomenonThroughWall(Vec2* to) : Phenomenon(0x5A, 0x21) {
    mTo = *to;
}

void PhenomenonThroughWall::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (mTo.x == __float_min && mTo.y == __float_min) {
        out->mFailed = 0;
    } else {
        out->mFailed = 1;
        out->mX = mTo.x;
        out->mY = mTo.y;
    }
}

PHENOMENON_DEFINE_CG(PhenomenonThroughWall, 0x3C)
