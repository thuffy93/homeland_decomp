// Pushes the target back to a point, facing away from it. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonRetreat::PhenomenonRetreat(const Vec2& to) : Phenomenon(0x5A, 0x21), mTo(to), mValid(1) {}

PhenomenonRetreat::PhenomenonRetreat() : Phenomenon(0x5A, 0x21), mTo(VEC2_ZERO), mValid(0) {}

void PhenomenonRetreat::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    MoveResult* result = (MoveResult*)out;
    result->mFailed = 1;
    if (mTarget->mNoWarp > 0) {
        mValid = 0;
    }
    if (mValid) {
        if (mTo != mTarget->mPos) {
            f32 facing;
            fn_800087E0(&facing, &mTo, &mTarget->mPos);
            if (!(mTarget->mFlags23 & 0x10)) {
                mTarget->mFacing = facing;
            }
        }
        mTarget->mPos = mTo;
        result->mFailed = 0;
    }
    result->mPos = mTo;
    result->mFacing = mTarget->mFacing;
}

PHENOMENON_DEFINE_CG(PhenomenonRetreat, 0x2A)
