// A phenomenon on the host: gives (or takes away) a condition. Placeholder
// names.
#include "game/Phenomenon.h"
#include "game/Random.h"

void GiftPrepare(SCreature* owner); // alone 0xF526C (placeholder)

static const u32 sRodataHead[4] = {0, 0, 6, 0};

AttackInfo::AttackInfo(s16 v0, s8 w0, s16 v1, s8 w1, s16 v2, s8 w2) {
    if (!w0) {
        HANG();
    }
    mValues[0] = v0;
    mWeights[0] = w0;
    mValues[1] = v1;
    mWeights[1] = w1;
    mValues[2] = v2;
    mWeights[2] = w2;
}

s16 AttackInfo::Choose() {
    s8 sums[3];
    sums[0] = mWeights[0];
    for (int i = 1; i < 3; i++) {
        sums[i] = sums[i - 1] + mWeights[i];
    }
    s8 pick = RandomRangeS8(&gRandom, 1, sums[2]);
    if (pick < 1 || pick > sums[2]) {
        HANG();
    }
    for (int i = 0; i < 3; i++) {
        if (pick <= sums[i]) {
            if (!mWeights[i]) {
                HANG();
            }
            return mValues[i];
        }
    }
    HANG();
}

PhenomenonCondition::PhenomenonCondition(int kind, int a) : Phenomenon(0x5A, 0x21), mKind10(kind) {
    mMode = a;
}

PhenomenonCondition::PhenomenonCondition(int kind, int a, const AttackInfo& info)
    : Phenomenon(0x5A, 0x21), mKind10(kind), mInfo(info) {
    mMode = a;
}

PhenomenonCondition::PhenomenonCondition(int kind, int a, int b, const AttackInfo& info)
    : Phenomenon(0x5A, 0x21), mKind10(kind), mStrength(b), mInfo(info) {
    mMode = a;
}

// A piecewise-linear curve through four points.
static inline f32 Interp(const f32& x, const f32* xs, const f32* ys) {
    f32 y0;
    f32 x0;
    int i;
    for (i = 0; i < 4; i++) {
        if (x <= xs[i]) {
            break;
        }
    }
    if (i == 0) {
        return ys[i];
    }
    if (i == 4) {
        return ys[3];
    }
    y0 = ys[i - 1];
    x0 = xs[i - 1];
    return y0 + (ys[i] - y0) * (x - x0) / (xs[i] - x0);
}

static inline void CheckKind(int kind) {
    if (kind < 0 || kind >= CONDITION_COUNT) {
        HANG();
    }
}

void PhenomenonCondition::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    SCondition* cond = &mTarget->mParams;
    if (mKind10 == 0xB && (mMode == 2 || mMode == 3) && cond->mSlots[7] == 0xC) {
        mKind10 = 0xC;
    }
    out->mBytes[0] = mKind10;
    out->mBytes[1] = mMode;
    switch (mMode) {
    case 0:
    case 1:
        out->mBytes[2] = 1;
        break;
    case 2:
    case 3:
        out->mBytes[2] = 1;
        break;
    }
    switch (mMode) {
    case 0:
        CheckKind(mKind10);
        if (!RandomChanceF32(&gRandom, Chance(2))) {
            if (mKind10 == 3) {
                mKind10 = 0;
                Apply(out);
            }
            break;
        }
    case 1:
        CheckKind(mKind10);
        out->mBytes[2] = cond->AddTemporary(mKind10, mInfo.Choose(), 0);
        break;
    case 2:
        if (!Roll()) {
            break;
        }
    case 3: {
        int kind = mKind10;
        if (kind >= 0 && kind < CONDITION_COUNT) {
            if (cond->mSlots[cond->Find(kind)] == kind) {
                cond->Clear(mKind10);
                out->mBytes[2] = 0;
            }
        } else if (kind == 0x1E) {
            if (cond->mSlots[0] != CONDITION_NONE || cond->mSlots[1] != CONDITION_NONE || cond->mSlots[2] != CONDITION_NONE) {
                ClearFirst();
                out->mBytes[2] = 0;
            }
        } else if (kind == 0x1F) {
            u8 id = cond->mSlots[2];
            if (id != CONDITION_NONE) {
                cond->Clear(id);
                out->mBytes[2] = 0;
                out->mBytes[0] = id;
            }
        } else if (kind == 0x20) {
            if (cond->mSlots[0xC] != CONDITION_NONE) {
                cond->Clear(cond->mSlots[0xC]);
                out->mBytes[2] = 0;
            }
        } else if (kind == 0x1C) {
            ClearAll();
            out->mBytes[2] = 0;
        } else if (kind == 0x1D) {
            ClearTemporary();
            out->mBytes[2] = 0;
        } else {
            HANG();
        }
        break;
    }
    default:
        HANG();
    }
}

