// Walking straight to a point; on arrival the creature's script is told
// ("onGetDestination"). Placeholder names.
#include "game/SCreature.h"
#include "game/Camera.h"

extern "C" {
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
}

// A script value (as in RandomScript145948.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

class MoveAlgorithmTowardPoint : public MoveAlgorithm {
public:
    MoveAlgorithmTowardPoint(SCreature* owner, const Vec2* point);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual int V14();

    /* 0x18 */ Vec2 mPoint;
};

MoveAlgorithmTowardPoint::MoveAlgorithmTowardPoint(SCreature* owner, const Vec2* point) : MoveAlgorithm(owner) {
    mPoint = *point;
}

void MoveAlgorithmTowardPoint::Enter() {
    mBlockedFrames = 0;
    mA = 0;
    SCreature* owner = mOwner;
    if (owner->mPos != mPoint) {
        f32 angle;
        fn_800087E0(&angle, &owner->mPos, &mPoint);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
    }
}

void MoveAlgorithmTowardPoint::Exit() {}

#pragma push
#pragma optimization_level 1
void MoveAlgorithmTowardPoint::Update() {
    if (!((Camera*)mOwner->mZone)->GetField()) {
        HANG();
    }
    f32 dist = Vec2Distance(&mOwner->mPos, &mPoint);
    f32 distance = dist;
    if (dist <= 0.5f) {
        f32 angle;
        SCreature* owner = mOwner;
        if (owner->V54(owner->mZone, dist, &owner->mFacing, &angle, &distance, 2, 0)) {
            MoveBy(&angle, distance);
        }
        mOwner->StartAction();
        ToNull();
        mOwner->CallMethod("onGetDestination", 0, 0);
    } else {
        Vec2 to = mPoint;
        MoveToward(&to, 0.0f, 0);
    }
}
#pragma pop

int MoveAlgorithmTowardPoint::V14() {
    return 1;
}
