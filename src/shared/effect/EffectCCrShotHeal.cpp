// A healing orb (alone and client): it grows on the caster's joint for eight
// frames, waits there, flies to the target's joint, then swells and fades
// out over it.
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" void TintSubstanceMaterials(EffectModel* model, const void* color); // tint (main.dol)
f32 CreatureDistance(CCreature* from, CCreature* to);

static inline f32 FMin(f32 a, f32 b) {
    return a < b ? a : b;
}

struct Rgba8 {
    u8 r, g, b, a;
};

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCrShotHeal::EffectCCrShotHeal(const EffectSpec* spec, CCreature* from, CCreature* to, int joint)
    : EffectCCr(spec, from) {
    mJoint = joint;
    if (!from) {
        HANG();
    }
    if (!to) {
        HANG();
    }
    mTarget = to->mBeamNode;
    mFrames = (s16)TravelFrames(from, to);
    mSpec.mDuration = -1;
}

u8 EffectCCrShotHeal::IsDone() {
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
    EffectModelRef it = EffectModelRef(this);
    EffectModel* model = it.Get();
    if (!model) {
        return 1;
    }
    EffectScale pos = model->Instance()->mPos;
    s16 t = mTime - mSpec.mStart;
    if (t <= 8) {
        f32 s = t / 8.0f;
        EffectModelInstance* inst = model->Instance();
        inst->mScale.x = s;
        inst->mScale.y = s;
        inst->mScale.z = s;
        owner->mModel->GetJoint((Vec3*)&pos, mSpec.mJoint);
    } else if (t <= 40) {
        owner->mModel->GetJoint((Vec3*)&pos, mSpec.mJoint);
    } else if (t <= mFrames) {
        f32 k = 1.0f / (mFrames - t + 1);
        Vec3 to;
        target->mModel->GetJoint(&to, mJoint & 0xFF);
        const EffectScale* q = &pos;
        f32 dx = to.x - q->x;
        f32 dy = to.y - q->y;
        f32 dz = to.z - q->z;
        pos.x += dx * k;
        pos.y += dy * k;
        pos.z += dz * k;
    } else if (t < mFrames + 8) {
        Rgba8 color = {255, 255, 255, 255};
        f32 fade = FMin((mFrames + 8 - t) / 5.0f, 1.0f);
        color.a = fade * 255.0f;
        for (it = EffectModelRef(this); !it.Done(); it.Next()) {
            EffectModelInstance* inst = it.Get()->Instance();
            f32 s = inst->mScale.z;
            s += 1.0f;
            inst->mScale.x = s;
            inst->mScale.y = s;
            inst->mScale.z = s;
            TintSubstanceMaterials(it.Get(), &color);
        }
        target->mModel->GetJoint((Vec3*)&pos, mJoint & 0xFF);
    } else {
        return 1;
    }
    for (it = EffectModelRef(this); !it.Done(); it.Next()) {
        EffectModelInstance* inst = it.Get()->Instance();
        inst->mPos.x = pos.x;
        inst->mPos.y = pos.y;
        inst->mPos.z = pos.z;
    }
    return 0;
}

s16 EffectCCrShotHeal::TravelFrames(CCreature* from, CCreature* to) {
    return 40.0f + 20.0f * (CreatureDistance(from, to) / 25.0f);
}

EffectCCrShotHeal::~EffectCCrShotHeal() {}

bool EffectCCrShotHeal::V20(const Vec3* pos) {
    return 0;
}
