// The shield glow on a creature (alone and client): each frame the effect's
// models follow the position and scale of the creature model's shield.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/main/TFHSubstNode.h"

EffectCCrShield::EffectCCrShield(const EffectSpec* spec, CCreature* on) : EffectCCr(spec, on) {
    if (!(on->mType & 0x10)) {
        HANG();
    }
}

u8 EffectCCrShield::IsDone() {
    if (!Owner()) {
        return 1;
    }
    if (mSpec.mFollowMode == 0 || mSpec.mFollowMode == 2) {
        Vec3 pos;
        GetShieldPos(&pos);
        EffectModelRef it = EffectModelRef(this);
        for (; !it.Done(); it.Next()) {
            *(Vec3*)&it.Get()->Instance()->mPos = pos;
        }
    }
    Vec3 scale;
    GetShieldScale(&scale);
    EffectModelRef it = EffectModelRef(this);
    for (; !it.Done(); it.Next()) {
        *(Vec3*)&it.Get()->Instance()->mScale = scale;
    }
    return 0;
}

void EffectCCrShield::GetShieldPos(Vec3* out) {
    EffectModel* shield = ShieldModel();
    if (shield) {
        Mtx m;
        ((TFHSubstNodeTransform*)shield->Instance())->CalcWorldMatrix(m);
        out->x = m[0][3];
        out->y = m[1][3];
        out->z = m[2][3];
    }
}

void EffectCCrShield::GetShieldScale(Vec3* out) {
    EffectModel* shield = ShieldModel();
    if (shield) {
        EffectModelInstance* part = shield->Instance()->Child(0);
        out->x = part->mScale.x;
        out->y = part->mScale.y;
        out->z = part->mScale.z;
    }
}

EffectModel* EffectCCrShield::ShieldModel() {
    CCreature* owner = Owner();
    if (!(owner && owner->mModel)) {
        HANG();
    }
    AppearanceCPlayer* model = (AppearanceCPlayer*)owner->mModel;
    if (!model) {
        HANG();
    }
    return (EffectModel*)model->mSlotModels[1];
}

EffectCCrShield::~EffectCCrShield() {}
