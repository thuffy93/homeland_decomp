// The base of the effects on a creature (alone and client): the models are
// placed at the owner's joint with its rotation and scale as the spec says,
// follow it, and end with the owner, the time or the animation.
// NONMATCHING: Init (98.2%): solved, but it needs Effect.h. The effect holds
// a whole EffectSpec at 0x14 (id to mCheckField) and Init copies it with one
// assignment; that is exact with no pragma, once EffectSpec ends in two s8
// fields (additive, check field) instead of unk10 and unk12.
#include "game/Effect.h"
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/main/TFHSubstNode.h"

extern "C" CCreature* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];
extern "C" {
EffectModel* CreateModuleInstance(u32 id, int a, int b, int c);      // create a model (main.dol)
void AddToDrawList(EffectModel* model);                       // (main.dol)
EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int c); // create a model group (main.dol)
void ModelGroupLoadModels(EffectModelGroup* group);
void StartAnimGroup(EffectModelGroup* group);
void fn_8003A418(EffectModel* model, int layer);
void TintSubstanceMaterials(EffectModel* model, Color* color, int additive);
}

static const u8 sUnused[8] = {0xEB, 0xEB, 0xEB, 0xE6, 0x10, 0x10, 0x10, 0x10};

EffectCCr::EffectCCr(const EffectSpec* spec, CCreature* on) {
    mColor.r = 0;
    mColor.g = 0;
    mColor.b = 0;
    mColor.a = 0;
    Init(spec, on);
}

#pragma push
#pragma optimization_level 2
void EffectCCr::Init(const EffectSpec* spec, CCreature* on) {
    mOwner = on->mBeamNode;
    mId = spec->mId;
    mStart = spec->unk4;
    mEnd = spec->unk6;
    mScale = spec->mScale;
    mOwnerJoint = spec->unkC;
    mMode = spec->unkD;
    mScaleMode = spec->unkE;
    mLayer = spec->mVariant;
    mAdditive = ((const u8*)spec)[0x10];
    mCheckField = ((const u8*)spec)[0x11];
    mFollow = 0;
    mColor = COLOR_WHITE;
}
#pragma pop

u8 EffectCCr::Update() {
    u8 done = 0;
    if (mTime >= mStart) {
        if (Expired()) {
            return 1;
        }
        if (!mPlain && !mModel && (u32)mId != 0xFFFFFFFF) {
            Vec3 pos;
            if (!GetPosition(&pos)) {
                return 1;
            }
            if (!*(s8*)&mFollow && V20(&pos)) { // tested as signed
                return 1;
            }
            if (!Draw(&pos)) {
                return 1;
            }
        }
        done = IsDone();
    }
    mTime++;
    return done;
}

