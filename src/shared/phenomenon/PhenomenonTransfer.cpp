// Moves the target to a point with a facing (not models 0x10E/0x10F).
// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonTransfer::PhenomenonTransfer(const Vec2& to, const f32& facing)
    : Phenomenon(0x5A, 0x21), mTo(to), mFacing(facing), mValid(1) {}

PhenomenonTransfer::PhenomenonTransfer() : Phenomenon(0x5A, 0x21), mTo(VEC2_ZERO) {
    mFacing = NormalizeAngle(0.0f);
    mValid = 0;
}

void PhenomenonTransfer::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    MoveResult* result = (MoveResult*)out;
    result->mReason = 1;
    bool fixed = mTarget->mModelId == 0x10E || mTarget->mModelId == 0x10F;
    if (fixed) {
        mValid = 0;
        result->mReason = 2;
    }
    if (mTarget->mNoWarp > 0) {
        mValid = 0;
    }
    if (mValid) {
        mTarget->mPos = mTo;
        if (!(mTarget->mFlags23 & 0x10)) {
            mTarget->mFacing = mFacing;
        }
        result->mReason = 0;
        SCreature* target = mTarget;
        bool halt = target->V74() || target->V78();
        if (halt) {
            mTarget->Halt(1, 0);
        }
    }
    result->mPos = mTo;
    result->mFacing = mFacing;
    result->mFailed = mTarget->mGuarding != 0;
}

PHENOMENON_DEFINE_CG(PhenomenonTransfer, 0x29)
