// A punch that knocks the target back: a normal attack, then (if it hit)
// the target is pushed away from the source in 1.5-unit steps while it can
// walk there. Placeholder names.
// NONMATCHING: GetAmount: the original loads mPower in the prologue and
// mTarget before mSource (scheduling).
#include "game/Phenomenon.h"
#include "game/STechnique.h"

extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to); // the angle from one point to another
extern "C" void fn_800088D0(Vec2* pos, const f32* angle, f32 distance);    // moves along an angle
u8 CanWalkTo(SCreature* c, SZone* zone, Vec2* to, int a);                  // alone 0x200B4 (Creature_2.cpp; placeholder)

// Whether the creature can't be moved (placeholder).
static inline bool Busy(SCreature* c) { return c->V74() || c->V78(); }

// Whether the attack hit (as in STechniqueDirectAttack.inc).
static inline u8 ResultHit(PhenomenonResult* r) {
    if (r->mFlags & 1) {
        return 0;
    }
    if (r->mFlags & 4) {
        return 0;
    }
    switch (r->mType) {
    case 0x28:
        return (r->unk16[0] >> 1) & 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return (r->mDamageFlags >> 1) & 1;
    }
    return 0;
}

PhenomenonStrokeBlow::PhenomenonStrokeBlow(int attack, s16 power, f32 distance) : Phenomenon(0x5A, 0x21) {
    mAttack = attack;
    mDistance = distance;
    mPower = power;
}

void PhenomenonStrokeBlow::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    BlowResult* result = (BlowResult*)out;
    result->mFlags = 0;
    result->mDamage = 0;
    if (mTarget->mParams.mSlots[0xE] == 0x18) {
        result->mDamageFlags = 1;
        return;
    }
    PhenomenonDamageNormal damage(1, mAttack, mPower);
    damage.SetCritical(mCritical);
    PhenomenonResult r;
    r.mFlags = 0;
    r.mDamageResult = 0;
    mTarget->Receive(&damage, &r, mSource);
    u8 hit = ResultHit(&r);
    result->mDamageFlags = r.mDamageFlags;
    result->mDamage = r.mDamage;
    result->mCondition = r.mCondition;
    result->mDamageResult = r.mDamageResult;
    if (hit) {
        result->mFlags |= BlowResult::kHit;
    }
    if (hit) {
        SCreature* target = mTarget;
        bool fixed = target->unk2 == 0x10E || target->unk2 == 0x10F;
        if (!fixed && target->mNoWarp <= 0) {
            Vec2 pos = target->mPos;
            f32 dir;
            f32 angle;
            fn_800087E0(&angle, &mSource->mPos, &pos);
            dir = angle;
            int steps = mDistance / 1.5f;
            f32 facing = NormalizeAngle(3.1415927f + dir);
            if (!(mTarget->mFlags23 & 0x10)) {
                mTarget->mFacing = facing;
            }
            int i;
            for (i = 0; i < steps; i++) {
                fn_800088D0(&pos, &dir, 1.5f);
                if (!CanWalkTo(mTarget, mTarget->mZone, &pos, 0)) {
                    break;
                }
                mTarget->mPos = pos;
            }
            if (i > 0) {
                result->mFlags |= BlowResult::kMoved;
            }
            result->mPos = mTarget->mPos;
            result->mSteps = i;
        }
    }
    result->mHp = mTarget->mHp;
    if (result->mFlags & 1) {
        if (Busy(mTarget)) {
            mTarget->Halt(1, 0);
        }
    }
}

// The damage the punch would do (an inline on a const blow: its loads are
// scheduled early).
static inline int BlowDamage(const PhenomenonStrokeBlow* blow, u8 clamp) {
    PhenomenonDamageNormal damage(1, blow->mAttack, blow->mPower);
    SCreature* target = blow->mTarget;
    SCreature* source = blow->mSource;
    damage.mTarget = target;
    damage.mSource = source;
    return damage.GetAmount(clamp);
}

int PhenomenonStrokeBlow::GetAmount(u8 clamp) {
    return BlowDamage(this, clamp);
}

PHENOMENON_DEFINE_CG(PhenomenonStrokeBlow, 0x28)
