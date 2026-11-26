// Ice that runs along the ground from one creature to another (alone and
// client): like the fire shot, but each shard is offset by a random wobble
// turned toward the target, which settles as it arrives.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/Camera.h"

extern "C" CCreature* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" {
void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
void PSMTXMultVec(const f32 m[3][4], const Vec3* src, Vec3* dst);
void PSVECAdd(const Vec3* a, const Vec3* b, Vec3* ab);
double ceil(double x);
double fabs(double x);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to); // the angle between two points
f32 fn_8001AA98(void* rng, f32 min, f32 max);                    // a random value
}
extern u8 lbl_801ACAA4[]; // the random generator
f32 CreatureDistance(CCreature* a, CCreature* b);

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrIceShot::EffectCCrIceShot(const EffectSpec* spec, CCreature* from, CCreature* to, const EffectScale* scale)
    : EffectCCr(spec, from) {
    mScale.x = scale->x;
    mScale.y = scale->y;
    mScale.z = scale->z;
    if (!from) {
        HANG();
    }
    if (!to) {
        HANG();
    }
    mTarget = to->mBeamNode;
    mFrames = TravelFrames(from, to);
    mFirst = 1;
    mWobble.z = 0.0f;
    mWobble.y = 0.0f;
    mWobble.x = 0.0f;
    mEnd = -1;
    mBurst.mId = mId;
    mBurst.unk6 = 0;
    mBurst.unk4 = 0;
    mBurst.mScale.x = scale->x;
    mBurst.mScale.y = scale->y;
    mBurst.mScale.z = scale->z;
    mBurst.mVariant = mLayer;
    mBurst.unk21 = mAdditive;
}

static inline f32 Settle(f32 v, f32 step) {
    f32 m = (f32)__fabs(v) - step;
    m = m > 0.0f ? m : 0.0f;
    return (v >= 0.0f ? 1.0f : -1.0f) * m;
}

u8 EffectCCrIceShot::IsDone() {
    CCreature* from = Owner();
    if (!from) {
        return 1;
    }
    CCreature* target = fn_8001983C(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    int left = mStart + mFrames - mTime;
    if (left >= 0 && left % 3 == 0) {
        if (mFirst) {
            mFirst = 0;
            from->mModel->GetJoint(&mPos, mOwnerJoint);
        }
        Vec2 to;
        to.x = target->mPos.x;
        to.y = target->mPos.y;
        int steps = left / 3;
        if (steps == 0) {
            mPos.x = to.x;
            mPos.z = to.y;
            mWobble.x = Settle(mWobble.x, 1.0f);
            mWobble.z = Settle(mWobble.z, 0.3f);
        } else {
            f32 t = 1.0f / (steps + 1);
            Vec2 at;
            at.x = mPos.x;
            at.y = mPos.z;
            f32 angle;
            fn_800087E0(&angle, &at, &to);
            f32 m[3][4];
            PSMTXRotRad(m, 'y', angle);
            mWobble.x += fn_8001AA98(lbl_801ACAA4, -1.0f, 1.0f);
            mWobble.z += fn_8001AA98(lbl_801ACAA4, -0.3f, 0.3f);
            f32 x = mWobble.x;
            x = x < 2.0f ? x : 2.0f;
            mWobble.x = x > -2.0f ? x : -2.0f;
            f32 z = mWobble.z;
            z = z < 0.3f ? z : 0.3f;
            mWobble.z = z > -0.3f ? z : -0.3f;
            PSMTXMultVec(m, &mWobble, &mWobble);
            mPos.x = mPos.x + t * (to.x - mPos.x);
            mPos.z = mPos.z + t * (to.y - mPos.z);
        }
        CameraField* field = gCamera.GetField();
        if (!field) {
            HANG();
        }
        Vec3 ground;
        ground.x = mPos.x;
        ground.y = 0.0f;
        ground.z = mPos.z;
        mPos.y = field->GroundY(&ground, mPos.y);
        PSVECAdd(&mPos, &mWobble, (Vec3*)&mBurst.mPos);
        DropIfDead(new (4) EffectStd(&mBurst));
    }
    return left <= 0;
}

int EffectCCrIceShot::TravelFrames(CCreature* from, CCreature* to) {
    return (int)((f32)ceil(CreatureDistance(from, to) / 3.0f) - 1.0f) * 3;
}

EffectCCrIceShot::~EffectCCrIceShot() {}

u8 EffectCCrIceShot::Draw(void* scene) {
    return 1;
}

u8 EffectCCrIceShot::V20(const Vec3* pos) {
    return 0;
}
