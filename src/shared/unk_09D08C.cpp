// A particle (client unk_09D08C, alone unk_03338C; class named by the TCellArray<Particle> RTTI of its
// pool): a model (or a model group's first part) placed at a point, fading
// in, swaying sideways while it drifts, and fading out again. Its pool and
// ParticleSystem are unk_09C720. Other names are placeholders.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_09D08C.h"
#endif
#include "game/ZonePools.h"
#include "game/common.h"

struct SceneModel;
// A model group: its parts' state at +0x4 (placeholder).
struct SceneModelGroup {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u8* m4; // +0x18: shown
};

extern "C" {
f32 fn_8001AA98(void* rng, f32 min, f32 max); // a random value
extern u8 lbl_801ACAA4[];                     // the random generator
double sin(double x);
f32 PSVECMag(const Vec3* v);
void PSVECAdd(const Vec3* a, const Vec3* b, Vec3* out);
SceneModel* CreateModuleInstance(u32 id, int a, int b, int heap); // creates a model
void DestroyInstance(SceneModel* model);                      // frees a model
void AddToDrawList(SceneModel* model);
SceneModelGroup* CreateAnimGroup(u32 id, int a, int b, int heap);
void DestroyAnimGroup(SceneModelGroup* group);
void StartAnimGroup(SceneModelGroup* group);
int ModelGroupBind(SceneModelGroup* group, SceneModel* model);
u32 ModelGroupNeededIds(SceneModelGroup* group, u32* ids, u32 max);
int SharedMaterialBlendMode(SceneModel* model);
void TintSubstanceMaterials(SceneModel* model, const Color* color);
}

// What the effect looks like (placeholder).
struct DriftSpec {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u32 mModel;    // model (or model group) id
    /* 0x08 */ Vec3 mVelocity; // per frame
    /* 0x14 */ f32 mSway;     // sideways amplitude
    /* 0x18 */ f32 mSwayStep; // radians per frame
    /* 0x1C */ f32 mDistance; // how far it drifts
    /* 0x20 */ int mFadeFrames;
};

// A position copied as plain words.
struct DriftPos {
    f32 x, y, z;
};

// A model's scene node: its position at +0x20.
struct DriftNode {
    /* 0x000 */ u8 unk0[0x20];
    /* 0x020 */ DriftPos mPos;
    /* 0x02C */ u8 unk2C[0x110 - 0x2C];
    /* 0x110 */ s8 m110;
};

struct DriftModel {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ DriftNode** mNode;
};

struct Particle {
    /* 0x00 */ const DriftSpec* mSpec;
    /* 0x04 */ DriftModel* mModel;
    /* 0x08 */ SceneModelGroup* mGroup;
    /* 0x0C */ int mKind;
    /* 0x10 */ int mState; // 0 fading in, 1 fading out
    /* 0x14 */ f32 mPhase;
    /* 0x18 */ s16 mTimer;
    /* 0x1A */ u8 mAlpha;
    /* 0x1B */ u8 mAlive;
};