// The chance (0-1) that the condition takes, from the target's parameter
// against mB, scaled by the target's resistance when resist >= 1.
f32 PhenomenonCondition::Chance(int resist) const {
    int kind = 0xD;
    f32 chance;
    switch (mKind10) {
    case 0: {
        static const f32 xs[4] = {-45.0f, -20.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.2f, 0.35f, 0.5f, 0.7f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetAgility(), xs, ys);
        kind = 5;
        break;
    }
    case 1: {
        static const f32 xs[4] = {-40.0f, -16.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.15f, 0.3f, 0.45f, 0.7f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetMind(), xs, ys);
        kind = 6;
        break;
    }
    case 2: {
        static const f32 xs[4] = {-50.0f, -20.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.25f, 0.5f, 0.6f, 0.8f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetAgility(), xs, ys);
        kind = 7;
        break;
    }
    case 3: {
        static const f32 xs[4] = {-40.0f, -16.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.1f, 0.3f, 0.4f, 0.6f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetAgility(), xs, ys);
        kind = 7;
        break;
    }
    case 4: {
        static const f32 xs[4] = {-40.0f, -16.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.1f, 0.25f, 0.45f, 0.6f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetMind(), xs, ys);
        kind = 7;
        break;
    }
    case 6: {
        static const f32 xs[4] = {-40.0f, -16.0f, 16.0f, 60.0f};
        static const f32 ys[4] = {0.1f, 0.2f, 0.3f, 0.55f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetAgility(), xs, ys);
        kind = 8;
        break;
    }
    case 7: {
        static const f32 xs[4] = {-40.0f, -20.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.25f, 0.5f, 0.7f, 0.8f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetForce(), xs, ys);
        kind = 9;
        break;
    }
    case 10: {
        static const f32 xs[4] = {-45.0f, -20.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.15f, 0.4f, 0.5f, 0.75f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetMind(), xs, ys);
        kind = 0xA;
        break;
    }
    case 9: {
        static const f32 xs[4] = {-45.0f, -16.0f, 20.0f, 60.0f};
        static const f32 ys[4] = {0.9f, 0.92f, 0.96f, 1.0f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetMind(), xs, ys);
        kind = 0xA;
        break;
    }
    case 11: {
        static const f32 xs[4] = {-45.0f, -16.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.15f, 0.45f, 0.55f, 0.95f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetAgility(), xs, ys);
        kind = 0xB;
        break;
    }
    case 12: {
        static const f32 xs[4] = {-45.0f, -16.0f, 24.0f, 60.0f};
        static const f32 ys[4] = {0.25f, 0.4f, 0.5f, 0.95f};
        chance = Interp(mStrength - (u8)mTarget->Base()->GetAgility(), xs, ys);
        kind = 0xB;
        break;
    }
    default:
        HANG();
    }
    if (resist >= 1 && kind != 0xD) {
        chance *= mTarget->GetResistRate(kind);
    }
    return chance;
}

static inline f32 HpRate(s16 hp, SCreature* c) {
    return (f32)hp / (f32)c->Base()->GetMaxHp();
}

// Whether a cure of condition 0xB/0xC works: likelier the lower the
// target's HP.
bool PhenomenonCondition::Roll() {
    int kind;
    SCondition* cond;
    cond = &mTarget->mParams;
    kind = mKind10;
    if (cond->mSlots[cond->Find(kind)] != kind) {
        return 0;
    }
    f32 chance;
    switch (mKind10) {
    case 0xB: {
        static const f32 xs[4] = {0.0f, 0.3f, 0.7f, 1.0f};
        static const f32 ys[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        f32 rate = HpRate((s16)(int)mTarget->mHp, mTarget);
        chance = Interp(rate, xs, ys);
        break;
    }
    case 0xC: {
        static const f32 xs[4] = {0.0f, 0.3f, 0.7f, 1.0f};
        static const f32 ys[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        f32 rate = HpRate((s16)(int)mTarget->mHp, mTarget);
        chance = Interp(rate, xs, ys);
        break;
    }
    default:
        HANG();
    }
    return RandomChanceF32(&gRandom, chance);
}

u8 PhenomenonCondition::ClearAll() {
    SCondition* cond;
    u8 cleared;
    int i;
    cleared = 0;
    cond = &mTarget->mParams;
    GiftPrepare(mTarget);
    for (i = 0; i < CONDITION_COUNT; i++) {
        if (cond->mSlots[cond->Find(i)] == i) {
            cond->Clear(i);
            cleared = 1;
        }
    }
    return cleared;
}

u8 PhenomenonCondition::ClearTemporary() {
    SCondition* cond;
    int i;
    u8 cleared;
    cleared = 0;
    cond = &mTarget->mParams;
    for (i = 0; i < CONDITION_COUNT; i++) {
        if (!cond->IsPermanent(i) && cond->mSlots[cond->Find(i)] == i) {
            cond->Clear(i);
            cleared = 1;
        }
    }
    return cleared;
}

void PhenomenonCondition::ClearFirst() {
    SCondition* cond = &mTarget->mParams;
    if (cond->mSlots[0] != CONDITION_NONE) {
        cond->Clear(cond->mSlots[0]);
    }
    if (cond->mSlots[1] != CONDITION_NONE) {
        cond->Clear(cond->mSlots[1]);
    }
    if (cond->mSlots[2] != CONDITION_NONE) {
        cond->Clear(cond->mSlots[2]);
    }
}

int PhenomenonCondition::GetAmount(u8 clamp) const {
    switch (mMode) {
    case 0:
        CheckKind(mKind10);
        return 100.0f * Chance(clamp ? 1 : 0);
    case 1:
    case 2:
    case 3:
        break;
    }
    return 0;
}

PHENOMENON_DEFINE_CG(PhenomenonCondition, 0x24)
