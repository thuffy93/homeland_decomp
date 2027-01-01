// A beam from a creature to a joint of another (alone and client): a second
// model is stretched each frame so its length reaches the target joint.
#include "game/Effect.h"
#include "game/StateCC.h"
extern "C" f32 PSVECMag(const Vec3* v);

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" EffectModel* CreateModuleInstance(u32 id, int a, int b, int c); // create a model (main.dol)
extern "C" void AddToDrawList(EffectModel* model);                  // (main.dol)
extern "C" void DestroyInstance(EffectModel* model);                  // free a model (main.dol)
extern "C" void BindSubstanceNodes(EffectModel* model, u32 flags, int a, EffectModelInstance* inst); // attach (main.dol)

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrBeam::EffectCCrBeam(const EffectSpec* spec, CCreature* from, u16 target, int joint)
    : EffectCCr(spec, from) {
    mTarget = target;
    mJoint = joint;
    mBeam = 0;
}

EffectCCrBeam::~EffectCCrBeam() {
    if (mBeam) {
        DestroyInstance(mBeam);
        mBeam = 0;
    }
}

u8 EffectCCrBeam::Draw(void* scene) {
    mBeam = CreateModuleInstance(0x70000009, 0, 0, 4);
    if (!mBeam) {
        return 0;
    }
    AddToDrawList(mBeam);
    mBeam->Instance()->mShown = 0;
    if (!EffectCCr::Draw(scene)) {
        return 0;
    }
    EffectModelRef ref(this);
    EffectModel* model = ref.Get();
    if (!model) {
        return 0;
    }
    BindSubstanceNodes(model, 0x80000000, 6, mBeam->Instance());
    return 1;
}

u8 EffectCCrBeam::IsDone() {
    if (EffectCCr::IsDone()) {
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
    Vec3 to;
    target->mModel->GetJoint(&to, (u8)mJoint);
    mBeam->Instance()->mPos = *(EffectScale*)&to;
    EffectScale from = model->Instance()->mPos;
    Vec3 d;
    d.x = to.x - from.x;
    d.y = to.y - from.y;
    d.z = to.z - from.z;
    f32 len = PSVECMag(&d);
    if (len < 0.0001f) {
        len = 0.0001f;
    }
    if (model->mData->mId != 0x643) {
        HANG();
    }
    len /= 10.0f;
    EffectScale& scale = model->Part(7)->mScale;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = len;
    return 0;
}
