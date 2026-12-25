// A screen effect (client and alone): an effect model kept a fixed
// distance in front of the camera (1.5 / tan(fov / 2) along its view),
// turned to face it, every frame until it is done.
#include "types.h"
#include "game/Effect.h"
#include "game/main/TFHSubstNode.h"

extern "C" {
double __frsqrte(double);
double atan2(double y, double x);
double tan(double x);
void PSVECScale(const Vec* src, Vec* dst, f32 scale);
EffectModel* CreateModuleInstance(u32 id, int a, int b, int heap); // create a model
void AddToDrawList(EffectModel* model);
EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int heap); // create a model group
void StartAnimGroup(EffectModelGroup* group);
void ModelGroupLoadModels(EffectModelGroup* group);
void ModelGroupSetPos(EffectModelGroup* group, const Vec3* pos);       // place
void ModelGroupSetRot(EffectModelGroup* group, const EffectScale* rot); // turn
void ModelGroupSetVariant(EffectModelGroup* group, u8 variant);
void SetSubstanceVariant(EffectModel* model, u8 variant);
}
extern TFHSubstNodeObjectCamera* gTFHCamera;

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

EffectScreen::EffectScreen(const EffectScreenSpec* spec) {
    Init(spec);
}

void EffectScreen::Init(const EffectScreenSpec* spec) {
    mId = spec->mId;
    mDelay = spec->mDelay;
    mDuration = spec->mDuration;
    mVariant = spec->mVariant;
}

u8 EffectScreen::Update() {
    u8 done = 0;
    if (mTime >= mDelay) {
        if (!mPlain && !mModel && (u32)mId != 0xFFFFFFFF) {
            Start();
        }
        done = IsDone();
    }
    mTime++;
    return done;
}

void EffectScreen::Start() {
    mModel = CreateAnimGroup(mId, 0, 0, 4);
    if (mModel) {
        ModelGroupLoadModels(mModel);
        if (!mModel->mCount) {
            return;
        }
        StartAnimGroup(mModel);
        ModelGroupSetVariant(mModel, mVariant);
        for (u32 i = 0; i < mModel->mCount; i++) {
            mModel->Part(i)->mFlag15 = 1;
        }
        if (mPersist) {
            TFHSubstNodeAnimation* anim = mModel->mAnim;
            anim->mTime = anim->mNode->mEndTime;
            anim->WrapTime();
            mModel->mAnim->mSpeed = -1.0f;
        }
        if (mDuration) {
            mModel->mAnim->mLoop = true;
        }
    } else {
        mPlain = CreateModuleInstance(mId, 0, 0, 4);
        if (!mPlain) {
            return;
        }
        AddToDrawList(mPlain);
        SetSubstanceVariant(mPlain, mVariant);
        mPlain->mFlag15 = 1;
    }
    Place();
}

u8 EffectScreen::Finished() {
    if (!mPlain && (!mModel || !mModel->mCount)) {
        return 1;
    }
    if (mDuration >= 0) {
        if (mDuration == 0) {
            if (mModel) {
                TFHSubstNodeAnimation* anim;
                bool done;
                if (!mPersist) {
                    anim = mModel->mAnim;
                    done = 0;
                    if (!anim->mLoop && anim->mTime >= anim->mNode->mEndTime) {
                        done = 1;
                    }
                } else {
                    done = 0.0f == mModel->mAnim->mTime;
                }
                if (!done) {
                    goto no;
                }
            }
            return 1;
        } else if (mTime >= mDuration + mDelay) {
            return 1;
        }
    }
no:
    return 0;
}

static void CameraPose(Vec3* pos, EffectScale* rot);

u8 EffectScreen::IsDone() {
    if (Finished()) {
        return 1;
    }
    Place();
    return 0;
}

void EffectScreen::Place() {
    Vec3 pos;
    EffectScale rot;
    CameraPose(&pos, &rot);
    if (mPlain) {
        EffectModelInstance* inst = mPlain->Instance();
        inst->mPos.x = pos.x;
        inst->mPos.y = pos.y;
        inst->mPos.z = pos.z;
        inst = mPlain->Instance();
        inst->mRot = rot;
        inst->mRot.x = WrapAngle(inst->mRot.x);
        inst->mRot.y = WrapAngle(inst->mRot.y);
        inst->mRot.z = WrapAngle(inst->mRot.z);
    } else {
        ModelGroupSetPos(mModel, &pos);
        ModelGroupSetRot(mModel, &rot);
    }
}

// Where in front of the camera, and turned which way.
static void CameraPose(Vec3* pos, EffectScale* rot) {
    TFHSubstNodeObjectCamera* camera = gTFHCamera;
    Vec dir;
    camera->GetDirection(&dir, 1);
    PSVECScale(&dir, &dir, -1.0f);
    f32 flat = SqrtF(dir.x * dir.x + dir.z * dir.z);
    rot->x = atan2(-dir.y, flat);
    rot->y = atan2(dir.x, dir.z);
    rot->z = 0.0f;
    Mtx m;
    camera->mTransform->CalcWorldMatrix(m);
    f32 x = m[0][3];
    f32 y = m[1][3];
    f32 z = m[2][3];
    f32 t = (f32)tan(camera->mFov / 2.0f);
    PSVECScale(&dir, (Vec*)pos, -(1.5f / t));
    pos->x += x;
    pos->y += y;
    pos->z += z;
}
