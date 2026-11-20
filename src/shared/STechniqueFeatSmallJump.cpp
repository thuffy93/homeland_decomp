// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/Random.h"

// Finds a free spot around a position (Creature_2.cpp; placeholder).
int FindFreePos(CCreature* c, Vec2* out, int a, int b, Vec2* pos, f32* facing, int c2, int d, f32 radius, f32 step, u16 e);

// A short hop to a free spot near the target.
STECHNIQUE_CLASS(STechniqueFeatSmallJump);

STechniqueFeatSmallJump::STechniqueFeatSmallJump(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatSmallJump::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x13, owner->unk2);
}

static void OnJumpEnd(SCreature* creature);

void STechniqueFeatSmallJump::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Vec2 pos;
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    int spots = FindFreePos(target->Base(), &pos, -1, target->V84(), &target->mPos, &target->mFacing, 0x20, 0, 20.0f, 0.09817477f, 0xFFFF);
    if (spots <= 0) {
        pos = target->mPos;
    } else {
        int spot = fn_8001A830(&lbl_801ACAA4, 1, spots);
        if (FindFreePos(target->Base(), &pos, spot, target->V84(), &target->mPos, &target->mFacing, 0x20, 0, 20.0f, 0.09817477f, 0xFFFF) <= 0) {
            HANG();
        }
    }
    PhenomenonTransfer phenomenon(pos, target->mFacing);
    target->Receive(&phenomenon, &result, owner);
    msg->Add(&result);
    if (result.mDamageFlags == 0) {
        if (mId != 0x49 && mId != 0x4A) {
            HANG();
        }
        // Draft: the original extends VariantA's result into a fresh
        // register (an int conversion); this extends it in place.
        int wait = VariantA(0x13, owner->unk2);
        target->SetNoWarp(wait + 0x14, OnJumpEnd);
    }
}

// When the jump ends.
static void OnJumpEnd(SCreature* creature) {
    if (creature->CanGuard()) {
        creature->OnEscaped();
    }
}
