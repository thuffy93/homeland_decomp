// Restores the target's HP and power to full; creatures that healing hurts
// lose a quarter of their maximum HP instead. Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonHealHpPowComplete::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (!mTarget->Base()->IsUndead()) {
        mTarget->RestoreHp(mSource, mPower);
        out->mValue = mTarget->mHp;
    } else {
        s16 damage = (s16)mTarget->Base()->GetMaxHp() / 4;
        out->mType = 0x10;
        u8 result;
        mTarget->Damage(mSource, damage, mPower, &result, 1);
        out->mDamageResult = result;
        out->mValue = -damage;
        out->mValueC = mTarget->mHp;
        return;
    }
    ((CCreature*)mTarget)->SetPower(mTarget->Base()->GetMaxPower());
    out->mValueC = mTarget->mPower;
}

PHENOMENON_DEFINE(PhenomenonHealHpPowComplete, 0x12)
