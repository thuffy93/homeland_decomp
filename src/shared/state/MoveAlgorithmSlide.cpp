// Sliding toward a point (pushed), telling the clients each step; stops
// within eight walking steps of it. Placeholder names.
#include "game/SCreature.h"
#include "game/HostMsg.h"
#include "game/Angle.h"

extern "C" {
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);
double ceil(double x);
}

f32 SlideStep(SCreature* creature, f32 distance); // alone 0xAF3B8 (placeholder)
void SlideMoved(SCreature* creature);             // alone 0xAD5D0 (placeholder)

class MoveAlgorithmSlide : public MoveAlgorithm {
public:
    MoveAlgorithmSlide(SCreature* owner, const Vec2* point);
    virtual void Enter();
    virtual void Update();
    virtual void Exit();
    virtual int V14();

    /* 0x18 */ Vec2 mPoint;
};

MoveAlgorithmSlide::MoveAlgorithmSlide(SCreature* owner, const Vec2* point) : MoveAlgorithm(owner) {
    mPoint = *point;
}

void MoveAlgorithmSlide::Enter() {}

void MoveAlgorithmSlide::Update() {
    f32 x;
    f32 y;
    f32 step = SlideStep(mOwner, Vec2Distance(&mOwner->mPos, &mPoint));
    Angle angle;
    f32 dir;
    fn_800087E0(&dir, &mOwner->mPos, &mPoint);
    angle.value = dir;
    StepAlongAnglePtr(&mOwner->mPos, &angle.value, step);
    mOwner->mZone->Touch();
    SCreature* owner = mOwner;
#ifdef MODULE_SERVER
    u16 id = owner->mId;
    Angle a = angle;
    x = owner->mPos.x;
    y = owner->mPos.y;
#else
    Angle a = angle;
    x = owner->mPos.x;
    y = owner->mPos.y;
    u16 id = owner->mId;
#endif
    if (BeginHostMsg(0x18F)) {
        HostWriteU16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(a.value);
        EndHostMsg();
    }
    SlideMoved(mOwner);
    SCreature* self = mOwner;
    f32 speed = self->Base()->WalkSpeed(0);
    if ((int)(f32)ceil(Vec2Distance(&self->mPos, &mPoint) / speed) <= 8) {
        mOwner->mPos = mPoint;
        mOwner->StartAction();
        ToNull();
    }
}

void MoveAlgorithmSlide::Exit() {}

int MoveAlgorithmSlide::V14() {
    return 0xD;
}
