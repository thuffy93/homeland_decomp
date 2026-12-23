// A thrown boomerang (alone and client): in a frame built from the thrower
// toward the target, it decelerates out to the target along a curve, then
// comes back; it spins all the while.
// NONMATCHING: IsDone (99.9%): the thrower position's x/y/z take f30/f28/f27
// instead of f28/f27/f30, and one load is scheduled a slot later. x and z
// both have over 28 neighbours; x (renumbered @365) is coloured first. Tried
// named x/y/z locals, the fwd initializer, dx/dy/dz and frame orders, a
// target-position copy, from declared earlier, autowrap --pairs. Building
// from with its constructor out of a const reference to Position()'s result
// (Vec3 from(at.x, at.y, at.z)) gives the right registers (99.93), but then z
// is loaded and subtracted before x; member and free operator-, copy
// constructors, const f32& constructors and a frame-building inline all keep
// that order or lose the registers.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/main/TFHSubstNode.h"

extern "C" CCreature* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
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

u8 EffectCCrShotBoomerang::IsDone() {
    CCreature* owner = Owner();
    if (!owner) {
        return 1;
    }
    CCreature* target = fn_8001983C(gObjectTable, mTarget);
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
    f32 t = mTime - mSpec.mStart;
    if (t >= mFrames * 2) {
        return 1;
    }
    EffectModelInstance* inst = model->Instance();
    if (t <= mFrames) {
        mTargetPos = target->mModel->Position();
    }
    Vec3 from = owner->mModel->Position();
    f32 dx = mTargetPos.x - from.x;
    f32 dy = mTargetPos.y - from.y;
    f32 dz = mTargetPos.z - from.z;
    Vec fwd = {dx, dy, dz};
    f32 dist = PSVECMag(&fwd);
    Vec up = {0.0f, 1.0f, 0.0f};
    PSVECNormalize(&fwd, &fwd);
    Vec side;
    PSVECCrossProduct(&fwd, &up, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&side, &fwd, &up);
    f32 frame[3][4];
    frame[0][0] = fwd.x;
    frame[1][0] = fwd.y;
    frame[2][0] = fwd.z;
    frame[0][1] = up.x;
    frame[1][1] = up.y;
    frame[2][1] = up.z;
    frame[0][2] = side.x;
    frame[1][2] = side.y;
    frame[2][2] = side.z;
    frame[0][3] = from.x;
    frame[1][3] = from.y + 3.0f;
    frame[2][3] = from.z;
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
        f32 du;
        f32 dv;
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
        inst->mPos.x = p.x;
        inst->mPos.y = p.y;
        inst->mPos.z = p.z;
        mSpeedOut += du;
        mSpeedSide += dv;
    }
    f32 spin = mSpin;
    inst->mRot.x = 0.0f;
    inst->mRot.y = spin;
    inst->mRot.z = 0.0f;
    inst->mRot.x = WrapAngle(inst->mRot.x);
    inst->mRot.y = WrapAngle(inst->mRot.y);
    inst->mRot.z = WrapAngle(inst->mRot.z);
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
