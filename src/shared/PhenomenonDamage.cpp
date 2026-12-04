// Damage: the amount after defense or INT, resist rates, a random spread
// and guards; a physical hit can miss, be critical, kill outright or cause
// a condition. Placeholder names.
// Batch 57: MindRate's PhenomenonInterp float swap is the same as
// PhenomenonSealLetters Apply (see there for what was tried).
#include "game/Phenomenon.h"
#include "game/Random.h"

extern "C" double pow(double, double);
extern "C" double floor(double);
extern "C" double ceil(double);

// Unreferenced in this unit; kept as in the original.
static const u32 sDamageUnk[4] = {0, 0, 6, 0};

static inline void SetFlag(u8& flags, const u8& flag) {
    flags |= flag;
}

static inline f32 PowF(f32 x, f32 y) {
    return pow(x, y);
}

static inline f32 FloorF(f32 x) {
    return floor(x);
}

static inline f32 CeilF(f32 x) {
    return ceil(x);
}

static s8 Evasion(SCreature* source, SCreature* target);
static inline u8 IsGuarding(SCreature* c) {
    return c->unk4A != 0;
}

PhenomenonDamage::PhenomenonDamage(int type, int element, int amount, s16 power)
    : Phenomenon(0x5A, 0x21) {
    mType = type;
    mElement = element;
    mAmount = amount;
    mCritical = 0;
    mDamageFlags = 0;
    mDeathResist = -10000;
    mCondKind = 0x21;
    mPower = power;
}

void PhenomenonDamage::SetCritical(u8 chance) {
    mCritical = chance;
}

void PhenomenonDamage::SetCondition(int kind, const AttackInfo& info, int a, int b) {
    mCondKind = kind;
    mCondInfo = info;
    mCondA = a;
    mCondB = b;
}

void PhenomenonDamage::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mBytes[0] = mType;
    out->mDamage = 0;
    out->mCondition = 0x21;
    out->mDamageFlags = 0;
    u8 hit = 1;
    u8 critical = 0;
    u8 effective = 0;
    if (mType == 1) {
        s8 evade = Evasion(mSource, mTarget);
        if (mDamageFlags & 2) {
            evade = 0;
        }
        if (!fn_8001A740(&lbl_801ACAA4, evade)) {
            if (fn_8001A740(&lbl_801ACAA4, mCritical)) {
                critical = 1;
            }
        } else {
            hit = 0;
        }
    }
    bool immune = hit && mTarget->mParams.mSlots[0xE] == 0x18 && (mType == 0 || mType == 1);
    if (immune) {
        SetFlag(out->mDamageFlags, kImmune);
    }
    if (hit && mTarget->mHp > 0 && !immune && (int)mTarget->mState40 != 1) {
        effective = 1;
    }
    int damage = 0;
    if (hit) {
        damage = CalcDamage(2, critical);
        if (mTarget->mHp > 0) {
            u8 result;
            mTarget->Damage(mSource, damage, mPower, &result, 1);
            out->mDamageResult = result;
        }
        SetFlag(out->mDamageFlags, kHit);
    }
    if (critical) {
        SetFlag(out->mDamageFlags, kCritical);
    }
    if (mTarget->unk4A) {
        SetFlag(out->mDamageFlags, kGuarded);
    }
    if (effective) {
        ScaleCondition(damage);
    }
    if (mCondKind != 0x21 && effective) {
        PhenomenonCondition condition(mCondKind, mCondA, mCondB, mCondInfo);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        mTarget->Receive(&condition, &result, mSource);
        if (!result.mBytes[2]) {
            out->mCondition = result.mBytes[0];
        }
    }
    if (mType == 1 && effective) {
        PhenomenonDeath death(mDeathResist, mPower);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        mTarget->Receive(&death, &result, mSource);
        if (!(result.mFlags & 1) && result.mBytes[0]) {
            SetFlag(out->mDamageFlags, kKilled);
            out->mDamage = 0;
        }
    }
    out->mDamage = damage;
    out->mValueC = mTarget->mHp;
}

void PhenomenonDamage::ApplyAgain(PhenomenonResult* out) {
    if (mType == 1 || mType == 0) {
        Apply(out);
        out->mFlags |= 2;
    } else {
        Apply(out);
    }
}

// The source's INT over the target's, through a table.
f32 MindRate(SCreature* source, SCreature* target) {
    static const f32 sMindRatio[4] = {0.25f, 0.75f, 1.25f, 2.0f};
    static const f32 sMindRate[4] = {0.4f, 0.7f, 0.9f, 1.0f};
    return PhenomenonInterp(sMindRatio, sMindRate,
                            (f32)(u8)source->Base()->GetMind() / (f32)(u8)target->Base()->GetMind());
}

void PhenomenonDamage::ScaleCondition(int damage) {
    switch (mElement) {
    case 4:
        mCondB = mCondB * damage / mAmount;
        break;
    case 2:
        if (mCondKind == 6) {
            mCondB = mCondB * damage / mAmount;
        }
        break;
    case 3:
        mCondB = mCondB * damage / mAmount;
        break;
    }
}

// A word read through an inline: it renumbers the fire resist flags so
// CalcDamage gets the original registers.
static inline u32 ReadU32(u32& v) {
    return v;
}

