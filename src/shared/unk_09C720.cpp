// The particle system (client unk_09C720, alone unk_032A20; named by its
// pool's "ParticleSystem"): the field's ambient particles (unk_09D08C),
// spawned at random points of the field mesh's triangles around the
// camera at the field file's rate, with their settings, and updated each
// frame. The field loader (FieldDiscLoader.cpp) hands it the settings and
// the mesh; FieldShown.cpp shows and hides them. Placeholder names.
// NONMATCHING: every function and section scores 100% in both modules
// (2026-12-20), but flipping the units fails the client and alone SHA-1s.
// Linked from source, the unused helper at the end is dead-stripped as in
// the original, but this TU also emits the pool's weak destructor
// (__dt__21TCellArray<8Particle>Fv) right after __sinit, where the
// original has it: symbols.txt calls that copy fn_3_9D08C (alone
// fn_2_3338C) and splits it into unk_09D08C, whose source defines it again
// under that name, so the REL gets both. The flip needs the dtor moved into
// this unit's split under its real name.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_09C720.h"
#endif
#include "game/ZonePools.h"
#include "game/common.h"
#include "game/CameraOfs.h"

struct Particle; // unk_09D08C

extern "C" {
f32 fn_8001AA98(void* rng, f32 min, f32 max); // a random value
extern u8 lbl_801ACAA4[];                     // the random generator
void fn_80018378(void* p);                    // frees a block
Vec2* fn_80008738(Vec2* out, const Vec3* in); // (x, z) of a Vec3
Vec3* fn_80008E84(Vec3* out, const Vec2* in); // a Vec3 from (x, z)
// The camera (its target at +0x134/+0x13C).
extern u8 gCamera[];
}
void RandomPointInTriangle(Vec2* out, const Vec2* a, const Vec2* b, const Vec2* c);
f32 PlaneHeight(const Vec3* pos, const Vec3* a, const Vec3* b, const Vec3* c);

// The particles' settings, as the field file has them (placeholder).
struct ParticleSettings {
    /* 0x00 */ f32 mRate; // per frame
    /* 0x04 */ u32 m4;
    /* 0x08 */ u32 m8;
    /* 0x0C */ u32 mC;
    /* 0x10 */ u32 m10;
    /* 0x14 */ f32 m14;
    /* 0x18 */ f32 m18;
    /* 0x1C */ f32 m1C;
    /* 0x20 */ u32 m20;
};

// A mesh triangle: its vertices and area.
struct FieldTri {
    /* 0x0 */ u16 mVerts[3];
    /* 0x6 */ u8 unk6[2];
    /* 0x8 */ f32 mArea;
};

