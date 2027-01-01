// A thrown boomerang (alone and client): in a frame built from the thrower
// toward the target, it decelerates out to the target along a curve, then
// comes back; it spins all the while.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/main/TFHSubstNode.h"

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" double pow(double, double);
extern "C" double floor(double);
extern "C" f32 PSVECMag(const Vec* v);
extern "C" void PSVECNormalize(const Vec* src, Vec* dst);
extern "C" void PSVECCrossProduct(const Vec* a, const Vec* b, Vec* axb);
extern "C" u32 PSMTXInverse(const f32 src[3][4], f32 inv[3][4]);
extern "C" void PSMTXMultVec(const f32 m[3][4], const Vec* src, Vec* dst);
f32 CreatureDistance(CCreature* from, CCreature* to);

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrShotBoomerang::EffectCCrShotBoomerang(const EffectSpec* spec, CCreature* from, CCreature* to, int joint)
    : EffectCCrShot(spec, from, to, joint, TravelFrames(from, to)) {}

u8 EffectCCrShotBoomerang::Draw(void* scene) {
    if (!EffectCCr::Draw(scene)) {
        return 0;
    }
    if (!mPlain) {
        return 0;
    }
    mSpin = 0.0f;
    return 1;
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

static inline Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline void SetRotation(EffectModelInstance* inst, f32 x, f32 y, f32 z) {
    inst->mRot.x = x;
    inst->mRot.y = y;
    inst->mRot.z = z;
    inst->mRot.x = WrapAngle(inst->mRot.x);
    inst->mRot.y = WrapAngle(inst->mRot.y);
    inst->mRot.z = WrapAngle(inst->mRot.z);
}

static inline void SetColumn(f32 m[3][4], int column, f32 x, f32 y, f32 z) {
    m[0][column] = x;
    m[1][column] = y;
    m[2][column] = z;
}

u8 EffectCCrShotBoomerang::IsDone() {
    CCreature* owner = Owner();
    if (!owner) {
        return 1;
    }
    CCreature* target = ObjArrayFindById(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mSpec.mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    EffectModelRef ref(this);
    EffectModel* model = ref.Get();
    if (!model) {
        return 1;
    }
    f32 z, t, du, dv, x, y; // (declared up front: the order decides their registers)
    t = mTime - mSpec.mStart;
    if (t >= mFrames * 2) {
        return 1;
    }
    EffectModelInstance* inst = model->Instance();
    if (t <= mFrames) {
        mTargetPos = target->mModel->Position();
    }
    const Vec3& pos = owner->mModel->Position();
    x = pos.x;
    y = pos.y;
    z = pos.z;
    Vec3 from(x, y, z);
    Vec3 d = mTargetPos - from;
    Vec fwd = {d.x, d.y, d.z};
    f32 dist = PSVECMag(&fwd);
    Vec up = {0.0f, 1.0f, 0.0f};
    PSVECNormalize(&fwd, &fwd);
    Vec side;
    PSVECCrossProduct(&fwd, &up, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&side, &fwd, &up);
    f32 frame[3][4];
    SetColumn(frame, 0, fwd.x, fwd.y, fwd.z);
    SetColumn(frame, 1, up.x, up.y, up.z);
    SetColumn(frame, 2, side.x, side.y, side.z);
    SetColumn(frame, 3, from.x, from.y + 3.0f, from.z);
    f32 inv[3][4];
    PSMTXInverse(frame, inv);
    if (0.0f == t) {
        f32 hand[3][4];
        ((TFHSubstNodeTransform*)owner->mModel->mSkeleton->Bone(6))->CalcWorldMatrix(hand);
        EffectScale hp;
        hp.x = hand[0][3]; hp.y = hand[1][3]; hp.z = hand[2][3];
        inst->mPos = hp;
        mSpeedOut = 1.3333334f * dist / mFrames;
        mSpeedSide = 0.5f * mSpeedOut;
    } else {
        EffectScale p = inst->mPos;
        PSMTXMultVec(inv, (Vec*)&p, (Vec*)&p);
        if (t <= mFrames) {
            s16 n = 1.0f + (mFrames - t);
            mSpeedOut = 2.0f * (dist - p.x) / n;
            du = -mSpeedOut / n;
            dv = 2.0f * (-p.z - mSpeedSide * n) / (f32)pow(n, 2.0);
            p.y *= (f32)(n - 1) / n;
        } else {
            s16 n = 1.0f + (mFrames * 2 - t);
            du = 2.0f * (-p.x - mSpeedOut * n) / (f32)pow(n, 2.0);
            dv = 2.0f * (-p.z - mSpeedSide * n) / (f32)pow(n, 2.0);
            p.y = 0.0f;
        }
        p.x += mSpeedOut + 0.5f * du;
        p.z += mSpeedSide + 0.5f * dv;
        PSMTXMultVec(frame, (Vec*)&p, (Vec*)&p);
        inst->mPos = p;
        mSpeedOut += du;
        mSpeedSide += dv;
    }
    SetRotation(inst, 0.0f, mSpin, 0.0f);
    mSpin = WrapAngle(0.87266463f + mSpin);
    return 0;
}

static inline int FramesFor(f32 distance) {
    int frames = (f32)floor(20.0f * (distance / 25.0f));
    if (frames > 20) {
        frames = 20;
    }
    return frames;
}

int EffectCCrShotBoomerang::TravelFrames(CCreature* from, CCreature* to) {
    return FramesFor(CreatureDistance(from, to));
}

EffectCCrShotBoomerang::~EffectCCrShotBoomerang() {}
