// A creature jumps out to a point (alone and client): spinning, it moves
// from one point to another, growing from half size and falling, over a
// number of frames.
// NONMATCHING: the constructor (91%): the original loads the points again for
// the steps after the member copies (no reuse of the loads), as MWCC does when
// they are not read through a const parameter. Exact only with the const cast
// away (`Vec2& f = (Vec2&)from;` and the same for `to`), which has no reason
// but the compiler. The callers (CCreature.cpp) pass temporaries: by value they get a
// second copy (67%), and MWCC refuses them for a Vec2&. No change or worse: const
// pointers, f32 pointers, inlines for the step or the copy, a Vec2 difference,
// the steps from the members, the steps first.
#include "game/StateCC.h"
#include "game/StateCCP.h"

int DropFrames(int n); // fn_3_130C4 (placeholder)
extern "C" void fn_8002A3F8(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Unreferenced in this unit; kept as in the original.
static const u32 sJumpOutUnk[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};

class MotionStateCCJumpOut : public MotionStateCCreature {
public:
    MotionStateCCJumpOut(const Vec2& from, const Vec2& to);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();

    /* 0x04 */ Vec2 mFrom;
    /* 0x0C */ Vec2 mTo;
    /* 0x14 */ f32 mDx;
    /* 0x18 */ f32 mDy;
    /* 0x1C */ f32 mSpeed;
    /* 0x20 */ s16 mFrames;
};

MotionStateCCJumpOut::MotionStateCCJumpOut(const Vec2& from, const Vec2& to) {
    int frames = DropFrames(9);
    mFrom = from;
    mTo = to;
    mDx = (to.x - from.x) / frames;
    mDy = (to.y - from.y) / frames;
}

void MotionStateCCJumpOut::Update(CCreature* owner) {
    if (owner->mMover.mActive) {
        owner->ToIdleMotion();
        return;
    }
    int total = DropFrames(9);
    owner->mFlags36D &= ~1;
    f32 angle = owner->mFacing + 0.5235988f * mFrames;
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    while (angle > 6.2831855f) {
        angle -= 6.2831855f;
    }
    owner->mModel->SetAngle(angle);
    owner->mPos.x += mDx;
    owner->mPos.y += mDy;
    owner->mModel->SetScale(0.5f + (f32)(total - mFrames) / (f32)(total * 2));
    owner->mHeight = mSpeed + owner->mHeight;
    mSpeed -= 0.05f;
    if (--mFrames == 0) {
        owner->ToIdleMotion();
    }
}

void MotionStateCCJumpOut::Enter(CCreature* owner) {
    owner->mFlags21 &= ~0x10;
    owner->mFlags22 &= ~4;
    owner->mFlags36D |= 1;
    owner->mPos.x = mFrom.x;
    owner->mPos.y = mFrom.y;
    owner->mHeight = 0.0f;
    owner->mTurnFree = 0;
    mFrames = DropFrames(9);
    mSpeed = 0.05f * (mFrames / 2);
    fn_8002A3F8(0x9C, owner->GetPosition(), 100, 0, 1);
    owner->mWarpCount++;
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 1;
    }
}

void MotionStateCCJumpOut::Exit(CCreature* owner) {
    owner->mFlags36D &= ~1;
    owner->mHeight = 0.0f;
    owner->mPos.x = mTo.x;
    owner->mPos.y = mTo.y;
    owner->mTurnFree = 1;
    owner->mModel->SetScale(1.0f);
    if (owner->mType & 0x20) {
        owner->OnLanded();
    }
    owner->mWarpCount--;
    bool player = owner->mType == 0x4011 || owner->mType == 0x4012;
    if (player) {
        ((CControllablePlayer*)owner)->mWarping = 0;
    }
}

int MotionStateCCJumpOut::GetId() {
    return 0x10;
}

int MotionStateCCJumpOut::Unk18() {
    return 1;
}