extern "C" {
extern u32 lbl_3_bss_5F598[6];
#define sPool (*(TCellArray<Particle>*)lbl_3_bss_5F598) // (ParticleSystem's, unk_09C720)

static inline DriftNode* NodeOf(DriftModel* m) {
    return m->mNode ? *m->mNode : 0;
}

void ApplyParticleColor(Particle* d);

// The pool's destructor (the template's, weak in the original).
TCellArray<Particle>* fn_3_9D08C(TCellArray<Particle>* pool) {
    pool->~TCellArray<Particle>();
    return pool;
}

void* fn_3_9D0D0(u32 size) {
    return sPool.Alloc(size);
}

void ParticleFree(void* p) {
    sPool.Free(sPool.IndexOf(p));
}

Particle* fn_3_9D144(Particle* d, const Vec3* pos, const DriftSpec* spec) {
    d->mSpec = spec;
    d->mGroup = 0;
    d->mAlive = 0;
    d->mModel = (DriftModel*)CreateModuleInstance(d->mSpec->mModel, 0, 0, 5);
    if (!d->mModel) {
        d->mGroup = CreateAnimGroup(d->mSpec->mModel, 0, 0, 5);
        if (!d->mGroup) {
            return d;
        }
        u32 id;
        ModelGroupNeededIds(d->mGroup, &id, 1);
        if (id == 0xFFFFFFFF) {
            while (true) {
            }
        }
        d->mModel = (DriftModel*)CreateModuleInstance(id, 0, 0, 5);
        if (!d->mModel) {
            return d;
        }
        ModelGroupBind(d->mGroup, (SceneModel*)d->mModel);
        d->mGroup->m4[0x18] = 1;
        StartAnimGroup(d->mGroup);
    }
    d->mKind = SharedMaterialBlendMode((SceneModel*)d->mModel);
    d->mAlpha = 0;
    AddToDrawList((SceneModel*)d->mModel);
    DriftNode* node = NodeOf(d->mModel);
    node->mPos.x = pos->x;
    node->mPos.y = pos->y;
    node->mPos.z = pos->z;
    ApplyParticleColor(d);
    d->mState = 0;
    f32 phase = fn_8001AA98(lbl_801ACAA4, 0.0f, 6.2831855f);
    while (phase < 0.0f) {
        phase += 6.2831855f;
    }
    while (phase > 6.2831855f) {
        phase -= 6.2831855f;
    }
    d->mPhase = phase;
    d->mTimer = d->mSpec->mDistance / PSVECMag(&d->mSpec->mVelocity);
    d->mAlive = 1;
    return d;
}

Particle* fn_3_9D33C(Particle* d, s16 del) {
    if (d) {
        if (d->mModel) {
            DestroyInstance((SceneModel*)d->mModel);
            d->mModel = 0;
        }
        if (d->mGroup) {
            DestroyAnimGroup(d->mGroup);
            d->mGroup = 0;
        }
        if (del > 0) {
            ParticleFree(d);
        }
    }
    return d;
}

// A frame: fades in until its time is up, then fades out and is freed.
void fn_3_9D3B8(Particle* d) {
    switch (d->mState) {
    case 0: {
        int a = d->mAlpha + 0xC;
        d->mAlpha = a < 0xFF ? a : 0xFF;
        if (--d->mTimer < 0) {
            d->mState = 1;
            d->mTimer = d->mSpec->mFadeFrames;
        }
        break;
    }
    case 1: {
        if (--d->mTimer <= 0) {
            fn_3_9D33C(d, 1);
            return;
        }
        int a = (int)(d->mAlpha - 255.0f / d->mSpec->mFadeFrames);
        d->mAlpha = a > 0 ? a : 0;
        break;
    }
    }
    ApplyParticleColor(d);
    DriftPos pos = NodeOf(d->mModel)->mPos;
    PSVECAdd((Vec3*)&pos, &d->mSpec->mVelocity, (Vec3*)&pos);
    f32 before = d->mSpec->mSway * (f32)sin(d->mPhase);
    f32 phase = d->mPhase + d->mSpec->mSwayStep;
    while (phase < 0.0f) {
        phase += 6.2831855f;
    }
    while (phase > 6.2831855f) {
        phase -= 6.2831855f;
    }
    d->mPhase = phase;
    f32 after = d->mSpec->mSway * (f32)sin(d->mPhase);
    pos.x += after - before;
    NodeOf(d->mModel)->mPos = pos;
}

void fn_3_9D5EC(Particle* d, s8 on) {
    NodeOf(d->mModel)->m110 = on;
}

// Its colour: white with its alpha (kinds 2 and 3 fade the colour too).
void ApplyParticleColor(Particle* d) {
    Color c;
    *(u32*)&c = *(const u32*)&COLOR_WHITE; // a word copy, as the original
    if (d->mKind == 2 || d->mKind == 3) {
        c.r = c.g = c.b = d->mAlpha;
    } else {
        c.a = d->mAlpha;
    }
    TintSubstanceMaterials((SceneModel*)d->mModel, &c);
}
}