int PhenomenonDamage::CalcDamage(int mode, u8 critical) {
    f32 amount = mAmount;
    switch (mType) {
    case 3:
        break;
    case 1:
        amount -= PowF((s16)mTarget->Base()->GetDefense(), 1.1f) / 2.0f;
        break;
    case 2:
        if (!mSource) {
            HANG();
        }
        amount *= MindRate(mSource, mTarget);
        break;
    }
    f32 base = 0.0f;
    if (amount > base) {
        base = amount;
    }
    if (mode >= 1) {
        switch (mElement) {
        case 0:
            break;
        case 1:
            base *= mTarget->GetResistRate(0);
            break;
        case 2:
            base *= mTarget->GetResistRate(1);
            break;
        case 3:
            base *= mTarget->GetResistRate(2);
            break;
        case 4:
            base *= mTarget->GetResistRate(3);
            break;
        }
    }
    if (critical && mSource) {
        if (mSource->mType & 0x10) {
            base *= 2.0f;
        } else {
            base *= 1.5f;
        }
    }
    f32 value;
    if (mType == 3) {
        value = base;
    } else {
        switch (mElement) {
        case 0:
            value = base + fn_8001ABB4(&lbl_801ACAA4, mode != 2, 1.0f + base / 20.0f);
            break;
        case 1:
            value = base + fn_8001ABB4(&lbl_801ACAA4, mode != 2, 1.0f + base / 30.0f);
            break;
        case 2:
            value = base + fn_8001ABB4(&lbl_801ACAA4, mode != 2, 1.0f + base / 12.0f);
            break;
        case 3:
            value = base + fn_8001ABB4(&lbl_801ACAA4, mode != 2, 1.0f + base / 6.0f);
            break;
        case 4:
            value = base + fn_8001ABB4(&lbl_801ACAA4, mode != 2, 1.0f + base / 20.0f);
            break;
        }
    }
    u8 guarded = IsGuarding(mTarget);
    if (mDamageFlags & 1) {
        guarded = 0;
    }
    guarded = guarded | ((int)mTarget->mState40 != 0);
    if (mode == 2) {
        switch (mType) {
        case 0:
            break;
        case 1:
            if (guarded) {
                value *= 0.5f;
            }
            break;
        }
    }
    if (mode >= 1) {
        switch (mType) {
        case 0:
        case 1:
            if (mTarget->mParams.mSlots[0xE] == 0x18) {
                value = 0.0f;
            }
            break;
        }
    }
    if (mode >= 1) {
        switch (mElement) {
        case 0:
            break;
        case 1: {
            u32 flags = ReadU32(mTarget->mResistFlags);
            if (flags & 0x81) {
                value *= 0.5f;
            }
            if (flags & 0x10000) {
                value = 0.0f;
            }
            break;
        }
        case 2:
            if (mTarget->mResistFlags & 0x204) {
                value *= 0.5f;
            }
            break;
        case 3: {
            u32 flags = mTarget->mResistFlags;
            if (flags & 0x408) {
                value *= 0.5f;
            } else if (flags & 0x20000) {
                value = 0.0f;
            }
            break;
        }
        case 4:
            if (mTarget->mResistFlags & 0x102) {
                value *= 0.5f;
            }
            break;
        }
    }
    if (mode == 2) {
        switch (mType) {
        case 0:
        case 1:
            if ((int)mTarget->mState40 == 1) {
                value = 0.0f;
            }
            break;
        }
    }
    if (mode == 2 && (int)mTarget->unk2 == 0x68 && (mTarget->mFlags23 & 0x40)) {
        value = 0.0f;
        if (mDamageFlags & 4) {
            value = fn_8001A938(&lbl_801ACAA4, 0, 5);
        }
    }
    switch (mKind) {
    case 0x13:
    case 0x14:
        value *= 0.8f;
        break;
    case 0x15:
    case 0x16:
    case 0x21:
        break;
    }
    int result = value >= 0.0f ? FloorF(0.5f + value) : CeilF(value - 0.5f);
    result = result < 999 ? result : 999;
    return result > 0 ? result : 0;
}

// The chance (percent) that the target evades the source's attack.
static s8 Evasion(SCreature* source, SCreature* target) {
    if (!source) {
        HANG();
    }
    if (!target) {
        HANG();
    }
    int chance = 100.0f * (f32)((u8)target->Base()->GetAgility() - (u8)source->Base()->GetAgility()) / 256.0f;
    chance = chance > 0 ? chance : 0;
    chance += 3;
    chance -= source->GetHitBonus();
    chance += target->GetEvadeBonus();
    if (source->mParams.mSlots[0] == 0) {
        chance += 55;
    }
    if (source->mParams.mSlots[4] == 6) {
        chance += 65;
    }
    if (target->mParams.mSlots[4] == 6) {
        chance -= 50;
    }
    chance = chance < 100 ? chance : 100;
    chance = chance > 0 ? chance : 0;
    if (target->mParams.mSlots[2] == 3 || target->mParams.mSlots[2] == 4) {
        chance = 0;
    }
    if ((int)target->mState40 != 0) {
        chance = 0;
    }
    return chance;
}

PHENOMENON_DEFINE_CG(PhenomenonDamage, 0x41)