struct FieldVert {
    FieldVert() {}
    FieldVert(const FieldVert& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    FieldVert& operator=(const FieldVert& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    f32 x, y, z;
};

// The field mesh (offsets fixed up to pointers by fn_3_9CAC4).
struct FieldMesh {
    /* 0x0 */ u8 unk0[2];
    /* 0x2 */ u16 mTriCount;
    /* 0x4 */ u8 unk4[4];
    /* 0x8 */ FieldVert* mVerts;
    /* 0xC */ FieldTri* mTris;
};

// The triangles near the camera.
struct TriList {
    /* 0x0 */ f32 mArea;
    /* 0x4 */ u16 mCount;
    /* 0x6 */ u16 mTris[200];
};

// The system's state (defined at the end of the file).
extern f32 lbl_3_bss_5F55C; // the particles due
extern s8 lbl_3_bss_5F560;  // (it is set)
extern ParticleSettings lbl_3_bss_5F564;
extern FieldMesh* lbl_3_bss_5F588;
extern TCellArray<Particle> lbl_3_bss_5F598; // the particles
extern s8 lbl_3_bss_5F5B0;  // spawning
extern s8 lbl_3_bss_5F5B1;  // shown
extern u32 lbl_3_bss_5F5B4; // the mesh's size
extern u8 lbl_3_bss_5F5B8;  // its checksum
#define sDue lbl_3_bss_5F55C
#define sDueSet lbl_3_bss_5F560
#define sSettings lbl_3_bss_5F564
#define sMesh lbl_3_bss_5F588
#define sParticles lbl_3_bss_5F598
#define sSpawning lbl_3_bss_5F5B0
#define sShown lbl_3_bss_5F5B1
#define sMeshSize lbl_3_bss_5F5B4
#define sMeshSum lbl_3_bss_5F5B8

// A particle (unk_09D08C).
struct Particle {
    /* 0x00 */ u8 unk0[0x1B];
    /* 0x1B */ s8 mAlive;
};

extern "C" {
void* fn_3_9D0D0(u32 size);                                         // its new
Particle* fn_3_9D144(Particle* p, const f32* pos, const ParticleSettings* settings);
Particle* fn_3_9D33C(Particle* p, s16 del);                         // its destructor
void fn_3_9D3B8(Particle* p);                                       // a frame
void fn_3_9D5EC(Particle* p, u8 on);                                // shown
void fn_3_9CB84(TriList* list, const FieldMesh* mesh, const f32* min, const f32* max);
void fn_3_9CCC0(f32* pos, const FieldMesh* mesh, const TriList* list);
u8 fn_3_9CF40();

void fn_3_9C720() {
    sParticles.Create(5, 0x1C, 0x3E8, (int)"ParticleSystem");
    sSettings.mRate = 0.0f;
    sMesh = 0;
    sSpawning = 1;
    sShown = 1;
}

void fn_3_9C794() {
    sSpawning = 0;
    if (sParticles.mFlags & CellArray::FLAG_INIT) {
        CellArrayIterator3 it(&sParticles);
        while (!it.IsEnd()) {
            fn_3_9D33C((Particle*)it.Get(), 1);
            it.Next();
        }
        sParticles.Release();
    }
    if (sMesh) {
        fn_80018378(sMesh);
        sMesh = 0;
    }
}

// A frame: spawns the particles due around the camera, then updates them.
void fn_3_9C834() {
    if ((sParticles.mFlags & CellArray::FLAG_INIT) && sSettings.mRate != 0.0f && sMesh && sShown) {
        if (sSpawning) {
            const Vec3* cam = (const Vec3*)(gCamera + CAM_OFS(0x134));
            f32 min[3] = {0.0f, 0.0f, 0.0f};
            min[0] = cam->x - 60.0f;
            min[2] = cam->z - 60.0f;
            f32 max[3] = {0.0f, 0.0f, 0.0f};
            max[0] = cam->x + 60.0f;
            max[2] = cam->z + 60.0f;
            TriList list;
            fn_3_9CB84(&list, sMesh, min, max);
            if (!sDueSet) {
                sDue = 0.0f;
                sDueSet = 1;
            }
            sDue += sSettings.mRate * list.mArea;
            while (sDue >= 1.0f) {
                sDue -= 1.0f;
                if (!list.mCount) {
                    continue;
                }
                f32 pos[3];
                fn_3_9CCC0(pos, sMesh, &list);
                Particle* p = (Particle*)fn_3_9D0D0(0x1C);
                if (p) {
                    p = fn_3_9D144(p, pos, &sSettings);
                }
                if (!p) {
                    sDue = 0.0f;
                    break;
                }
                if (!p->mAlive) {
                    fn_3_9D33C(p, 1);
                    sDue = 0.0f;
                    break;
                }
            }
        }
        CellArrayIterator3 it(&sParticles);
        while (!it.IsEnd()) {
            fn_3_9D3B8((Particle*)it.Get());
            it.Next();
        }
    }
}

void fn_3_9CA70(const ParticleSettings* settings) {
    sSettings.mRate = settings->mRate;
    sSettings.m4 = settings->m4;
    sSettings.m8 = settings->m8;
    sSettings.mC = settings->mC;
    sSettings.m10 = settings->m10;
    sSettings.m14 = settings->m14;
    sSettings.m18 = settings->m18;
    sSettings.m1C = settings->m1C;
    sSettings.m20 = settings->m20;
}

void fn_3_9CAC4(FieldMesh* mesh) {
    sMesh = mesh;
    mesh->mVerts = (FieldVert*)((u8*)mesh + (u32)mesh->mVerts);
    sMesh->mTris = (FieldTri*)((u8*)sMesh + (u32)sMesh->mTris);
}

void fn_3_9CAEC(u8 on) {
    if (sShown != on) {
        sShown = on;
        CellArray::Iterator it(&sParticles);
        while (!it.IsEnd()) {
            fn_3_9D5EC((Particle*)it.Get(), sShown != 0);
            it.Next();
        }
    }
}

// The triangles whose x/z bounds overlap the box. Both bounds start as the
// first corner (lo = hi = ...): the original keeps hi on the stack, its
// address taken by the assignment's result, and lo in registers.
void fn_3_9CB84(TriList* list, const FieldMesh* mesh, const f32* min, const f32* max) {
    u32 i;
    const FieldTri* tri;
    list->mCount = 0;
    list->mArea = 0.0f;
    tri = mesh->mTris;
    for (i = 0; i < mesh->mTriCount; i++, tri++) {
        FieldVert lo;
        FieldVert hi;
        lo = hi = mesh->mVerts[tri->mVerts[0]];
        for (int j = 1; j < 3; j++) {
            const FieldVert* v = &mesh->mVerts[tri->mVerts[j]];
            if (lo.x > v->x) {
                lo.x = v->x;
            }
            if (lo.z > v->z) {
                lo.z = v->z;
            }
            if (hi.x < v->x) {
                hi.x = v->x;
            }
            if (hi.z < v->z) {
                hi.z = v->z;
            }
        }
        if (min[0] < hi.x && min[2] < hi.z && max[0] > lo.x && max[2] > lo.z) {
            if (list->mCount >= 200) {
                while (true) {
                }
            }
            list->mTris[list->mCount] = i;
            list->mArea += tri->mArea;
            list->mCount++;
        }
    }
}

// A random point in a triangle, its corners taken by value.
static inline void RandomIn(Vec2* out, FieldVert a, FieldVert b, FieldVert c) {
    // (declared in the order of the original's stack slots)
    Vec2 xc;
    Vec2 xb;
    Vec2 xa;
    RandomPointInTriangle(out, fn_80008738(&xa, (const Vec3*)&a), fn_80008738(&xb, (const Vec3*)&b),
                          fn_80008738(&xc, (const Vec3*)&c));
}

// The height of a triangle's plane at a point, its corners taken by value.
static inline f32 HeightIn(const Vec3* pos, FieldVert a, FieldVert b, FieldVert c) {
    return PlaneHeight(pos, (const Vec3*)&a, (const Vec3*)&b, (const Vec3*)&c);
}

// A random point on the listed triangles, weighted by their area.
void fn_3_9CCC0(f32* pos, const FieldMesh* mesh, const TriList* list) {
    f32 r = fn_8001AA98(lbl_801ACAA4, 0.0f, list->mArea);
    const FieldTri* tri;
    u32 i;
    for (i = 0; i < list->mCount; i++) {
        tri = &mesh->mTris[list->mTris[i]];
        r -= tri->mArea;
        if (r <= 0.0f) {
            break;
        }
    }
    if (i >= list->mCount) {
        i = list->mCount - 1;
        tri = &mesh->mTris[list->mTris[i]];
    }
    Vec2 point;
    RandomIn(&point, mesh->mVerts[tri->mVerts[0]], mesh->mVerts[tri->mVerts[1]], mesh->mVerts[tri->mVerts[2]]);
    pos[0] = point.x;
    pos[2] = point.y;
    // The ground point as a Vec3 goes to an unnamed temporary: its slot sits
    // between the two calls' corner copies, where a named local would sit
    // above them all.
    pos[1] = HeightIn(fn_80008E84(&Vec3(), &point), mesh->mVerts[tri->mVerts[0]], mesh->mVerts[tri->mVerts[1]],
                      mesh->mVerts[tri->mVerts[2]]);
}

void fn_3_9CEE0(u32 size) {
    sMeshSize = size;
    sMeshSum = fn_3_9CF40();
}

void fn_3_9CF10() {
    if (sMesh) {
        fn_3_9CF40();
    }
}

// A checksum of the mesh's bytes.
u8 fn_3_9CF40() {
    u8 sum = 0;
    const u8* p = (const u8*)sMesh;
    for (u32 i = 0; i < sMeshSize; i++) {
        sum = ~(sum + *p++);
    }
    return sum;
}
}

f32 lbl_3_bss_5F55C; // the particles due
s8 lbl_3_bss_5F560;  // (it is set)
ParticleSettings lbl_3_bss_5F564;
FieldMesh* lbl_3_bss_5F588;
TCellArray<Particle> lbl_3_bss_5F598; // the particles
s8 lbl_3_bss_5F5B0;  // spawning
s8 lbl_3_bss_5F5B1;  // shown
u32 lbl_3_bss_5F5B4; // the mesh's size
u8 lbl_3_bss_5F5B8;  // its checksum

// A helper of the original's that nothing calls: compiled and dropped, it
// leaves its constants at the end of the file's .rodata (placeholder; its
// shape is a guess that reproduces them).
static f32 UnusedHalfLength(f32 x) {
    x *= 2.0;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        x = x * guess;
    }
    return x * 0.5f;
}
