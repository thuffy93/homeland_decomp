// A fire that runs along the ground from one creature to another (alone and
// client): every third frame it closes a share of the distance and leaves a
// burst (an EffectStd) on the ground there.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/Camera.h"

extern "C" CCreature* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" void fn_8002A3F8(int id, const Vec3& pos, int a, int b, int c); // play a positioned sound
extern "C" double ceil(double x);
f32 CreatureDistance(CCreature* a, CCreature* b);

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrFireShot::EffectCCrFireShot(const EffectSpec* spec, CCreature* from, CCreature* to, const Vec3* scale)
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
    mPos = from->mModel->Position();
    mEnd = -1;
    mFire.mId = mId;
    mFire.unk6 = 0;
    mFire.unk4 = 0;
    mFire.mScale.x = scale->x;
    mFire.mScale.y = scale->y;
    mFire.mScale.z = scale->z;
    mFire.mVariant = mLayer;
    mFire.unk21 = mAdditive;
}

#pragma push
#pragma opt_common_subs off
u8 EffectCCrFireShot::IsDone() {
    int left = mStart + mFrames - mTime;
    CCreature* target = fn_8001983C(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    if (left >= 0 && left % 3 == 0) {
        int steps = left / 3;
        f32 x = target->mPos.x;
        f32 z = target->mPos.y;
        if (steps == 0) {
            mPos.x = x;
            mPos.z = z;
        } else {
            f32 t = 1.0f / (steps + 1);
            mPos.x = mPos.x + t * (x - mPos.x);
            mPos.z = mPos.z + t * (z - mPos.z);
        }
        CameraField* field = gCamera.GetField();
        if (!field) {
            HANG();
        }
        Vec3 at;
        at.x = mPos.x;
        at.y = 0.0f;
        at.z = mPos.z;
        mPos.y = field->GroundY(&at, mPos.y);
        mFire.mPos.x = mPos.x;
        mFire.mPos.y = 0.5f + mPos.y;
        mFire.mPos.z = mPos.z;
        EffectStd* burst = new (4) EffectStd(&mFire);
        if (burst && !burst->mAlive) {
            delete burst;
            burst = 0;
        }
        if (burst) {
            Vec3 pos;
            pos.x = mFire.mPos.x;
            pos.y = mFire.mPos.y;
            pos.z = mFire.mPos.z;
            fn_8002A3F8(0x82, pos, 100, 0, 1);
        }
    }
    return left <= 0;
}
#pragma pop

int EffectCCrFireShot::TravelFrames(CCreature* from, CCreature* to) {
    return (int)((f32)ceil(CreatureDistance(from, to) / 3.5f) - 1.0f) * 3;
}

EffectCCrFireShot::~EffectCCrFireShot() {}

u8 EffectCCrFireShot::Draw(void* scene) {
    return 1;
}

u8 EffectCCrFireShot::V20(const Vec3* pos) {
    return 0;
}
