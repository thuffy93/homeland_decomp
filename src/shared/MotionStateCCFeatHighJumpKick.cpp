// The high jump kick (alone and client): the creature leaps up (a height
// table), homes in on the target's joint until the hit frame, then flies
// in an arc to the landing point the host chose (the move target).
// NONMATCHING: every function is exact, but Enter only with a bare "mTargets[0];"
// (the original checks the bounds three times before the first target's mStay
// is read) and opt_propagation off. No natural form found for either: a named
// first target, kind, move or stay value, or an inline taking the target or the
// array (98.0 at best); without the pragma 97.1.
#include "game/StateCC.h"
#include "game/Camera.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" {
double __frsqrte(double);
double ceil(double);
void fn_8002A3F8(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect
void Vec2ToXZ(Vec3* out, const Vec2* in);                  // (x, 0, y) from a Vec2
Vec2* Vec3ToVec2XZ(Vec2* out, const Vec3* in);                 // (x, z) of a Vec3
f32 FacingAngleTo(const Vec3* from, const Vec3* to);            // angle from one point to another
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);  // move along an angle
}
f32 NormalizeAngle(f32 angle);
f32 ReachDistance(CCreature* a, CCreature* b); // fn_3_86090; distance between the creatures' edges? (placeholder)
extern const char* const gMsgHighJumpKick;      // placeholder name

static const u32 sUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};

// Rise (before the model's scale) by frame.
static const f32 sRise[34] = {
    0.0f,       0.0f,       0.0f,       0.0f,       0.10531f,   0.376147f,  1.620828f,  3.534899f,  5.084271f,
    6.409607f,  7.532799f,  8.473668f,  9.257884f,  9.906488f,  10.437858f, 10.886967f, 11.21716f,  11.342299f,
    11.308437f, 11.211878f, 11.065579f, 10.881509f, 10.671762f, 10.34368f,  9.958966f,  9.775161f,  9.808079f,
    9.891381f,  9.99734f,   10.104328f, 10.186619f, 10.219537f, 10.109768f, 10.0f,
};

// sqrtf with literal Newton constants (see MotionStateCCYMove.cpp).
static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }
static inline s16 MinS16(s16 a, s16 b) { return a < b ? a : b; }
static inline s16 MaxS16(s16 a, s16 b) { return a > b ? a : b; }

class MotionStateCCFeatHighJumpKick : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target);

    /* 0x3F4 */ int mPhase;
    /* 0x3F8 */ f32 mVx;
    /* 0x3FC */ f32 mVy;
    /* 0x400 */ f32 mVz;
    /* 0x404 */ f32 mGravity;
    /* 0x408 */ s16 mFrame;
    /* 0x40A */ s16 mHitAt;
};

#pragma push
#pragma opt_propagation off
void MotionStateCCFeatHighJumpKick::Enter(CCreature* owner) {
    mTargets[0];
    if (mTargets[0].mKind != 0x2C) {
        HANG();
    }
    if (!mTargets[0].mMove.mStay) {
        if (mTargets.mCount != 2) {
            HANG();
        }
        u16 id = mTargets[1].mId;
        CCreature* target = FindCreature(id);
        s16 frame = GetHitFrame(owner, target);
        mTargets[1].Apply(owner, frame, &mParam);
        mPhase = 0;
        mFrame = 0;
        mHitAt = frame - 2;
        owner->mMover.Stop(owner);
        owner->mHeight = 0.0f;
        f32 a;
        AngleBetween(&a, owner, target);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = a;
        }
        CreatureEffect(owner, 0x85, 2, 1, 0, 0, 1);
        fn_8002A3F8(0x20A, owner->GetPosition(), 100, 0, 1);
    } else {
        if (mTargets.mCount != 1) {
            HANG();
        }
        mPhase = 3;
    }
}
#pragma pop

