// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/Random.h"

// Finds a free spot around a position (Creature_2.cpp; placeholder).
int FindFreePos(CCreature* c, Vec2* out, int a, int b, Vec2* pos, f32* facing, int c2, int d, f32 radius, f32 step, u16 e);

// Moves the target next to the owner.
STECHNIQUE_CLASS(STechniqueFeatTransfer);

STechniqueFeatTransfer::STechniqueFeatTransfer(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatTransfer::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x13, owner->mModelId);
}

void STechniqueFeatTransfer::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Vec2 pos;
    Phenomenon* phenomenon;
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    int spots = 0;
    f32 radius = 2.0f + owner->Base()->mRadius + target->Base()->mRadius;
    if ((u8)target->V114() <= 1) {
        spots = FindFreePos(owner->Base(), &pos, -1, owner->V84(), &owner->mPos, &owner->mFacing, 0x20, 0, radius, 0.09817477f, 0xFFFF);
    }
    if (spots <= 0) {
        phenomenon = new PhenomenonTransfer();
    } else {
        int spot = RandomRangeU8(&gRandom, 1, spots);
        if (FindFreePos(owner->Base(), &pos, spot, owner->V84(), &owner->mPos, &owner->mFacing, 0x20, 0, radius, 0.09817477f, 0xFFFF) <= 0) {
            HANG();
        }
        phenomenon = new PhenomenonTransfer(pos, target->mFacing);
    }
    target->Receive(phenomenon, &result, owner);
    if (result.mDamageFlags == 0) {
        if (mId != 0x45 && mId != 0x48) {
            HANG();
        }
        // (an int copy of the s16 result: the original keeps the copy (mr)
        // and extends it again)
        s16 frames = VariantA(0x13, owner->mModelId);
        int wait = frames;
        target->SetNoWarp((s16)wait + 0x14, 0);
    }
    msg->Add(&result);
    delete phenomenon;
}
