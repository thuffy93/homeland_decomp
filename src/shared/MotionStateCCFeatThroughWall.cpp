// The "through wall" feat (alone and client): the caster walks straight to
// the target point, ignoring walls, fading in red as it goes; arriving
// ends the creature's motion state.
#include "game/StateCC.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" f32 Vec2Distance(const Vec2* from, const Vec2* to);             // distance
extern "C" void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);   // move along an angle

class MotionStateCCFeatThroughWall : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();

    /* 0x3F4 */ s16 mSteps;
};

void MotionStateCCFeatThroughWall::Enter(CCreature* owner) {
    const ActionTarget& target = mTargets[0];
    Vec2 to;
    to.x = target.mMove.mPos[0];
    to.y = target.mMove.mPos[1];
    owner->mMover.Stop(owner);
    CreatureEffect(owner, 1, 2, 1, 0, 0, 1);
    f32 angle;
    fn_800087E0(&angle, &owner->mPos, &to);
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = angle;
    }
    f32 speed = owner->WalkSpeed(0);
    mSteps = Vec2Distance(&owner->mPos, &to) / speed;
}

void MotionStateCCFeatThroughWall::Update(CCreature* owner) {
    int steps = mSteps;
    if ((s16)steps <= 0) {
        owner->mMotions.Change(0);
        return;
    }
    int alpha = 0xFF - (s16)steps % 16 * 16;
    if (alpha < 0) {
        alpha = 0;
    }
    Color color(0xFF, 0, 0, alpha);
    owner->mModel->SetColor(1, &color);
    const ActionTarget& target = mTargets[0];
    Vec2 to;
    to.x = target.mMove.mPos[0];
    to.y = target.mMove.mPos[1];
    f32 dir;
    f32 angle;
    fn_800087E0(&angle, &owner->mPos, &to);
    dir = angle;
    StepAlongAnglePtr(&owner->mPos, &dir, Vec2Distance(&owner->mPos, &to) / mSteps);
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    mSteps--;
}

void MotionStateCCFeatThroughWall::Exit(CCreature* owner) {
    Color color(0xFF, 0xFF, 0xFF, 0xFF);
    owner->mModel->SetColor(0, &color);
    owner->StopMotionEffect();
    const ActionTarget& target = mTargets[0];
    owner->mPos = Vec2(target.mMove.mPos[0], target.mMove.mPos[1]);
}

int MotionStateCCFeatThroughWall::GetId() {
    return 0x45;
}

int MotionStateCCFeatThroughWall::Unk18() {
    return 1;
}
