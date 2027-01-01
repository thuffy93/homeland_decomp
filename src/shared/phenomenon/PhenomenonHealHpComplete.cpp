// Restores the target's HP to full; creatures that healing hurts lose a
// quarter of their maximum HP instead. Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonHealHpComplete::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (mNoHarm || !mTarget->Base()->IsUndead()) {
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
    }
}

PHENOMENON_DEFINE(PhenomenonHealHpComplete, 0x11)
