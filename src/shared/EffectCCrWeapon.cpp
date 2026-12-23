// A glow on a creature's weapon (alone and client): each frame the effect's
// models follow the weapon model's position (midway between two of its nodes)
// and scale.
// NONMATCHING: GetWeaponPos (97.9%): the original adds the y, z, then x
// components, loading b's y and z before a's but adding a + b. Tried all six
// member-assignment orders and named-local orders with a + b and b + a,
// Vec3 temporaries of a and/or b, += forms, free and member operator+,
// matrix-position inlines, a loop, autowrap; a C permuter harness got 80 -> 40
// in 10 min. Best (99.7, only the x loads swapped, not kept because the order
// is arbitrary and it still needs the pragma): b's position copied to a Vec3
// in the order y, z, x, then a's, then mid.x/y/z = a + b. Without the pragma
// most forms give the same 97.8 code.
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
        Vec3 mid(a[0][3] + b[0][3], a[1][3] + b[1][3], a[2][3] + b[2][3]);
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
