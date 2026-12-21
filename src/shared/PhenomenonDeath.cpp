// Instant death: the chance falls with the target's INT. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

// Unreferenced in this unit; kept as in the original.
static const u32 sDeathUnk[4] = {0, 0, 6, 0};
static const f32 sResistDiff[4] = {-30.0f, -16.0f, 20.0f, 50.0f};
static const f32 sRate[4] = {0.0f, 0.15f, 0.25f, 0.7f};

PhenomenonDeath::PhenomenonDeath(int resist, s16 power) : Phenomenon(0x5A, 0x21), mResist(resist) {
    mPower = power;
}

void PhenomenonDeath::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    f32 rate;
    if (mResist == 100000) {
        rate = 1.0f;
        switch (mTarget->unk2) {
        case 0x67:
        case 0x68:
        case 0x135:
            rate = 0.0f;
            break;
        }
    } else {
        rate = PhenomenonInterp(sResistDiff, sRate, mResist - (u8)mTarget->Base()->GetMind()) *
               mTarget->GetResistRate(0xC);
    }
    rate = rate < 1.0f ? rate : 1.0f;
    rate = rate > 0.0f ? rate : 0.0f;
    if (RandomChanceF32(&lbl_801ACAA4, rate)) {
        mTarget->Kill(mSource, mPower);
        out->mSuccess = 1;
    } else {
        out->mSuccess = 0;
    }
}

PHENOMENON_DEFINE(PhenomenonDeath, 1)
