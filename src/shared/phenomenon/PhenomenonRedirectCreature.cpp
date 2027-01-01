// Moves the target to a point. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonRedirectCreature::PhenomenonRedirectCreature(const Vec2& to)
    : Phenomenon(0x5A, 0x21), mTo(to), mValid(1) {}

PhenomenonRedirectCreature::PhenomenonRedirectCreature() : Phenomenon(0x5A, 0x21), mTo(VEC2_ZERO), mValid(0) {}

void PhenomenonRedirectCreature::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    MoveResult* result = (MoveResult*)out;
    result->mFailed = 1;
    if (mTarget->mNoWarp > 0) {
        mValid = 0;
    }
    if (mValid) {
        if (mTo != mTarget->mPos) {
            f32 facing;
            fn_800087E0(&facing, &mTarget->mPos, &mTo);
        }
        mTarget->mPos = mTo;
        result->mFailed = 0;
    }
    result->mPos = mTo;
    result->mFacing = mTarget->mFacing;
}

PHENOMENON_DEFINE_CG(PhenomenonRedirectCreature, 0x2B)
