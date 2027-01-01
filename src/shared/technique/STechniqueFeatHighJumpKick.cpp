// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// Unreferenced (a file static common to many units).
static const u32 sUnused[4] = {0, 0, 6, 0};

// Where a spot search stands (FindSpot's third argument; Creature_2.cpp).
struct KickSpot {
    /* 0x00 */ Vec2 mPos;
    /* 0x08 */ u8 mOutside;
    /* 0x0C */ u32 mRing;
    /* 0x10 */ u32 mStep;
    /* 0x14 */ s8 mRestart;
    /* 0x15 */ s8 mOtherSide;
};

// Jumps behind the target and kicks it.
class STechniqueFeatHighJumpKick : public STechnique {
public:
    STechniqueFeatHighJumpKick(u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    int Rate(SCreature* owner, bool flag);
};

STechniqueFeatHighJumpKick::STechniqueFeatHighJumpKick(u16 target)
    : STechnique(0x92, gTechniqueInfo[0x92].mClass, target) {}

void STechniqueFeatHighJumpKick::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = 0x6E;
}

static void OnKickEnd(SCreature* creature);

// The direction from one point to another.
static inline const f32& Facing(f32* angle, const Vec2* from, const Vec2* to) {
    fn_800087E0(angle, from, to);
    return *angle;
}

void STechniqueFeatHighJumpKick::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon;
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Vec2 at = target->mPos;
    SpotSearch search;
    search.mZone = owner->mZone;
    search.mPos = at;
    search.mDistance = 1.0f + (target->Base()->mRadius + owner->Base()->mRadius);
    f32 angle;
    AngleBetween(&angle, target->Base(), owner->Base());
    search.mAngle = angle;
    search.mSpread = 2.0f;
    search.mStep = 0.34906587f;
    search.mTries = 2;
    search.mSteps = 9;
    search.mMode = 0;
    search.mCell = 0xFFFF;
    search.mAvoidCell = -1;
    KickSpot st;
    st.mRestart = 1;
    u8 found = FindSpot(owner, &search, &st.mPos);
    if (!found) {
        search.mMode = 3;
        st.mRestart = 1;
        found = FindSpot(owner, &search, &st.mPos);
    }
    if (found) {
        f32 facing;
        phenomenon = new PhenomenonMoveLocDir(st.mPos, Facing(&facing, &st.mPos, &at));
    } else {
        phenomenon = new PhenomenonMoveLocDir();
    }
    if (phenomenon) {
        owner->Receive(phenomenon, &result, owner);
        msg->Add(&result);
        delete phenomenon;
        if (result.mCondition == 0) {
            owner->SetNoWarp(0x6E, OnKickEnd);
            Phenomenon* kick = new PhenomenonDamageNormal(1, 1.15f * (s16)owner->Base()->GetAttack(1), 0x6E);
            target->Receive(kick, &result, owner);
            msg->Add(&result);
            delete kick;
        }
    }
}

// When the jump ends.
static void OnKickEnd(SCreature* creature) {
    creature->OnEscaped();
}

int STechniqueFeatHighJumpKick::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* phenomenon = new PhenomenonDamageNormal(1, 1.15f * (s16)owner->Base()->GetAttack(1), 0x6E);
    int result = target->WouldReceive(owner, mId, phenomenon, flag ? 1 : 0);
    delete phenomenon;
    return result;
}

int STechniqueFeatHighJumpKick::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of this technique (TechniqueRates145B70.cpp; placeholder).
int RateHighJumpKick(SCreature* owner, SCreature* target, bool flag) {
    STechniqueFeatHighJumpKick technique(target->mId);
    return technique.Rate(owner, flag);
}
