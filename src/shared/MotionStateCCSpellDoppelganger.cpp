// The doppelganger spell (alone and client): the caster (and up to three
// clones, the targets' creatures) vanish while twelve images circle a
// triangle (two clones) or a square around a point ahead, then everyone
// reappears there facing the target. The images are main.dol models in
// file-static heap blocks.
// NONMATCHING: Spin (98%): the original loads 1.732 before the radius (the
// copy taken with propagation off keeps the multiply at run time), and the
// angle adds come out with their operands swapped. Tint (88%): the original loads
// the white once and spills it to one stack temporary while filling the key table;
// ours spills it for each ToKey. ToKey on the first key only, with the other two read
// directly, gives the one spill (93.8), but nothing explains the mix. Then only the
// call is left: the key table's lis comes before the tick's conversion (f32, int and
// s16 locals or inlines for the tick, a pointer to the keys and a wrapper: no change).
#include "game/StateCC.h"
#include "game/Camera.h"

extern "C" {
double fmod(double x, double y);
void* fn_800182A8(int heap, u32 size);                         // heap block (main.dol)
void fn_80018378(void* block);                                 // free a heap block (main.dol)
struct Model* CreateModuleInstance(int id, void* block, u32 size, int a); // load a model (main.dol)
void AddToDrawList(struct Model* model);                         // (main.dol)
void DestroyInstance(struct Model* model);                         // destroy a model (main.dol)
void fn_8003A888(struct Model* model, int a);                  // (main.dol)
void TintSubstanceMaterials(struct Model* model, const struct Rgba* color);     // tint (main.dol)
void fn_80031090(int layer, const Color* color, int frames);   // screen tint (main.dol)
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);   // move along an angle
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
void Vec2ToXZ(Vec3* out, const Vec2* in);                   // (x, 0, y) from a Vec2
}
f32 NormalizeAngle(f32 angle);

struct Angle {
    Angle() {}
    Angle(f32 v) : value(v) {}
    Angle& operator+=(f32 d);
    f32 value;
};

// A drawn model instance (main.dol). Placeholder.
struct ModelInstance {
    /* 0x000 */ u8 unk0[0x20];
    /* 0x020 */ f32 x, y, z;
    /* 0x02C */ u8 unk2C[0xE4];
    /* 0x110 */ u8 mShown;
};

struct Model {
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ ModelInstance** mInstance;

    ModelInstance* Instance() { return mInstance ? *mInstance : 0; }
};

// A colour handled as one word (main.dol's colour type; Color is the
// byte-aligned game type). Placeholder.
struct Rgba {
    Rgba() {}
    Rgba(u32 v) : value(v) {}
    u32 value;
};
struct KeyRgba {
    u32 value;
};
struct ColorKey {
    f32 t; // -1: end
    KeyRgba color;
};
static inline KeyRgba ToKey(const Color& c) {
    KeyRgba k;
    k.value = *(const u32*)&c;
    return k;
}
extern "C" Rgba fn_80007F40(const ColorKey* keys, f32 t); // colour along keys (main.dol)

static const u32 sUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const f32 kRadius = 15.0f; // distance of the image ring

static void* sBlocks[40];
static void* sMainBlock;
static Model* sMainModel;
static Model* sModels[40];
static f32 sSpin;
static s16 sTick;
static Vec2 sCenter;
static Vec2 sOrigin;
static f32 sFacing;
static s8 sClones;

class MotionStateCCSpellDoppelganger : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    void CreateModels(CCreature* owner);
    Rgba Tint();
    void Spin(const Vec2& center);
    void HideModels();

    /* 0x3F4 */ CCreature* mClones[3];
};

static inline void SetInstancePos(ModelInstance* inst, Vec3 pos) {
    inst->x = pos.x;
    inst->y = pos.y;
    inst->z = pos.z;
}

void MotionStateCCSpellDoppelganger::Enter(CCreature* owner) {
    Prepare(owner);
    owner->mFloatText.Clear();
    sClones = 0;
    for (int i = 0; i < 3; i++) {
        u16 id = mTargets[0].mClones.mIds[i];
        if (id == 0xFFFF) {
            mClones[i] = 0;
        } else {
            sClones++;
            mClones[i] = FindCreature(id);
            if (!(mClones[i]->mType & 0x20)) {
                HANG();
            }
            if (mClones[i]) {
                mClones[i]->mModel->mShadowOn2 = 0;
                mClones[i]->mModel->SetVisible(0);
            }
        }
    }
    for (u32 i = 0; i < 40; i++) {
        sBlocks[i] = fn_800182A8(4, 0x400);
        if (!sBlocks[i]) {
            HANG();
        }
    }
    sMainBlock = fn_800182A8(4, 0x400);
    if (!sMainBlock) {
        HANG();
    }
    sFacing = mTargets[0].mMove.mAngle;
    sCenter = *(const Vec2*)mTargets[0].mMove.mPos;
    sOrigin = *(const Vec2*)mTargets[0].mMove.mPos;
    StepAlongAnglePtr(&sOrigin, &sFacing, kRadius);
}