void MotionStateCCFeatHighJumpKick::Update(CCreature* owner) {
    switch (mPhase) {
    case 0:
        if (mFrame >= 0x22) {
            mPhase = 1;
            CreatureEffect(owner, 0x86, 2, 1, 0, 0, 1);
            owner->mHeight = 10.0f * owner->mModel->Scale();
        } else {
            owner->mHeight = sRise[mFrame] * owner->mModel->Scale();
        }
        if (mFrame == 0) {
            FloatText* text = &owner->mFloatText;
            text->ShowParamColored(gMsgHighJumpKick, gFloatTextColor);
        }
        break;
    case 1: {
        int remain = mHitAt - mFrame;
        CCreature* target = FindCreature(mTargets[1].mId);
        f32 dist = ReachDistance(owner, target);
        f32 dir;
        f32 a;
        AngleBetween(&a, owner, target);
        dir = a;
        Vec2 xz;
        xz.x = owner->mPos.x;
        xz.y = owner->mPos.y;
        StepAlongAnglePtr(&xz, &dir, dist);
        Vec3 joint;
        target->mModel->GetJoint(&joint, 5);
        Vec3 at;
        at.x = xz.x;
        at.y = joint.y;
        at.z = xz.y;
        if (remain <= 0) {
            Vec3 land;
            Vec2ToXZ(&land, (const Vec2*)mTargets[0].mMove.mPos);
            owner->GetCamera()->GetField()->HasGround(&land);
            mPhase = 2;
            CreatureEffect(owner, 0x87, 2, 1, 0, 0, 1);
            Vec2 p;
            Vec3ToVec2XZ(&p, &at);
            owner->mPos.x = p.x;
            owner->mPos.y = p.y;
            owner->mHeight = at.y - owner->GroundY();
            f32 facing = NormalizeAngle(FacingAngleTo(&land, &at));
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = facing;
            }
            f32 top = 5.0f + Max(at.y, land.y);
            f32 rise = top - at.y;
            f32 ratio = SqrtF((rise - (land.y - at.y)) / rise);
            f32 t = 35.0f / (1.0f + ratio);
            mVx = (land.x - at.x) / 35.0f;
            mVz = (land.z - at.z) / 35.0f;
            mVy = 2.0f * rise / t;
            mGravity = -mVy / t;
        } else {
            f32 k = 1.0f / (f32)(remain + 1);
            Vec3 pos = owner->GetPosition();
            Vec3 next = pos;
            next.x += k * (at.x - next.x);
            next.y += k * (at.y - next.y);
            next.z += k * (at.z - next.z);
            Vec2 p;
            Vec3ToVec2XZ(&p, &next);
            owner->mPos.x = p.x;
            owner->mPos.y = p.y;
            owner->mHeight = next.y - owner->GroundY();
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = dir;
            }
        }
        break;
    }
    case 2:
        if (mFrame < mHitAt + 0x23) {
            Vec3 pos = owner->GetPosition();
            Vec3 next = pos;
            next.x += mVx;
            next.z += mVz;
            next.y += mVy + 0.5f * mGravity;
            mVy = mVy + mGravity;
            Vec2 p;
            Vec3ToVec2XZ(&p, &next);
            owner->mPos.x = p.x;
            owner->mPos.y = p.y;
            owner->mHeight = next.y - owner->GroundY();
            break;
        }
    case 3:
        owner->mMotions.Change(0);
        return;
    }
    mFrame++;
}

void MotionStateCCFeatHighJumpKick::Exit(CCreature* owner) {
    owner->StopMotionEffect();
    const ActionMove& move = mTargets[0].mMove;
    owner->mPos.x = move.mPos[0];
    owner->mPos.y = move.mPos[1];
    owner->mHeight = 0.0f;
    const f32& angle = mTargets[0].mMove.mAngle;
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = angle;
    }
}

s16 MotionStateCCFeatHighJumpKick::GetHitFrame(CCreature* owner, CCreature* target) {
    s16 n = (f32)ceil(ReachDistance(owner, target) / 3.75f);
    return MaxS16(MinS16(n, 6), 1) + 0x24;
}

int MotionStateCCFeatHighJumpKick::GetId() {
    return 0x53;
}

int MotionStateCCFeatHighJumpKick::Unk18() {
    return 1;
}