CCreature* EffectCCr::Owner() const {
    return fn_8001983C(gObjectTable, mOwner);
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

u8 EffectCCr::Draw(void* scene) {
    const Vec3* pos = (const Vec3*)scene;
    EffectScale rot;
    GetRotation(&rot);
    EffectScale scale;
    GetScale(&scale);
    mModel = CreateAnimGroup(mId, 0, 0, 4);
    if (mModel) {
        ModelGroupLoadModels(mModel);
        if (!mModel->mCount) {
            return 0;
        }
        StartAnimGroup(mModel);
        if (mPersist) {
            TFHSubstNodeAnimation* anim = mModel->mAnim;
            anim->mTime = *(f32*)((u8*)anim->mNode + 0x14);
            anim->WrapTime();
            mModel->mAnim->mSpeed = -1.0f;
        }
        if (mEnd != 0) {
            mModel->mAnim->mLoop = 1;
        }
    } else {
        mPlain = CreateModuleInstance(mId, 0, 0, 4);
        if (!mPlain) {
            return 0;
        }
        AddToDrawList(mPlain);
    }
    EffectModelRef it = EffectModelRef(this);
    f32 pz, py, px;
    px = pos->x;
    py = pos->y;
    pz = pos->z;
    for (; !it.Done(); it.Next()) {
        EffectModel* model = it.Get();
        EffectModelInstance* inst = model->Instance();
        inst->mPos.x = px;
        inst->mPos.y = py;
        inst->mPos.z = pz;
        inst->mRot = rot;
        inst->mRot.x = WrapAngle(inst->mRot.x);
        inst->mRot.y = WrapAngle(inst->mRot.y);
        inst->mRot.z = WrapAngle(inst->mRot.z);
        inst->mScale = scale;
        fn_8003A418(model, mLayer);
        s8 add = mAdditive;
        model->mFlag15 = add != 0;
        TintSubstanceMaterials(model, &mColor, add);
    }
    return 1;
}

u8 EffectCCr::GetPosition(Vec3* out) {
    CCreature* c = Owner();
    if (c && c->mModel) {
        return c->mModel->GetJoint(out, mOwnerJoint);
    }
    out->x = out->y = out->z = 0.0f;
    return 0;
}

u8 EffectCCr::GetRotation(EffectScale* out) {
    u8 ok = 0;
    out->x = out->y = out->z = 0.0f;
    CCreature* c = Owner();
    if (c) {
        ok = 1;
        if (mMode == 2) {
            EffectModelInstance* inst = ((EffectModel*)c->mModel->mSkeleton)->Instance();
            out->x = inst->mRot.x;
            out->y = inst->mRot.y;
            out->z = inst->mRot.z;
        }
    }
    return ok;
}

u8 EffectCCr::GetScale(EffectScale* out) {
    u8 ok = 0;
    out->x = out->y = out->z = 1.0f;
    CCreature* c = Owner();
    if (c) {
        AppearanceCCreature* a = c->mModel;
        EffectModelInstance* inst = ((EffectModel*)a->mSkeleton)->Instance();
        switch (mScaleMode) {
        case 1:
            ok = 1;
            break;
        case 0:
        case 3:
            out->x = inst->mScale.x;
            out->y = inst->mScale.y;
            out->z = inst->mScale.z;
            PSVECScale((Vec*)out, (Vec*)out, a->MassRatio());
            ok = 1;
            break;
        case 2:
            ok = 1;
            out->x = inst->mScale.x;
            out->y = inst->mScale.y;
            out->z = inst->mScale.z;
            break;
        }
    }
    if (ok) {
        PSVECScale((Vec*)out, (Vec*)out, mScale);
    }
    return ok;
}

u8 EffectCCr::Expired() {
    CCreature* c = Owner();
    if (!c || (mCheckField && !c->FieldCheckB())) {
        return 1;
    }
    s16 end = mEnd;
    if (end >= 0) {
        if (end == 0) {
            if (mModel) {
                TFHSubstNodeAnimation* anim;
                bool done;
                if (!mPersist) {
                    anim = mModel->mAnim;
                    done = 0;
                    if (!anim->mLoop && anim->mTime >= *(f32*)((u8*)anim->mNode + 0x14)) {
                        done = 1;
                    }
                } else {
                    done = 0.0f == mModel->mAnim->mTime;
                }
                if (done) {
                    return 1;
                }
            }
        } else if (mTime >= end + mStart) {
            return 1;
        }
    }
    return 0;
}

u8 EffectCCr::IsDone() {
    if (mMode == 0 || mMode == 2) {
        Vec3 pos;
        if (!GetPosition(&pos)) {
            return 1;
        }
        for (EffectModelRef it = EffectModelRef(this); !it.Done(); it.Next()) {
            EffectModelInstance* inst = it.Get()->Instance();
            inst->mPos.x = pos.x;
            inst->mPos.y = pos.y;
            inst->mPos.z = pos.z;
        }
    }
    if (mScaleMode == 3) {
        EffectScale scale;
        if (!GetScale(&scale)) {
            return 1;
        }
        for (EffectModelRef it = EffectModelRef(this); !it.Done(); it.Next()) {
            it.Get()->Instance()->mScale = scale;
        }
    }
    if (mMode == 2) {
        EffectScale rot;
        if (!GetRotation(&rot)) {
            return 1;
        }
        for (EffectModelRef it = EffectModelRef(this); !it.Done(); it.Next()) {
            EffectModelInstance* inst = it.Get()->Instance();
            inst->mRot = rot;
            inst->mRot.x = WrapAngle(inst->mRot.x);
            inst->mRot.y = WrapAngle(inst->mRot.y);
            inst->mRot.z = WrapAngle(inst->mRot.z);
        }
    }
    return 0;
}

u8 EffectCCr::V20(const Vec3* pos) {
    Vec2 at(pos->x, pos->z);
    return gCamera.mFollow.ShakeAt(&at, 37.5f);
}
