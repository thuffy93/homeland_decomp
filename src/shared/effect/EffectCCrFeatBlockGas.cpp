// A gas drifting from one creature to another's chest (alone and client;
// the feat block's hit): every fifth frame it closes a share of the
// distance and leaves a puff (an EffectStd) there.
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" double ceil(double x);
extern "C" Vec3* Vec2ToXZ(Vec3* out, const Vec2* pos); // a field point (main.dol)
f32 CreatureDistance(CCreature* a, CCreature* b);

EffectCCrFeatBlockGas::EffectCCrFeatBlockGas(const EffectSpec* spec, CCreature* from, CCreature* to, const Vec3* scale)
    : EffectCCr(spec, from), mScale(*(const EffectScale*)scale) {
    if (!from) {
        HANG();
    }
    if (!to) {
        HANG();
    }
    mTarget = to->mBeamNode;
    mFrames = TravelFrames(from, to);
    mFirst = 1;
    mSpec.mDuration = -1;
    mPuff.mId = mSpec.mId;
    mPuff.mDuration = 0;
    mPuff.mStart = 0;
    mPuff.mScale.x = scale->x;
    mPuff.mScale.y = scale->y;
    mPuff.mScale.z = scale->z;
    mPuff.mVariant = mSpec.mVariant;
    mPuff.mAdditive = mSpec.mAdditive;
}

#pragma push
#pragma opt_common_subs off
u8 EffectCCrFeatBlockGas::IsDone() {
    CCreature* from = Owner();
    if (!from) {
        return 1;
    }
    CCreature* target = ObjArrayFindById(gObjectTable, mTarget);
    if (!target) {
        return 1;
    }
    if (mSpec.mCheckField && !target->FieldCheckB()) {
        return 1;
    }
    int left = mSpec.mStart + mFrames - mTime;
    if (left >= 0 && left % 5 == 0) {
        if (mFirst) {
            mFirst = 0;
            from->mModel->GetJoint(&mPos, mSpec.mJoint);
        }
        Vec3 chest;
        target->mModel->GetJoint(&chest, 4);
        Vec3 to;
        Vec2ToXZ(&to, &target->mPos);
        to.y = chest.y;
        int steps = left / 5;
        if (steps == 0) {
            mPos.x = to.x;
            mPos.y = to.y;
            mPos.z = to.z;
        } else {
            f32 t = 1.0f / (steps + 1);
            mPos.x = mPos.x + t * (to.x - mPos.x);
            mPos.y = mPos.y + t * (to.y - mPos.y);
            mPos.z = mPos.z + t * (to.z - mPos.z);
        }
        mPuff.mPos.x = mPos.x;
        mPuff.mPos.y = mPos.y;
        mPuff.mPos.z = mPos.z;
        DropIfDead(new (4) EffectStd(&mPuff));
    }
    return left <= 0;
}
#pragma pop

int EffectCCrFeatBlockGas::TravelFrames(CCreature* from, CCreature* to) {
    return (int)((f32)ceil(CreatureDistance(from, to) / 4.0f) - 1.0f) * 5;
}

EffectCCrFeatBlockGas::~EffectCCrFeatBlockGas() {}

u8 EffectCCrFeatBlockGas::Draw(void* scene) {
    return 1;
}

bool EffectCCrFeatBlockGas::V20(const Vec3* pos) {
    return 0;
}
