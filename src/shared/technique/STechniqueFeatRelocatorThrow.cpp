// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Unreferenced (a file static common to many units).
static const u32 sUnused[4] = {0, 0, 6, 0};

f32 GetDirAngle(s8 dir); // game/angle.cpp

// Where a spot search stands (FindSpot's third argument; Creature_2.cpp).
struct ThrowSpot {
    /* 0x00 */ Vec2 mPos;
    /* 0x08 */ u8 mOutside;
    /* 0x0C */ u32 mRing;
    /* 0x10 */ u32 mStep;
    /* 0x14 */ s8 mRestart;
    /* 0x15 */ s8 mOtherSide;
};

// Fills in a spot search (an inline: its arguments are loaded before the
// stores).
static inline void SetSearch(SpotSearch* s, SZone* zone, const Vec2& pos, f32 distance, f32 angle, f32 spread, f32 step,
                             int tries, int a, int b, u16 c, s16 d) {
    s->mZone = zone;
    s->mPos = pos;
    s->mDistance = distance;
    s->mAngle = angle;
    s->mSpread = spread;
    s->mStep = step;
    s->mTries = tries;
    s->mSteps = a;
    s->mMode = b;
    s->mCell = c;
    s->mAvoidCell = d;
}

// Throws the target off in one direction (per technique).
STECHNIQUE_CLASS(STechniqueFeatRelocatorThrow);

u8 FindThrowSpot(Vec2* out, f32* facing, const SCreature* owner, SCreature* target, int id);

STechniqueFeatRelocatorThrow::STechniqueFeatRelocatorThrow(int id, int kind, u16 target)
    : STechnique(id, kind, target) {}

void STechniqueFeatRelocatorThrow::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x13, owner->mModelId);
}

static void OnThrowEnd(SCreature* creature);

void STechniqueFeatRelocatorThrow::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon;
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Vec2 pos;
    f32 facing;
    if (FindThrowSpot(&pos, &facing, owner, target, mId)) {
        phenomenon = new PhenomenonTransfer(pos, NormalizeAngle(facing));
    } else {
        phenomenon = new PhenomenonTransfer();
    }
    if (phenomenon) {
        target->Receive(phenomenon, &result, owner);
        msg->Add(&result);
        delete phenomenon;
    }
    if (result.mDamageFlags == 0) {
        // (an int copy of the s16 result, extended again)
        s16 frames = VariantA(0x13, owner->mModelId);
        int wait = frames;
        target->SetNoWarp((s16)wait + 0x14, OnThrowEnd);
    }
}

// When the throw ends.
static void OnThrowEnd(SCreature* creature) {
    if (creature->CanGuard()) {
        creature->OnEscaped();
    }
}

u8 FindThrowSpot(Vec2* out, f32* facing, const SCreature* owner, SCreature* target, int id) {
    f32 angle;
    switch (id) {
    case 0x4B:
        angle = GetDirAngle(4);
        break;
    case 0x4C:
        angle = GetDirAngle(0xC);
        break;
    case 0x4D:
        angle = GetDirAngle(0);
        break;
    case 0x4E:
        angle = GetDirAngle(8);
        break;
    default:
        HANG();
    }
    SpotSearch search;
    ThrowSpot st;
    SetSearch(&search, target->mZone, owner->mPos, 20.0f, angle, 0.0f, 0.17453294f, 0, 4, 0, 0xFFFF, -1);
    st.mRestart = 1;
    if (FindSpot(target, &search, &st.mPos)) {
        *out = st.mPos;
        *facing = angle;
        return 1;
    }
    return 0;
}

// Whether the target can be thrown (the script builtins).
u8 CanRelocatorThrow(SCreature* owner, SCreature* target, int id) {
    bool fixed = target->mModelId == 0x10E || target->mModelId == 0x10F;
    if (fixed || target->mNoWarp > 0) {
        return 0;
    }
    Vec2 pos;
    f32 facing;
    return FindThrowSpot(&pos, &facing, owner, target, id);
}