void MotionStateCCSpellDoppelganger::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == 0) {
        Color tint(30, 15, 30, 65);
        fn_80031090(3, &tint, 30);
    }
    if (frame >= mPlayer.GetFrame()) {
        s16 t = mPlayer.CurFrame() - mPlayer.GetFrame();
        if (t == 15) {
            owner->GetBalloon()->Clear();
            owner->mModel->SetVisible(0);
            CreateModels(owner);
        }
        if (t > 15) {
            Spin(Vec2(sOrigin.x, sOrigin.y));
        }
        if (t < 30) {
            owner->mHeight -= 0.5f;
        } else if ((s16)(t - 30) < 30) {
            Spin(Vec2(sOrigin.x, sOrigin.y));
        } else {
            int back = t - 60;
            if ((s16)back == 0) {
                Color clear(0, 0, 0, 0);
                fn_80031090(3, &clear, 30);
                owner->mPos.x = sOrigin.x;
                owner->mPos.y = sOrigin.y;
                CCreature* target = FindCreature(mTargets[0].mId);
                if (target) {
                    const Vec2& to = target->mPos;
                    bool moved = owner->mPos.x != to.x || owner->mPos.y != to.y;
                    if (moved) {
                        f32 a;
                        fn_800087E0(&a, &owner->mPos, &to);
                        if (!(owner->mFlags23 & 0x10)) {
                            owner->mFacing = a;
                        }
                    }
                }
                owner->mHeight = -15.0f;
                for (int i = 0; i < 3; i++) {
                    if (mClones[i]) {
                        mClones[i]->mHeight = -15.0f;
                        mClones[i]->mModel->mShadowOn2 = 1;
                    }
                }
            }
            if ((s16)back < 15) {
                Spin(Vec2(sOrigin.x, sOrigin.y));
            }
            if ((s16)back == 15) {
                owner->mModel->SetVisible(1);
                for (int i = 0; i < 3; i++) {
                    if (mClones[i]) {
                        mClones[i]->mModel->SetVisible(1);
                    }
                }
                HideModels();
            }
            if ((s16)back < 30) {
                owner->mHeight = 0.5f + owner->mHeight;
                for (int i = 0; i < 3; i++) {
                    if (mClones[i]) {
                        mClones[i]->mHeight = 0.5f + mClones[i]->mHeight;
                    }
                }
            }
        }
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCSpellDoppelganger::Exit(CCreature* owner) {
    if (sMainModel) {
        DestroyInstance(sMainModel);
        sMainModel = 0;
    }
    for (u32 i = 0; i < 40; i++) {
        if (sModels[i]) {
            DestroyInstance(sModels[i]);
            sModels[i] = 0;
        }
    }
    for (u32 i = 0; i < 40; i++) {
        fn_80018378(sBlocks[i]);
    }
    fn_80018378(sMainBlock);
}

void MotionStateCCSpellDoppelganger::CreateModels(CCreature* owner) {
    sSpin = 0.0f;
    sTick = 0;
    Rgba tint = Tint();
    for (u32 i = 0; i < 40; i++) {
        Model* model = CreateModuleInstance(0x69C, sBlocks[i], 0x400, 4);
        if (!model) {
            HANG();
        }
        AddToDrawList(model);
        sModels[i] = model;
        model->Instance()->mShown = 0;
        fn_8003A888(model, 1);
        TintSubstanceMaterials(model, &tint);
    }
    sMainModel = CreateModuleInstance(0x69C, sMainBlock, 0x400, 4);
    if (!sMainModel) {
        HANG();
    }
    AddToDrawList(sMainModel);
    sMainModel->Instance()->mShown = 0;
}

Rgba MotionStateCCSpellDoppelganger::Tint() {
    static ColorKey sKeys[] = {
        {0.0f, ToKey(COLOR_WHITE)},
        {30.0f, {0xFF40FFFF}},
        {60.0f, ToKey(COLOR_WHITE)},
        {-1.0f, ToKey(COLOR_WHITE)},
    };
    return fn_80007F40(sKeys, sTick);
}

void MotionStateCCSpellDoppelganger::Spin(const Vec2& center) {
    f32 facing = sFacing;
    HideModels();
    Rgba tint = Tint();
    f32 R = kRadius;
    double triangle = 1.732 * R;
    double square = 1.4142 * R;
    for (u32 i = 0; i < 12; i++) {
        Model* model = sModels[i];
        ModelInstance* inst = model->Instance();
        Vec2 pos = sCenter;
        if (sClones == 2) {
            f32 side = triangle;
            f32 along = fmod(sSpin + 3.0f * side / 12.0f * i, 3.0f * side);
            int edge = along / side;
            f32 turn = 6.2831855f * (edge * 120) / 360.0f;
            Angle dir = NormalizeAngle(turn + facing);
            StepAlongAnglePtr(&pos, &dir.value, kRadius);
            dir += 2.617994f;
            StepAlongAnglePtr(&pos, &dir.value, along - edge * side);
        } else {
            f32 side = square;
            f32 along = fmod(sSpin + 4.0f * side / 12.0f * i, 4.0f * side);
            int edge = along / side;
            f32 turn = 6.2831855f * (edge * 90) / 360.0f;
            Angle dir = NormalizeAngle(turn + facing);
            StepAlongAnglePtr(&pos, &dir.value, kRadius);
            dir += 2.3561945f;
            StepAlongAnglePtr(&pos, &dir.value, along - edge * side);
        }
        Vec3 at;
        Vec2ToXZ(&at, &pos);
        if (!gCamera.GetField()->HasGround(&at)) {
            inst->mShown = 0;
        } else {
            at.y += 1.5f;
            SetInstancePos(inst, at);
            inst->mShown = 1;
            TintSubstanceMaterials(model, &tint);
        }
    }
    sSpin += 2.0f;
    sTick = (sTick + 1) % 60;
}

void MotionStateCCSpellDoppelganger::HideModels() {
    sMainModel->Instance()->mShown = 0;
    for (int i = 0; i < 40; i++) {
        sModels[i]->Instance()->mShown = 0;
    }
}

int MotionStateCCSpellDoppelganger::GetId() {
    return 0x5B;
}
