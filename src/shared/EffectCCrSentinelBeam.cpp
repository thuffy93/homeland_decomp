// The sentinel's beam (alone and client): like the creature beam, but two
// parts are stretched from where they sit in the world to the target's
// joint, and the model turns with the sentinel's body.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/main/TFHSubstNode.h"

extern "C" CCreature* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrSentinelBeam::EffectCCrSentinelBeam(const EffectSpec* spec, CCreature* from, u16 target, int joint)
    : EffectCCrBeam(spec, from, target, joint) {
    u8 ok = 0;
    if (from->unk2 == 0x10E || from->unk2 == 0x10F) {
        ok = 1;
    }
    if (!ok) {
        HANG();
    }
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

#pragma push
#pragma opt_common_subs off
u8 EffectCCrSentinelBeam::IsDone() {
    if (EffectCCr::IsDone()) {
        return 1;
    }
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
    EffectModelRef ref(this);
    EffectModel* model = ref.Get();
    if (!model) {
        return 1;
    }
    Vec3 to;
    target->mModel->GetJoint(&to, (u8)mJoint);
    mBeam->Instance()->mPos = *(EffectScale*)&to;
    EffectModelInstance* far = model->Part(32);
    EffectModelInstance* near = model->Part(28);
    f32 world[3][4];
    ((TFHSubstNodeTransform*)far)->CalcWorldMatrix(world);
    EffectModelInstance* root = model->Instance();
    EffectScale size = root->mScale;
    Vec3 d;
    d.x = to.x - world[0][3];
    d.y = to.y - world[1][3];
    d.z = to.z - world[2][3];
    f32 len = PSVECMag((Vec*)&d);
    if (len < 0.0001f) {
        len = 0.0001f;
    }
    len = len / (10.0f * size.x);
    EffectScale scale;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 0.0f;
    scale.z = len;
    if (model->mData->mId != 0x67A) {
        HANG();
    }
    far->mScale = scale;
    near->mScale = scale;
    EffectModelInstance* body = ((EffectModel*)from->mModel->mSkeleton)->Part(8);
    root = model->Instance();
    root->mRot.x = 0.0f;
    root->mRot.y = body->mRot.y;
    root->mRot.z = 0.0f;
    root->mRot.x = WrapAngle(root->mRot.x);
    root->mRot.y = WrapAngle(root->mRot.y);
    root->mRot.z = WrapAngle(root->mRot.z);
    return 0;
}
#pragma pop

EffectCCrSentinelBeam::~EffectCCrSentinelBeam() {}
