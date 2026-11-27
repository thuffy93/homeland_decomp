// Gives a player experience (15% more with weapon 0x28 against certain
// creatures). Placeholder names.
#include "game/Phenomenon.h"

PhenomenonAddExp::PhenomenonAddExp(int exp) : Phenomenon(0x5A, 0x21), mExp(exp), unk14(0) {}

void PhenomenonAddExp::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    AddExpResult* result = (AddExpResult*)out;
    if (mTarget->mType == 0x8011 || mTarget->mType == 0x8014) {
        int exp = mExp;
        if (mTarget->GetWeapon() && mTarget->GetWeapon()->mItem == 0x28 && mSource && (mSource->mType & 0x20)) {
            exp *= 1.15f;
        }
        SFellow* fellow = FellowOf(mTarget);
        if (fellow && !fellow->mLeader) {
            exp = 0;
        } else if (mTarget->mHp > 0) {
            mTarget->AddExp(exp);
        } else {
            exp = 0;
        }
        result->mExp = exp;
        result->mTotalExp = mTarget->mExp;
        result->mHp = mTarget->mHp;
        result->mPower = mTarget->mPower;
    }
}

PHENOMENON_DEFINE(PhenomenonAddExp, 0x13)

u8 PhenomenonAddExp::V14() {
    return unk14 != 0;
}
