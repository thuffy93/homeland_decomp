// Walking up to a creature: within mMargin the owner's script is told
// ("onApproach" with the target, or "onGetDestination" once next to it);
// a monster that strays too far from home walks back. Placeholder names.
#include "game/SCreature.h"
#include "game/Camera.h"
#include "game/StateS.h"

extern "C" {
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
}

// Unreferenced in this unit; kept as in the original.
static const u32 sTowardCreatureUnk[4] = {0, 0, 6, 0};
// Unreferenced file statics (as in AppearanceCCreature).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    static ScriptValue Make(int raw);
};
int ScriptRawOf(void* p);

class MoveAlgorithmTowardPoint : public MoveAlgorithm {
public:
    MoveAlgorithmTowardPoint(SCreature* owner, const Vec2* point);
    virtual int V14();
    /* 0x18 */ Vec2 mPoint;
};

// Whether the creature is using technique 0xEE or 0xEF (action state 8).
static u8 IsUsingEE(SCreature* c);

// Turns the owner toward a point (unless its facing is locked).
static inline void FacePoint(SCreature* owner, Vec2* to) {
    if (owner->mPos != *to) {
        f32 angle;
        fn_800087E0(&angle, &owner->mPos, to);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
    }
}

MoveAlgorithmTowardCreature::MoveAlgorithmTowardCreature(SCreature* owner, SCreature* target, f32 range, f32 margin)
    : MoveAlgorithm(owner) {
    if (!target) {
        HANG();
    }
    mTargetId = target->mId;
    mRange = range;
    mMargin = margin;
}

void MoveAlgorithmTowardCreature::Enter() {
    mBlockedFrames = 0;
    mA = 0;
    mTimer = 600;
    SCreature* target = mOwner->mZone->Find(mTargetId);
    if (target) {
        Vec2* to = &target->mPos;
        SCreature* owner = mOwner;
        if (owner->mPos != *to) {
            f32 angle;
            fn_800087E0(&angle, &owner->mPos, to);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = angle;
            }
        }
    }
}

void MoveAlgorithmTowardCreature::Update() {
    if (((u8*)mOwner->V4C())[1] == 1) {
        OnBlocked();
        return;
    }
    if (((u8*)mOwner->V4C())[4] == 6) {
        OnConfused();
        return;
    }
    SZone* zone = mOwner->mZone;
    if (!((Camera*)zone)->GetField()) {
        HANG();
    }
    SCreature* target = zone->Find(mTargetId);
    SMonster* monster = AsMonster(mOwner);
    if (target && IsUsingEE(target)) {
        ToNull();
        mOwner->CallMethod("behave", 0, 0);
    } else if (!target || target->mHp <= 0) {
        if (monster) {
            monster->SetMove(new (monster) MoveAlgorithmTowardPoint(monster, &monster->mHome));
        } else {
            ToNull();
            mOwner->CallMethod("behave", 0, 0);
        }
        return;
    }
    if (monster && mRange >= 0.0f && monster->mStayHome
        && Vec2Distance(&monster->mPos, &monster->mHome) > monster->mWatchRange) {
        monster->SetMove(new (monster) MoveAlgorithmTowardPoint(mOwner, &monster->mHome));
        monster->SetM30Scaled(1.1f);
        return;
    }
    Vec2 to = target->mPos;
    f32 reach = mOwner->Base()->mRadius + target->Base()->mRadius;
    f32 gap = Vec2Distance(&mOwner->mPos, &to) - reach;
    if (mRange >= 0.0f && gap > mRange) {
        ToNull();
        mOwner->CallMethod("behave", 0, 0);
        return;
    }
    if (mMargin > 0.5f) {
        if (gap + reach < mMargin) {
            FacePoint(mOwner, &to);
            ScriptValue arg = ScriptValue::Make(ScriptRawOf(target->ScriptSelf()));
            mOwner->CallMethod("onApproach", 1, (int)&arg);
            return;
        }
    } else if (gap <= mMargin) {
        FacePoint(mOwner, &to);
        mOwner->StartAction();
        ToNull();
        mOwner->CallMethod("onGetDestination", 0, 0);
        return;
    }
    if (mTimer) {
        mTimer--;
    }
    if (mTimer == 0 && (mOwner->mType & 0x10)) {
        ToNull();
        mOwner->CallMethod("behave", 0, 0);
        return;
    }
    Vec2 p = to;
    MoveToward(&p, reach, 0);
}

static u8 IsUsingEE(SCreature* c) {
    int id = c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
    if (id != 8) {
        return 0;
    }
    int technique = *(int*)((u8*)c->mActionStates.Cur() + 0x1C);
    if (technique == 0xEE || technique == 0xEF) {
        return 1;
    }
    return 0;
}

int MoveAlgorithmTowardCreature::V14() {
    return 2;
}
