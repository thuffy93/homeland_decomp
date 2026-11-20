// Turns a disguised creature back into its own form. Placeholder names.
#include "game/Phenomenon.h"

void ConditionClear(SCondition* cond, int kind); // alone 0x11414 (placeholder)

class PhenomenonRevertDisguise : public Phenomenon {
public:
    PhenomenonRevertDisguise(u8 form, SCreature* source, SCreature* target);
    PHENOMENON_DECLARE();
    /* 0x10 */ u8 mForm;
};

PhenomenonRevertDisguise::PhenomenonRevertDisguise(u8 form, SCreature* source, SCreature* target)
    : Phenomenon(target, source, 0x5A, 0x21) {
    mForm = form;
}

void PhenomenonRevertDisguise::Apply(PhenomenonResult* out) {
    switch (mForm) {
    case 0x3F:
        out->mByteC = 0;
        break;
    case 0x40:
        out->mByteC = 1;
        break;
    }
    SCondition* cond = &mSource->mParams;
    if (cond->mStatus[0xB] != 0x21) {
        ConditionClear(cond, 0xB);
    }
    SCreature* player = (mSource->mType & 0x10) ? mSource : 0;
    if (player) {
        u8 look[4];
        player->V154(look);
        for (int i = 0; i < 4; i++) {
            out->mBytes[i] = look[i];
        }
    }
    mTarget = mSource;
    *(u16*)((u8*)mTarget + 0x24) = 0;
    *((u8*)mTarget + 0x160) = mForm;
    Phenomenon::Apply(out);
}

PHENOMENON_DEFINE_CG(PhenomenonRevertDisguise, 0x31)
