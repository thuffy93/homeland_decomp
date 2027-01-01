// A ranged attack shot (alone and client): it starts 7 units ahead of the
// attacker, is steered onto the target's joint (covering 1/(frames left) of
// the way, at least 0.5 a frame), and once past it flies straight on for 3
// frames, fading.
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" {
double __frsqrte(double);
double ceil(double x);
double atan2(double y, double x);
void Vec2ToXZ(Vec3* out, const Vec2* in); // (x, 0, y) from a Vec2
void TintSubstanceMaterials(EffectModel* model, void* color);
}
f32 CreatureDistance(CCreature* a, CCreature* b);
f32 NormalizeAngle(f32 angle);
void Normalize(Vec3* v);
f32 Dot(const Vec3* a, const Vec3* b);

// A direction on the ground. The scale has to be a member: as a free
// operator* its two loads swap.
struct GroundVec : Vec2 {
    GroundVec(f32 x, f32 y) : Vec2(x, y) {}
    GroundVec operator*(f32 k) const { return GroundVec(x * k, y * k); }
};

// An angle (main.dol).
struct Angle {
    f32 value;
    Angle(f32 angle) : value(NormalizeAngle(angle)) {}
    GroundVec ToVec2() const;
};

// A point from a ground vector. Vec2ToXZ behaves as an out-of-line
// Vec3(const Vec2&): it fills locals in place, and a use inside an expression
// takes a stack temporary.
struct FieldVec3 : Vec3 {
    FieldVec3(const GroundVec& v) { Vec2ToXZ(this, &v); }
};

static inline Vec3& operator+=(Vec3& a, const Vec3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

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

static inline f32 FMax(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline u32 CountOf(const EffectModelGroup* group) {
    return group->mCount;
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
    CCreature* target = ObjArrayFindById(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mSpec.mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    EffectModelRef it = EffectModelRef(this);
    if (!it.Get()) {
        return 1;
    }
    EffectScale to = TargetPosition();
    if (mPhase == 0) {
        int left = mSpec.mStart + mFrames - mTime;
        if (mTime == mSpec.mStart) {
            Launch(&mPos, &mAngle);
            Place((EffectScale*)&mPos, (EffectScale*)&Vec3(0.0f, mAngle, 0.0f));
        } else if (Passed() || left < 0) {
            mPhase = 1;
        } else {
            Steer(&Vec3(to.x, to.y, to.z), 1.0f / (left + 1));
            Place((EffectScale*)&mPos, (EffectScale*)&Vec3(0.0f, mAngle, 0.0f));
        }
    }
    if (mPhase == 1) {
        if (mTime > mSpec.mStart + mFrames + 3) {
            return 1;
        }
        f32 step = mSpeed / 2.0f;
        mPos += FieldVec3(Angle(mAngle).ToVec2() * step);
        Place((EffectScale*)&mPos, (EffectScale*)&Vec3(0.0f, mAngle, 0.0f));
        RGBA color = {0xFF, 0xFF, 0xFF, 0xFF};
        color.a = 0xFF - (mFrames + (mTime - mSpec.mStart)) * 0xFF / 3;
        SetColor(&color);
    }
    return 0;
}

void EffectCCrShotRemoteAttack::Launch(Vec3* pos, f32* angle) {
    EffectScale p;
    GetPosition((Vec3*)&p);
    f32 px = p.x;
    f32 py = p.y;
    f32 pz = p.z;
    pos->x = px;
    pos->y = py;
    pos->z = pz;
    CCreature* c = Owner();
    if (!c) {
        HANG();
    }
    FieldVec3 off(((const Angle*)&c->mFacing)->ToVec2() * 7.0f);
    EffectScale scale;
    GetScale(&scale);
    off.x = off.x * scale.x;
    off.y = off.y * scale.y;
    off.z = off.z * scale.z;
    *pos = Vec3(pos->x + off.x, pos->y + off.y, pos->z + off.z);
    *angle = c->mFacing;
}

void EffectCCrShotRemoteAttack::Steer(const Vec3* aim, f32 t) {
    Vec3 d;
    d.x = aim->x - mPos.x;
    d.y = aim->y - mPos.y;
    d.z = aim->z - mPos.z;
    f32 len = SqrtF(d.z * d.z + (d.x * d.x + d.y * d.y));
    f32 speed = FMax(len * t, 0.5f);
    mSpeed = speed;
    Vec3 dir(d.x, d.y, d.z);
    Normalize(&dir);
    mPos += Vec3(dir.x * speed, dir.y * speed, dir.z * speed);
    f32 a = 1.5707964f - (f32)atan2(d.z, d.x);
    if (a < 0.0f) {
        a = 6.2831855f + a;
    }
    mAngle = a;
}

EffectScale EffectCCrShotRemoteAttack::TargetPosition() {
    EffectScale p = {0.0f, 0.0f, 0.0f};
    CCreature* target = ObjArrayFindById(gObjectTable, mTarget);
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
    } else if (mModel) {
        for (u32 i = 0; i < CountOf(mModel); i++) {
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
        TintSubstanceMaterials(mPlain, color);
    } else if (mModel) {
        for (u32 i = 0; i < mModel->mCount; i++) {
            TintSubstanceMaterials(mModel->Part(i), color);
        }
    }
}

u8 EffectCCrShotRemoteAttack::Passed() {
    const EffectScale& to = TargetPosition();
    f32 dx = to.x - mPos.x;
    f32 dy = to.y - mPos.y;
    f32 dz = to.z - mPos.z;
    f32 len = SqrtF(dz * dz + (dx * dx + dy * dy));
    if (len < 0.5f) {
        return 1;
    }
    FieldVec3 f(Angle(mAngle).ToVec2());
    return Dot(&f, &Vec3(dx, dy, dz)) <= 0.0f;
}

int EffectCCrShotRemoteAttack::TravelFrames(CCreature* from, CCreature* to) {
    int n = (int)((f32)ceil((CreatureDistance(from, to) - 7.0f) / 1.6f) - 1.0f);
    n = n > 1 ? n : 1;
    return n < 16 ? n : 16;
}

EffectCCrShotRemoteAttack::~EffectCCrShotRemoteAttack() {}
