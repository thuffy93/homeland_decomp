// A fire that runs along the ground from one creature to another (alone and
// client): every third frame it closes a share of the distance and leaves a
// burst (an EffectStd) on the ground there.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/Camera.h"

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned sound
extern "C" double ceil(double x);
f32 CreatureDistance(CCreature* a, CCreature* b);

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrFireShot::EffectCCrFireShot(const EffectSpec* spec, CCreature* from, CCreature* to, const Vec3* scale)
    : EffectCCr(spec, from), mScale(*(const EffectScale*)scale) {
    if (!from) {
        HANG();
    }
    if (!to) {
        HANG();
    }
    mTarget = to->mBeamNode;
    mFrames = TravelFrames(from, to);
    Vec3 pos = from->mModel->Position();
    mPos = pos;
    mSpec.mDuration = -1;
    mFire.mId = mSpec.mId;
    mFire.mDuration = 0;
    mFire.mStart = 0;
    mFire.mScale.x = scale->x;
    mFire.mScale.y = scale->y;
    mFire.mScale.z = scale->z;
    mFire.mVariant = mSpec.mVariant;
    mFire.mAdditive = mSpec.mAdditive;
}

#pragma push
#pragma opt_common_subs off
u8 EffectCCrFireShot::IsDone() {
    int left = mSpec.mStart + mFrames - mTime;
    CCreature* target = ObjArrayFindById(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mSpec.mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    if (left >= 0 && left % 3 == 0) {
        f32 x = target->mPos.x;
        f32 z = target->mPos.y;
        int steps = left / 3;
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
        Vec3 at(mPos.x, 0.0f, mPos.z);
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
            PlaySoundAtPosition(0x82, pos, 100, 0, 1);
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

bool EffectCCrFireShot::V20(const Vec3* pos) {
    return 0;
}
