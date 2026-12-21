// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/Camera.h"
#include "musyx/msl/float.h"

extern "C" {
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
void fn_80008E84(Vec3* out, const Vec2* in);       // (x, 0, y) from a Vec2
Vec2* fn_80008738(Vec2* out, const Vec3* in);      // (x, z) of a Vec3
void MovePointAlongAngle(Vec3* pos, const f32* angle, f32 distance); // move along an angle
}

// Whether a creature of the radius would be blocked at the position (alone
// 0x14310; placeholder).
u8 FieldBlocked(CameraField* field, Vec3* pos, s16* area, int a, f32 radius);

// Passes through the wall in front of the owner (to the first free spot
// within 50).
class STechniqueFeatThroughWall : public STechnique {
public:
    STechniqueFeatThroughWall(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ Vec2 mTo;
};

STechniqueFeatThroughWall::STechniqueFeatThroughWall(int id, int kind, u16 target) : STechnique(id, kind, target) {
    f32 none = FLT_MIN;
    mTo.x = none;
    mTo.y = none;
}

u8 STechniqueFeatThroughWall::CanUse(SCreature* owner, int arg) {
    if (owner->CanGuard() || owner->mNoWarp > 0 || !CanUseImpl(owner, arg, 0)) {
        return 0;
    }
    SZone* zone = owner->mZone;
    int frames = zone->mFrames;
    f32 speed = owner->Base()->WalkSpeed(0);
    f32 step = speed * frames;
    CameraField* field = ((Camera*)zone)->GetField();
    Vec3 pos;
    fn_80008E84(&pos, &owner->mPos);
    MovePointAlongAngle(&pos, &owner->mFacing, step);
    if (FieldBlocked(field, &pos, &owner->mArea, 4, owner->Base()->mRadius)) {
        return 0;
    }
    s16 area = owner->mArea;
    f32 d;
    for (d = step; d < 50.0f; d += step) {
        MovePointAlongAngle(&pos, &owner->mFacing, step);
        if (FieldBlocked(field, &pos, &area, 4, owner->Base()->mRadius)) {
            Vec2 to;
            fn_80008738(&to, &pos);
            mTo = to;
            break;
        }
    }
    return d < 50.0f;
}

void STechniqueFeatThroughWall::Execute(SCreature* owner, s16* time) {
    f32 speed = owner->Base()->WalkSpeed(0);
    *time = Vec2Distance(&owner->mPos, &mTo) / speed;
    owner->SetNoWarp(*(u16*)time, 0);
    Broadcast(owner);
}

void STechniqueFeatThroughWall::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    if (owner != target) {
        HANG();
    }
    owner->mPos = mTo;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    PhenomenonThroughWall phenomenon(&mTo);
    target->Receive(&phenomenon, &result, owner);
    msg->Add(&result);
}
