// Swaps the HP of the source and the target (unless either is at 0).
// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonExchangeLife::PhenomenonExchangeLife() : Phenomenon(0x5A, 0x21) {}

void PhenomenonExchangeLife::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    ExchangeLifeResult* result = (ExchangeLifeResult*)out;
    s16 sourceHp = (int)mSource->mHp;
    s16 targetHp = mTarget->mHp;
    if (sourceHp != 0 && targetHp != 0) {
        mSource->SetHp(targetHp);
        mTarget->SetHp(sourceHp);
    }
    result->mSourceId = mSource->mId;
    result->mSourceHp = mSource->mHp;
    result->mTargetHp = mTarget->mHp;
    result->mOldSourceHp = sourceHp;
    result->mOldTargetHp = targetHp;
}

PHENOMENON_DEFINE_CG(PhenomenonExchangeLife, 0xB)
