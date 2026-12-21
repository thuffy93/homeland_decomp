// Seals some of the target's letters; the chance falls with the target's
// INT. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Condition.h"
#include "game/Random.h"

static const f32 sResistDiff[4] = {-45.0f, -16.0f, 20.0f, 60.0f};
static const f32 sRate[4] = {0.9f, 0.92f, 0.96f, 1.0f};

PhenomenonSealLetters::PhenomenonSealLetters(u16 letters, int resist, s16 kind)
    : Phenomenon(0x5A, 0x21), mLetters(letters), mKind(kind), mResist(resist) {}

void PhenomenonSealLetters::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    u16 sealed = 0;
    f32 rate = PhenomenonInterp(sResistDiff, sRate, PhenomenonInterpArg(mResist - (u8)mTarget->Base()->GetMind()));
    if (RandomChanceF32(&lbl_801ACAA4, rate * mTarget->GetResistRate(0xA))) {
        SCondition* condition = &mTarget->mParams;
        if (condition->AddSeal(mKind) == 0) {
            sealed = condition->Seal(mLetters);
        }
    }
    out->mHalf8 = sealed;
}

PHENOMENON_DEFINE_CG(PhenomenonSealLetters, 0x25)
