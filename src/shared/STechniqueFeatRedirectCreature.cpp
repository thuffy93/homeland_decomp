// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: FindRedirectSpot (95.9%): stack layout; the original has the
// search at 0x24, a byte set to 1 at 0x20 (a volatile here) and 12 more bytes
// of locals.
#include "game/STechnique.h"
#include "game/StateCC.h"

// What FindSpot searches for: a free spot around a position (placeholder
// names).
struct SpotSearch {
    /* 0x00 */ SZone* mZone;
    /* 0x04 */ Vec2 mPos;
    /* 0x0C */ f32 mDistance;
    /* 0x10 */ f32 mAngle;
    /* 0x14 */ f32 mSpread;
    /* 0x18 */ f32 mStep;
    /* 0x1C */ int mTries;
    /* 0x20 */ int m20;
    /* 0x24 */ int m24;
    /* 0x28 */ u16 m28;
    /* 0x2A */ s16 m2A;
};
u8 FindSpot(SCreature* creature, SpotSearch* search, Vec2* out); // alone 0x1F604 (Creature_2.cpp; placeholder)

// Unreferenced (a file static common to many units).
static const u32 sUnused[4] = {0, 0, 6, 0};

// Makes the target walk to a spot behind the owner.
STECHNIQUE_CLASS(STechniqueFeatRedirectCreature);

static u8 FindRedirectSpot(SCreature* owner, SCreature* target, Vec2* out);

STechniqueFeatRedirectCreature::STechniqueFeatRedirectCreature(int id, int kind, u16 target)
    : STechnique(id, kind, target) {}

void STechniqueFeatRedirectCreature::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x72, owner->unk2);
}

static void OnRedirectEnd(SCreature* creature);

void STechniqueFeatRedirectCreature::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    PhenomenonRedirectCreature* phenomenon;
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Vec2 spot;
    if (FindRedirectSpot(owner, target, &spot)) {
        phenomenon = new PhenomenonRedirectCreature(spot);
    } else {
        phenomenon = new PhenomenonRedirectCreature();
    }
    if (phenomenon) {
        owner->Receive(phenomenon, &result, owner);
        if (result.mCondition == 0) {
            s16 time = VariantB(0x72, owner->unk2);
            owner->SetNoWarp(time, OnRedirectEnd);
            owner->OnEscaped();
            owner->StartMove(new (owner) MoveAlgorithmTowardCreature(owner, target, 100000.0f, 0.5f));
        }
        msg->Add(&result);
        delete phenomenon;
    }
}

static void OnRedirectEnd(SCreature* creature) {}

// Whether there is a spot to redirect the target to (the script builtins).
u8 CanRedirect(SCreature* owner, SCreature* target) {
    Vec2 spot;
    return FindRedirectSpot(owner, target, &spot) != 0;
}

static u8 FindRedirectSpot(SCreature* owner, SCreature* target, Vec2* out) {
    SpotSearch search;
    volatile u8 fresh;
    Vec2 spot;
    f32 angle;
    search.mZone = owner->mZone;
    search.mPos = owner->mPos;
    search.mDistance = 30.0f * owner->Base()->WalkSpeed(0);
    AngleBetween(&angle, owner->Base(), target->Base());
    search.mAngle = angle;
    search.mSpread = 7.5 * owner->Base()->WalkSpeed(0);
    search.mStep = 0.017453292f;
    search.mTries = 3;
    search.m20 = 1;
    search.m24 = 0;
    search.m28 = 0xFFFF;
    search.m2A = -1;
    fresh = 1;
    if (FindSpot(owner, &search, &spot)) {
        *out = spot;
        return 1;
    }
    return 0;
}
