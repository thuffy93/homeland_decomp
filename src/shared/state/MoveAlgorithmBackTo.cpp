// Backing away to a point (facing away from it), telling the clients each
// step. Placeholder names.
#include "game/SCreature.h"
#include "game/HostMsg.h"
#include "game/Angle.h"

extern "C" {
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);
}

void SlideMoved(SCreature* creature); // alone 0xAD5D0 (placeholder)
f32 NormalizeAngle(f32 angle);

class MoveAlgorithmBackTo : public MoveAlgorithm {
public:
    MoveAlgorithmBackTo(SCreature* owner, const Vec2* point);
    virtual void Enter();
    virtual void Update();
    virtual void Exit();
    virtual int V14();

    /* 0x18 */ Vec2 mPoint;
};

MoveAlgorithmBackTo::MoveAlgorithmBackTo(SCreature* owner, const Vec2* point) : MoveAlgorithm(owner) {
    mPoint = *point;
}

void MoveAlgorithmBackTo::Enter() {
    f32 angle;
    fn_800087E0(&angle, &mPoint, &mOwner->mPos);
    if (!(mOwner->mFlags23 & 0x10)) {
        mOwner->mFacing = angle;
    }
    mOwner->mZone->Touch();
    u16 id = mOwner->mId;
    if (BeginHostMsg(0x198)) {
        HostWriteU16(id);
        HostWriteS8(1);
        EndHostMsg();
    }
}

void MoveAlgorithmBackTo::Update() {
    f32 dist;
    f32 x;
    f32 y;
    dist = Vec2Distance(&mOwner->mPos, &mPoint);
    if (dist <= 0.5f) {
        mOwner->mPos = mPoint;
    } else {
        f32 back = NormalizeAngle(3.1415927f + mOwner->mFacing);
        StepAlongAnglePtr(&mOwner->mPos, &back, dist);
    }
    mOwner->mZone->Touch();
    SCreature* owner = mOwner;
#ifdef MODULE_SERVER
    u16 id = owner->mId;
    Angle a = *(Angle*)&owner->mFacing;
    x = owner->mPos.x;
    y = owner->mPos.y;
#else
    Angle a = *(Angle*)&owner->mFacing;
    x = owner->mPos.x;
    y = owner->mPos.y;
    u16 id = owner->mId;
#endif
    if (BeginHostMsg(0x190)) {
        HostWriteU16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(a.value);
        EndHostMsg();
    }
    SlideMoved(mOwner);
    if (dist <= 0.5f) {
        mOwner->StartAction();
        ToNull();
    }
}

void MoveAlgorithmBackTo::Exit() {
    mOwner->mZone->Touch();
    u16 id = mOwner->mId;
    if (BeginHostMsg(0x198)) {
        HostWriteU16(id);
        HostWriteS8(0);
        EndHostMsg();
    }
}

int MoveAlgorithmBackTo::V14() {
    return 8;
}
