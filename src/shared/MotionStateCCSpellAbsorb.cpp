// The absorb spells (alone and client): life or power is drained from
// every target (target kinds 0xA and 0xC); a shot flies back from each one
// that gave something, and 24 frames in the total is shown above the
// caster. Also defines the absorb message and effect helpers shared with
// MotionStateCCSpellAbsorbReflected.
// NONMATCHING: TotalAbsorbed: register allocation of the counter, total and
// index.
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
extern "C" const char* const gMsgAbsorbLife;  // placeholder names
extern "C" const char* const gMsgAbsorbPower;

void SpellAbsorbEffect(CCreature* creature, int kind, int amount);
void SpellAbsorbFinish(CCreature* creature, int kind);

static const EffectSpec sDrainSpec = {0x5E5, 0xA, -1, 1.0f, 4, 1, 1, 6, 1, 0};
static const EffectSpec sAbsorbSpec = {0x597, 0, 0, 1.0f, 5, 0, 1, 4, 0x101, 0};

// What an absorb target carries (in ActionTarget's union).
struct AbsorbTarget {
    int mAmount;
    u8 unk4[6];
    s8 mGave;
};

class MotionStateCCSpellAbsorb : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);

    /* 0x3F4 */ s8 mGained;
    /* 0x3F6 */ s16 mTimer;
    /* 0x3F8 */ int mTotal;
    /* 0x3FC */ int mLastKind;
};

static int TotalAbsorbed(const ActionTargetList* targets);

void MotionStateCCSpellAbsorb::Enter(CCreature* owner) {
    Prepare(owner);
    mTotal = TotalAbsorbed(&mTargets);
    EffectSpec spec = sDrainSpec;
    mGained = 0;
    for (u32 i = 0; i < mTargets.mCount; i++) {
        u8 gave = 0;
        u8 reflected = 0;
        ActionTarget& t = mTargets[i];
        switch (t.mKind) {
        case 0xA:
            mTargets[i];
            spec.mVariant = 6;
            if (((AbsorbTarget*)t.mRaw)->mGave) {
                gave = 1;
            }
            break;
        case 0xC:
            mTargets[i];
            spec.mVariant = 7;
            if (((AbsorbTarget*)t.mRaw)->mGave) {
                gave = 1;
            }
            break;
        default:
            HANG();
        }
        mTargets[i];
        if (t.mFlags & 4) {
            reflected = 1;
        }
        mGained |= gave;
        if (gave || reflected) {
            mTargets[i];
            t.Apply(owner, 10, &mParam);
            mTargets[i];
            CCreature* target = FindCreature(t.mId);
            if (!target) {
                HANG();
            }
            EffectPtr<EffectCCrShot> shot;
            shot.Set(new (4) EffectCCrShot(&spec, target, owner, 4, 0xE));
            mTargets[i];
            mLastKind = t.mKind;
        } else {
            mTargets[i];
            t.Apply(owner, 10, &mParam);
        }
    }
    mTimer = 0;
}

void MotionStateCCSpellAbsorb::Update(CCreature* owner) {
    mTimer++;
    if (mGained && mTimer == 24) {
        SpellAbsorbEffect(owner, mTechnique, mTotal);
        SpellAbsorbFinish(owner, mTechnique);
    }
    MotionStateCCMES::Update(owner);
}

static int TotalAbsorbed(const ActionTargetList* targets) {
    int count = targets->mCount;
    u32 i = 0;
    int total = 0;
    for (; i < count; i++) {
        if ((int)i >= count) {
            HANG();
        }
        const ActionTarget& t = targets->mItems[i];
        switch (t.mKind) {
        case 0xA:
            if ((int)i >= count) {
                HANG();
            }
            {
                const AbsorbTarget* a = (const AbsorbTarget*)t.mRaw;
                if (a->mGave) {
                    total += a->mAmount;
                }
            }
            break;
        case 0xC:
            if ((int)i >= count) {
                HANG();
            }
            {
                const AbsorbTarget* a = (const AbsorbTarget*)t.mRaw;
                if (a->mGave) {
                    total += a->mAmount;
                }
            }
            break;
        default:
            HANG();
        }
    }
    return total;
}

int MotionStateCCSpellAbsorb::GetHitFrame(CCreature* owner, CCreature* target) {
    return 0x18;
}

void SpellAbsorbEffect(CCreature* creature, int kind, int amount) {
    const char* format;
    switch (kind) {
    case 0xC9:
    case 0xCA:
        format = gMsgAbsorbLife;
        break;
    case 0xCB:
    case 0xCC:
        format = gMsgAbsorbPower;
        break;
    }
    char text[0x40];
    ItemFormat(text, 0x40, format, amount);
    FloatText* ft = &creature->mFloatText;
    ft->unk90 = 0;
    u32 color = gFloatTextColor;
    ft->Show(text, &color);
}

void SpellAbsorbFinish(CCreature* creature, int kind) {
    EffectSpec spec = sAbsorbSpec;
    switch (kind) {
    case 0xC9:
    case 0xCA:
        spec.mVariant = 4;
        break;
    case 0xCB:
    case 0xCC:
        spec.mVariant = 2;
        break;
    }
    DropIfDead(new (4) EffectCCr(&spec, creature));
}

int MotionStateCCSpellAbsorb::GetId() {
    return 0x58;
}
