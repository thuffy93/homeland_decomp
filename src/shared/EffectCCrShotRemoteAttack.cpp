// A ranged attack shot (alone and client): it starts 7 units ahead of the
// attacker, is steered onto the target's joint (covering 1/(frames left) of
// the way, at least 0.5 a frame), and once past it flies straight on for 3
// frames, fading.
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" CCreature* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" {
double __frsqrte(double);
double ceil(double x);
double atan2(double y, double x);
void fn_80008E84(Vec3* out, const Vec2* in); // (x, 0, y) from a Vec2
void fn_8003A8D0(EffectModel* model, void* color);
}
f32 CreatureDistance(CCreature* a, CCreature* b);
f32 NormalizeAngle(f32 angle);
void Normalize(Vec3* v);
f32 Dot(const Vec3* a, const Vec3* b);

// An angle (main.dol).
struct Angle {
    f32 value;
    Vec2 ToVec2() const;
};

struct RGBA {
    u8 r, g, b, a;
};

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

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

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

EffectCCrShotRemoteAttack::EffectCCrShotRemoteAttack(const EffectSpec* spec, CCreature* from, CCreature* to, int joint)
    : EffectCCrShot(spec, from, to, joint, TravelFrames(from, to)) {
    mPhase = 0;
    mSpeed = 1.6f;
}

