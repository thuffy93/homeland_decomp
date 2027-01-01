// A glow on a creature's weapon (alone and client): each frame the effect's
// models follow the weapon model's position (midway between two of its nodes)
// and scale.
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" void SubstanceNodeWorldMatrix(EffectModel* model, int node, f32 out[3][4]); // node world matrix (main.dol)
extern "C" void PSVECScale(const Vec3* src, Vec3* dst, f32 scale);

EffectCCrWeapon::EffectCCrWeapon(const EffectSpec* spec, CCreature* on) : EffectCCr(spec, on) {
    if (!(on->mType & 0x10)) {
        HANG();
    }
}

u8 EffectCCrWeapon::IsDone() {
    if (!Owner()) {
        return 1;
    }
    if (mSpec.mFollowMode == 0 || mSpec.mFollowMode == 2) {
        Vec3 pos;
        GetWeaponPos(&pos);
        EffectModelRef it = EffectModelRef(this);
        for (; !it.Done(); it.Next()) {
            *(Vec3*)&it.Get()->Instance()->mPos = pos;
        }
    }
    Vec3 scale;
    GetWeaponScale(&scale);
    EffectModelRef it = EffectModelRef(this);
    for (; !it.Done(); it.Next()) {
        *(Vec3*)&it.Get()->Instance()->mScale = scale;
    }
    return 0;
}

#pragma push
#pragma opt_dead_assignments off
void EffectCCrWeapon::GetWeaponPos(Vec3* out) {
    EffectModel* weapon = WeaponModel();
    if (weapon) {
        f32 b[3][4];
        f32 a[3][4];
        SubstanceNodeWorldMatrix(weapon, 2, b);
        SubstanceNodeWorldMatrix(weapon, 1, a);
        Vec3 mid;
        f32 by = b[1][3];
        f32 ay = a[1][3];
        f32 bz = b[2][3];
        f32 az = a[2][3];
        mid.x = a[0][3] + b[0][3];
        mid.y = ay + by;
        mid.z = az + bz;
        PSVECScale(&mid, out, 0.5f);
    }
}
#pragma pop

void EffectCCrWeapon::GetWeaponScale(Vec3* out) {
    EffectModel* weapon = WeaponModel();
    if (weapon) {
        EffectModelInstance* part = weapon->Instance()->Child(0);
        out->x = part->mScale.x;
        out->y = part->mScale.y;
        out->z = part->mScale.z;
    }
}

EffectModel* EffectCCrWeapon::WeaponModel() {
    CCreature* owner = Owner();
    if (!(owner && owner->mModel)) {
        HANG();
    }
    AppearanceCPlayer* model = (AppearanceCPlayer*)owner->mModel;
    if (!model) {
        HANG();
    }
    return (EffectModel*)model->mSlotModels[0];
}

EffectCCrWeapon::~EffectCCrWeapon() {}
