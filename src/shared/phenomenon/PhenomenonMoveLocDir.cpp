// Puts the target at a point with a facing. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonMoveLocDir::PhenomenonMoveLocDir(const Vec2& to, const f32& facing)
    : Phenomenon(0x5A, 0x21), mTo(to), mFacing(facing), mValid(1) {}

PhenomenonMoveLocDir::PhenomenonMoveLocDir() : Phenomenon(0x5A, 0x21), mTo(VEC2_ZERO), mValid(0) {}

void PhenomenonMoveLocDir::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    MoveResult* result = (MoveResult*)out;
    result->mFailed = 1;
    if (mTarget->mNoWarp > 0) {
        mValid = 0;
    }
    if (mValid) {
        mTarget->mPos = mTo;
        if (!(mTarget->mFlags23 & 0x10)) {
            mTarget->mFacing = mFacing;
        }
        result->mFailed = 0;
    }
    result->mPos = mTarget->mPos;
    result->mFacing = mTarget->mFacing;
}

PHENOMENON_DEFINE_CG(PhenomenonMoveLocDir, 0x2C)