u8 EffectCCrShotRemoteAttack::IsDone() {
    if (!Owner()) {
        return 1;
    }
    CCreature* target = fn_8001983C(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    EffectModelRef it = EffectModelRef(this);
    if (!it.Get()) {
        return 1;
    }
    EffectScale to = TargetPosition();
    if (mPhase == 0) {
        int left = mStart + mFrames - mTime;
        if (mTime == mStart) {
            Launch(&mPos, &mAngle);
            EffectScale rot;
            rot.y = mAngle;
            rot.x = 0.0f;
            rot.z = 0.0f;
            Place((EffectScale*)&mPos, &rot);
        } else if (Passed() || left < 0) {
            mPhase = 1;
        } else {
            EffectScale aim = to;
            Steer((Vec3*)&aim, 1.0f / (left + 1));
            EffectScale rot;
            rot.y = mAngle;
            rot.x = 0.0f;
            rot.z = 0.0f;
            Place((EffectScale*)&mPos, &rot);
        }
    }
    if (mPhase == 1) {
        if (mTime > mStart + (mFrames + 3)) {
            return 1;
        }
        f32 step = mSpeed * 0.5f;
        Angle a;
        a.value = NormalizeAngle(mAngle);
        Vec2 dir = a.ToVec2();
        Vec2 v;
        v.x = dir.x * step;
        v.y = dir.y * step;
        Vec3 d;
        fn_80008E84(&d, &v);
        mPos.x = mPos.x + d.x;
        mPos.y += d.y;
        mPos.z += d.z;
        EffectScale rot;
        rot.x = 0.0f;
        rot.y = mAngle;
        rot.z = 0.0f;
        Place((EffectScale*)&mPos, &rot);
        RGBA color = {0xFF, 0xFF, 0xFF, 0xFF};
        color.a = 0xFF - (mFrames + (mTime - mStart)) * 0xFF / 3;
        SetColor(&color);
    }
    return 0;
}

#pragma push
#pragma opt_dead_assignments off
#pragma push
#pragma opt_common_subs off
void EffectCCrShotRemoteAttack::Launch(Vec3* pos, f32* angle) {
    EffectScale p;
    GetPosition((Vec3*)&p);
    *(EffectScale*)pos = p;
    CCreature* c = Owner();
    if (!c) {
        HANG();
    }
    Vec2 dir = ((const Angle*)&c->mFacing)->ToVec2();
    Vec2 v(dir.x * 7.0f, dir.y * 7.0f);
    Vec3 off;
    fn_80008E84(&off, &v);
    EffectScale scale;
    GetScale(&scale);
    off.x = off.x * scale.x;
    off.y = off.y * scale.y;
    off.z = off.z * scale.z;
    f32 x = pos->x + off.x;
    f32 y = pos->y + off.y;
    f32 z = pos->z + off.z;
    pos->x = x;
    pos->y = y;
    pos->z = z;
    *angle = c->mFacing;
}
#pragma pop
#pragma pop

#pragma push
#pragma optimization_level 2
#pragma push
#pragma opt_propagation off
void EffectCCrShotRemoteAttack::Steer(const Vec3* aim, f32 t) {
    f32 dx = aim->x - mPos.x;
    f32 dy = aim->y - mPos.y;
    f32 dz = aim->z - mPos.z;
    f32 len = SqrtF(dz * dz + (dx * dx + dy * dy));
    f32 speed = len * t;
    speed = speed > 0.5f ? speed : 0.5f;
    mSpeed = speed;
    Vec3 d;
    d.x = dx;
    d.y = dy;
    d.z = dz;
    Normalize(&d);
    mPos.x = mPos.x + d.x * speed;
    mPos.y += d.y * speed;
    mPos.z += d.z * speed;
    f32 a = 1.5707964f - (f32)atan2(dz, dx);
    if (a < 0.0f) {
        a += 6.2831855f;
    }
    mAngle = a;
}
#pragma pop
#pragma pop

static const EffectScale sZero = {0.0f, 0.0f, 0.0f};

EffectScale EffectCCrShotRemoteAttack::TargetPosition() {
    EffectScale p = sZero;
    CCreature* target = fn_8001983C(gObjectTable, mTarget);
    if (!target) {
        return p;
    }
    target->mModel->GetJoint((Vec3*)&p, (u8)mJoint);
    return p;
}

void EffectCCrShotRemoteAttack::Place(const EffectScale* pos, const EffectScale* rot) {
    if (mPlain) {
        EffectModelInstance* inst = mPlain->Instance();
        EffectScale p = *pos;
        inst->mPos = p;
        EffectScale r = *rot;
        inst->mRot = r;
        inst->mRot.x = WrapAngle(inst->mRot.x);
        inst->mRot.y = WrapAngle(inst->mRot.y);
        inst->mRot.z = WrapAngle(inst->mRot.z);
    }
    if (mModel) {
        for (u32 i = 0; i < mModel->mCount; i++) {
            EffectModelInstance* inst = mModel->Part(i)->Instance();
            EffectScale p = *pos;
            inst->mPos = p;
            EffectScale r = *rot;
            inst->mRot = r;
            inst->mRot.x = WrapAngle(inst->mRot.x);
            inst->mRot.y = WrapAngle(inst->mRot.y);
            inst->mRot.z = WrapAngle(inst->mRot.z);
        }
    }
}

void EffectCCrShotRemoteAttack::SetColor(void* color) {
    if (mPlain) {
        fn_8003A8D0(mPlain, color);
    }
    if (mModel) {
        for (u32 i = 0; i < mModel->mCount; i++) {
            fn_8003A8D0(mModel->Part(i), color);
        }
    }
}

u8 EffectCCrShotRemoteAttack::Passed() {
    EffectScale to = TargetPosition();
    f32 dx = to.x - mPos.x;
    f32 dy = to.y - mPos.y;
    f32 dz = to.z - mPos.z;
    f32 len = SqrtF(dz * dz + (dx * dx + dy * dy));
    if (len < 0.5f) {
        return 1;
    }
    Angle a;
    a.value = NormalizeAngle(mAngle);
    Vec2 dir = a.ToVec2();
    Vec3 f;
    fn_80008E84(&f, &dir);
    Vec3 d;
    d.x = dx;
    d.y = dy;
    d.z = dz;
    return Dot(&f, &d) <= 0.0f;
}

int EffectCCrShotRemoteAttack::TravelFrames(CCreature* from, CCreature* to) {
    int n = (int)((f32)ceil((CreatureDistance(from, to) - 7.0f) / 1.6f) - 1.0f);
    n = n > 1 ? n : 1;
    return n < 16 ? n : 16;
}

EffectCCrShotRemoteAttack::~EffectCCrShotRemoteAttack() {}
