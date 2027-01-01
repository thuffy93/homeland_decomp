// The zone map (alone/server/client SerLoader.cpp; Camera.h's CameraField):
// a zone's objects, the following camera, the ground mesh (cells of
// triangles on the x/z plane) and the walls, loaded from the zone's files
// by the LoadFile methods, and the ground and wall queries the creatures
// use. Names are placeholders.
// Every function is compiled in every module; the REL linker drops the
// unreferenced ones (so each module's .text has a different subset, but all
// share the same .rodata), as FieldLoadFromMemory in all three.
// Written the way the original evidently was (2026-12-23): the queries take
// const pointers and name the members each time (field->mWalls[i],
// w->mVerts[i0].x) instead of caching them in locals. MWCC hoists the loads
// itself, and only that gives its order, its registers and its indexed loads.
#include "types.h"
#include "game/common.h"
#include "game/Camera.h"
#include "game/Random.h"
#include "game/Angle.h"
extern "C" double sin(double x);
extern "C" double cos(double x);
#include "game/main/SerLoader.h"
#include "game/main/TFHFCurve.h"
#include "game/main/TFHSubstNode.h"

#define HANG() while (true) {}

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sZoneSizes[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};

bool InTriangleXZ(const Vec3* p, const Vec3* a, const Vec3* b, const Vec3* c);
f32 PlaneHeight(const Vec3* pos, const Vec3* a, const Vec3* b, const Vec3* c);

extern "C" {
void* GameHeapAlloc(int heap, u32 size); // heap alloc
TFHModelSubstance* CreateModuleInstance(u32 id, void* block, u32 size, int a); // loads a model
int AddToDrawList(TFHModelSubstance* model);
void DestroyInstance(TFHModelSubstance* model); // frees a model
void DestroyAnimGroup(void* anim);               // frees an animation
void UnloadModuleById(u32 key);
void FreeTexture2D(int texture);
void Vec2ToXZ(Vec3* out, const Vec2* in); // (x, 0, y) from a Vec2
}

// The following camera's model release (CameraFollow.cpp).
#if defined(MODULE_ALONE)
extern "C" void FreeFollowCamera(CameraFollow* f);
#define FollowFree FreeFollowCamera
#elif defined(MODULE_CLIENT)
extern "C" void FreeFollowCamera(CameraFollow* f);
#define FollowFree FreeFollowCamera
#else
extern "C" void FreeFollowCamera(CameraFollow* f);
#define FollowFree FreeFollowCamera
#endif

// Names the other units call these by.
#if defined(MODULE_ALONE)
#define FieldCellAttr FieldGroundAttr
#define FieldGround GetFieldGroundHeight
#elif defined(MODULE_CLIENT)
#define FieldCellAttr FieldGroundAttr
#define FieldGround GetFieldGroundHeight
#else
#define FieldCellAttr FieldGroundAttr
#define FieldGround GetFieldGroundHeight
#endif

#ifdef MODULE_CLIENT
#define FieldMark IsPointInRouteNode
extern "C" u8 FieldMark(CameraField* f, u16 node, Vec2* pos);
#define FieldSpotFree IsFieldSpotFree
#else
#define FieldSpotFree FieldSpotFree__FP11CameraFieldP4Vec3Psif
#endif
// These five take const pointers (and FieldSpotFree's count is an s8), but their
// symbols and the other files' declarations (all ours, not the original's) still
// say otherwise, so they are defined under the symbol names. IsBlocked is declared
// in CameraField.
#define RouteNextStep RouteNextStep__FP11CameraFieldUsPC4Vec2PC4Vec2P10RouteGatesP4Vec2
#define RouteLink RouteLink__FP11CameraFieldUsPUsPUs
#define RouteAreaRandomPoint RouteAreaRandomPoint__FP9RouteAreaP4Vec2
extern "C" {
u8 FieldSpotFree(const CameraField* field, const Vec3* pos, s16* cache, s8 count, f32 radius);
u16 RouteNextStep(const CameraField* f, u16 node, const Vec2* from, const Vec2* to, struct RouteGates* gates, Vec2* hit);
u8 RouteLink(const CameraField* f, u16 node, u16* to, u16* how);
u8 IsBlocked__11CameraFieldFPC4Vec2PC4Vec2(const CameraField* f, const Vec2* from, const Vec2* to);
void RouteAreaRandomPoint(const RouteArea* a, Vec2* out);
}

#if defined(MODULE_ALONE)
#define FieldHideObject HideFieldObject
#define FieldShowObject ShowFieldObject
#elif defined(MODULE_CLIENT)
#define FieldHideObject HideFieldObject
#define FieldShowObject ShowFieldObject
#else
#define FieldHideObject HideFieldObject
#define FieldShowObject ShowFieldObject
#endif

#if defined(MODULE_ALONE)
#define RouteNodeAt FindRouteNodeAt
#elif defined(MODULE_CLIENT)
#define RouteNodeAt FindRouteNodeAt
#endif
extern "C" u16 RouteNodeAt(CameraField* f, const Vec2* pos);

#if defined(MODULE_ALONE)
#define RouteWalk CollectRouteGates
#define RouteFirstGate FindFirstRouteGate
#define RouteNextGate FindNextRouteGate
#elif defined(MODULE_CLIENT)
#define RouteWalk CollectRouteGates
#define RouteFirstGate FindFirstRouteGate
#define RouteNextGate FindNextRouteGate
#else
#define RouteWalk CollectRouteGates
#define RouteFirstGate FindFirstRouteGate
#define RouteNextGate FindNextRouteGate
#endif
struct RouteGates;

extern "C" {
void RouteWalk(const CameraField* f, const Vec2* pos, s8 dir, RouteGates* gates, f32 radius, f32 speed);
u16 RouteFirstGate(const CameraField* f, const Vec2* from, const Vec2* to, s8 dir, f32* t, RouteGates* gates, f32 radius,
                   f32 speed);
u16 RouteNextGate(const CameraField* f, u16 node, const Vec2* from, const Vec2* to, s8 dir, f32* t, RouteGates* gates,
                  f32 radius, f32 speed);
void FieldHideObject(CameraField* f, u16 i);
void FieldShowObject(CameraField* f, u16 i, u8 setTime, int time);
u8 FieldCellAttr(CameraField* field, const Vec2* pos, s16* cache);
f32 FieldGround(const CameraField* field, const Vec3* pos, s16* cache, int* cell);
}

CameraField::CameraField() {
    mLoaded = 0;
    mCellCount = 0;
    mVerts = 0;
    mCells = 0;
    mEdges = 0;
    mMeshSize = 0;
    mHead.mObjectCount = 0;
    mObjects = 0;
    CF_M10C = 0;
    CF_MODELS[0] = 0;
    CF_MODELS[1] = 0;
    CF_MODELS[2] = 0;
    CF_MODELS[3] = 0;
    mWallInfo.mWallCount = 0;
    mWallInfo.mWallSize = 0;
    mWalls = 0;
    mRoute.mPointCount = 0;
    mRoute.mMarkerCount = 0;
    mRoute.mAreaCount = 0;
    mRoute.mSpotCount = 0;
    mRoute.mLinkCount = 0;
    mRoute.mPoints = 0;
    mRoute.mMarkers = 0;
    mRoute.mAreas = 0;
    mRoute.mSpots = 0;
    mRoute.mLinks = 0;
    mRoute.mLinkOf = 0;
    mRoute.mNodes = 0;
    mRoute.mRouteSize = 0;
}

CameraField::~CameraField() {
}

// Names the other units call these by.
#if defined(MODULE_ALONE)
#define FieldSetSkyColor0 SetFieldSkyColor0
#define FieldSetSkyColor1 SetFieldSkyColor1
#define FieldSetSkyColor2 SetFieldSkyColor2
#define FieldSetSkyColor3 SetFieldSkyColor3
#define FieldSkyColor0 GetFieldSkyColor0
#define FieldSkyColor1 GetFieldSkyColor1
#define FieldSkyColor2 GetFieldSkyColor2
#define FieldSkyColor3 GetFieldSkyColor3
#define FollowSetup PlaceFieldSun
#define FollowSetup2 PlaceFieldMoon
#elif defined(MODULE_CLIENT)
#define FieldSetSkyColor0 SetFieldSkyColor0
#define FieldSetSkyColor1 SetFieldSkyColor1
#define FieldSetSkyColor2 SetFieldSkyColor2
#define FieldSetSkyColor3 SetFieldSkyColor3
#define FieldSkyColor0 GetFieldSkyColor0
#define FieldSkyColor1 GetFieldSkyColor1
#define FieldSkyColor2 GetFieldSkyColor2
#define FieldSkyColor3 GetFieldSkyColor3
#define FollowSetup PlaceFieldSun
#define FollowSetup2 PlaceFieldMoon
#endif
struct SkyColor;
extern "C" {
void FieldSetSkyColor0(CameraField* f, const SkyColor* c);
void FieldSetSkyColor1(CameraField* f, const SkyColor* c);
void FieldSetSkyColor2(CameraField* f, const SkyColor* c);
void FieldSetSkyColor3(CameraField* f, const SkyColor* c);
SkyColor* FieldSkyColor0(CameraField* f);
SkyColor* FieldSkyColor1(CameraField* f);
SkyColor* FieldSkyColor2(CameraField* f);
SkyColor* FieldSkyColor3(CameraField* f);
void FollowSetup(CameraField* f, f32 hour);
void FollowSetup2(CameraField* f);
}

// Loads the sky models (alone and client).
void FieldLoadSky(CameraField* f);

static inline u8* NodeOf(TFHModelSubstance* m, u32 i) {
    return (u8*)m->GetNode(i);
}

void FieldLoadSky(CameraField* f) {
    f->CF_MODELS[0] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (f->CF_MODELS[0] == 0) {
        HANG();
    }
    AddToDrawList(f->CF_MODELS[0]);
    FollowSetup(f, 0.0f);
    f->CF_MODELS[1] = CreateModuleInstance(0x70000006, 0, 0, 5);
    if (f->CF_MODELS[1] == 0) {
        HANG();
    }
    AddToDrawList(f->CF_MODELS[1]);
    NodeOf(f->CF_MODELS[0], 2)[0x10] = 1;
    NodeOf(f->CF_MODELS[1], 1)[0x10] = 1;
    f->CF_MODELS[2] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (f->CF_MODELS[2] == 0) {
        HANG();
    }
    AddToDrawList(f->CF_MODELS[2]);
    FollowSetup2(f);
    f->CF_MODELS[3] = CreateModuleInstance(0x70000006, 0, 0, 5);
    if (f->CF_MODELS[3] == 0) {
        HANG();
    }
    AddToDrawList(f->CF_MODELS[3]);
    NodeOf(f->CF_MODELS[2], 2)[0x10] = 2;
    NodeOf(f->CF_MODELS[3], 1)[0x10] = 2;
}

void FieldFreeTextures() {
    FreeTexture2D(0xE);
    FreeTexture2D(0xF);
}

void CameraField::Release() {
    mLoaded = 0;
    if (mVertCount != 0) {
        for (u32 i = 0; i < mCellCount; i++) {
            if (mCells != 0) {
                FieldCell* c = &mCells[i];
                if (c->mTriCount != 0) {
                    GameHeapFree(c->mTris);
                    mCells[i].mTris = 0;
                    GameHeapFree(mCells[i].mAttrs);
                    mCells[i].mAttrs = 0;
                    mCells[i].mTriCount = 0;
                }
            }
        }
        mCellCount = 0;
        if (mEdges != 0) {
            GameHeapFree(mEdges);
        }
        mEdges = 0;
        if (mCells != 0) {
            GameHeapFree(mCells);
            mCells = 0;
        }
        if (mVerts != 0) {
            GameHeapFree(mVerts);
            mVerts = 0;
        }
    }
    mVertCount = 0;
    if (mObjects != 0) {
        for (u32 i = 0; i < mHead.mObjectCount; i++) {
            if (mObjects[i].mModel != 0) {
                DestroyInstance(mObjects[i].mModel);
                mObjects[i].mModel = 0;
            }
            if (mObjects[i].mAnim != 0) {
                DestroyAnimGroup(mObjects[i].mAnim);
                mObjects[i].mAnim = 0;
            }
        }
        for (u32 i = 0; i < mHead.mObjectCount; i++) {
            if (mObjects[i].mModelId != 0xFFFFFFFF) {
                UnloadModuleById(mObjects[i].mModelId);
            }
            if (mObjects[i].mAnimId != 0xFFFFFFFF) {
                UnloadModuleById(mObjects[i].mAnimId);
            }
        }
        GameHeapFree(mObjects);
        mObjects = 0;
    }
    mHead.mObjectCount = 0;
    if (CF_MODELS[0] != 0) {
        DestroyInstance(CF_MODELS[0]);
        CF_MODELS[0] = 0;
    }
    if (CF_MODELS[1] != 0) {
        DestroyInstance(CF_MODELS[1]);
        CF_MODELS[1] = 0;
    }
    if (CF_MODELS[2] != 0) {
        DestroyInstance(CF_MODELS[2]);
        CF_MODELS[2] = 0;
    }
    if (CF_MODELS[3] != 0) {
        DestroyInstance(CF_MODELS[3]);
        CF_MODELS[3] = 0;
    }
    CF_MODELS[0] = 0;
    CF_MODELS[1] = 0;
    CF_MODELS[2] = 0;
    CF_MODELS[3] = 0;
    FollowFree(&mHead.mFollow);
    if (mWalls != 0) {
        for (u32 i = 0; i < mWallInfo.mWallCount; i++) {
            GameHeapFree(mWalls[i].mVerts);
            mWalls[i].mVerts = 0;
            GameHeapFree(mWalls[i].mTris);
            mWalls[i].mTris = 0;
        }
        mWallInfo.mWallCount = 0;
        GameHeapFree(mWalls);
        mWalls = 0;
    }
    if (mRoute.mPointCount != 0) {
        GameHeapFree(mRoute.mPoints);
        mRoute.mPoints = 0;
        mRoute.mPointCount = 0;
    }
    if (mRoute.mMarkerCount != 0) {
        GameHeapFree(mRoute.mMarkers);
        mRoute.mMarkers = 0;
        mRoute.mMarkerCount = 0;
    }
    if (mRoute.mAreaCount != 0) {
        for (int i = 0; i < mRoute.mAreaCount; i++) {
            GameHeapFree(mRoute.mAreas[i].mVerts);
            mRoute.mAreas[i].mVerts = 0;
            GameHeapFree(mRoute.mAreas[i].mTris);
            mRoute.mAreas[i].mTris = 0;
        }
        GameHeapFree(mRoute.mAreas);
        mRoute.mAreas = 0;
        mRoute.mAreaCount = 0;
    }
    if (mRoute.mSpotCount != 0) {
        GameHeapFree(mRoute.mSpots);
        mRoute.mSpots = 0;
        mRoute.mSpotCount = 0;
    }
    if (mRoute.mLinkCount != 0) {
        GameHeapFree(mRoute.mLinks);
        GameHeapFree(mRoute.mLinkOf);
        mRoute.mLinks = 0;
        mRoute.mLinkOf = 0;
        mRoute.mLinkCount = 0;
    }
    if (mRoute.mNodes != 0) {
        GameHeapFree(mRoute.mNodes);
        mRoute.mNodes = 0;
    }
}

// Moves a triangle to the front of a four-entry cache of the last hits.
void FieldCachePush(s16 tri, s16* cache) {
    for (int i = 1; i < 4; i++) {
        if (tri == cache[i]) {
            cache[i] = cache[0];
            cache[0] = tri;
            return;
        }
    }
    for (int i = 1; i < 4; i++) {
        cache[i - 1] = cache[i];
    }
    cache[0] = tri;
}

// Unreferenced (as in the original's .rodata).
static const f32 sUnkZero[3] = {0.0f, 0.0f, 0.0f};
// The direction ring's scale and step.
static const f32 sDirScale[1] = {2.0f};
static const f32 sDirStep[1] = {0.0625f};

static inline f32 DirComp(int d) {
    f32 v = sDirScale[0] * sDirStep[0];
    v *= (f32)(d - 16);
    if (v < 0.0f) {
        v = -v;
    }
    v -= 1.0f;
    return v;
}

// A direction's (0..31) unit offsets.
void FieldDirOffset(s16 dir, f32* x, f32* z) {
    int dx = dir;
    if (dx > 0x20) {
        HANG();
    }
    *x = DirComp(dx);
    int dz = dx + 0x18;
    if (dz >= 0x20) {
        dz -= 0x20;
    }
    *z = DirComp(dz);
}

// sqrtf's constants (unreferenced here).
static const f64 sSqrtConsts[2] = {0.5, 3.0};

u8 FieldTriAttr(const u8* attrs, s16 tri);

static inline f32 MinOf(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 MaxOf(f32 a, f32 b) {
    return a > b ? a : b;
}

// Whether a circle (pos, radius; tested at count points around it: 1-4, or
// 32) stands on walkable ground clear of the walls.
u8 FieldSpotFree(const CameraField* field, const Vec3* pos, s16* cache, s8 count, f32 radius) {
    f32 dx, dz;
    int cell;
    Vec3 v[3];
    Vec3 pts[32];
    if (count > 0x20) {
        HANG();
    }
    pts[0] = *pos;
    pts[0].x += radius;
    pts[1] = *pos;
    pts[1].z += radius;
    pts[2] = *pos;
    pts[2].x -= radius;
    pts[3] = *pos;
    pts[3].z -= radius;
    if (count == 0x20) {
        for (int i = 0; i < count; i++) {
            FieldDirOffset(i, &dx, &dz);
            pts[i] = *pos;
            pts[i].x += dx * radius;
            pts[i].z += dz * radius;
        }
    }
    cell = 0;
    FieldGround(field, pos, cache, &cell);
    if (cache[0] == -1) {
        return 0;
    }
    if (FieldTriAttr(field->mCells[cell].mAttrs, cache[0]) == 0x10) {
        return 0;
    }
    if (radius != 0.0f) {
        for (int i = 0; i < count; i++) {
            FieldGround(field, &pts[i], cache, &cell);
            if (cache[0] == -1) {
                return 0;
            }
            if (FieldTriAttr(field->mCells[cell].mAttrs, cache[0]) == 0x10) {
                return 0;
            }
        }
    }
    if (field->mWalls == 0) {
        return 1;
    }
    int t;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    minZ = pos->z - radius;
    minX = pos->x - radius;
    maxZ = pos->z + radius;
    maxX = pos->x + radius;
    for (u32 i = 0; i < field->mWallInfo.mWallCount; i++) {
        FieldWall* w = &field->mWalls[i];
        if (!field->GetObject(w->mObject)->HasWalls()) {
            continue;
        }
        if (maxZ < w->mMinZ || minZ > w->mMaxZ || maxX < w->mMinX || minX > w->mMaxX) {
            continue;
        }
        v[0].y = 0.0f;
        v[1].y = 0.0f;
        v[2].y = 0.0f;
        for (t = 0; t < w->mTriCount; t++) {
            int i0 = w->mTris[t * 3];
            int i1 = w->mTris[t * 3 + 1];
            int i2 = w->mTris[t * 3 + 2];
            v[0].x = w->mVerts[i0].x;
            v[0].z = w->mVerts[i0].y;
            v[1].x = w->mVerts[i1].x;
            v[1].z = w->mVerts[i1].y;
            v[2].x = w->mVerts[i2].x;
            v[2].z = w->mVerts[i2].y;
            f32 triMinZ = MinOf(v[0].z, v[1].z);
            if (maxZ < MinOf(triMinZ, v[2].z)) {
                continue;
            }
            f32 triMaxZ = MaxOf(v[0].z, v[1].z);
            if (minZ > MaxOf(triMaxZ, v[2].z)) {
                continue;
            }
            f32 triMinX = MinOf(v[0].x, v[1].x);
            if (maxX < MinOf(triMinX, v[2].x)) {
                continue;
            }
            f32 triMaxX = MaxOf(v[0].x, v[1].x);
            if (minX > MaxOf(triMaxX, v[2].x)) {
                continue;
            }
            if (InTriangleXZ(pos, &v[0], &v[1], &v[2])) {
                return 0;
            }
            for (int j = 0; j < count; j++) {
                if (InTriangleXZ(&pts[j], &v[0], &v[1], &v[2])) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

// Whether a point is in any of a mesh's triangles (x/z plane).
u8 FieldInTriangles(const Vec2* p, u16 count, u16 vertCount, const Vec2* verts, const u16* tris) {
    Vec3 pt(p->x, 0.0f, p->y);
    Vec3 v[3];
    v[0].y = 0.0f;
    v[1].y = 0.0f;
    v[2].y = 0.0f;
    for (int i = 0; i < count; i++) {
        int i0 = tris[i * 3];
        int i1 = tris[i * 3 + 1];
        int i2 = tris[i * 3 + 2];
        v[0].x = verts[i0].x;
        v[0].z = verts[i0].y;
        v[1].x = verts[i1].x;
        v[1].z = verts[i1].y;
        v[2].x = verts[i2].x;
        v[2].z = verts[i2].y;
        if (InTriangleXZ(&pt, &v[0], &v[1], &v[2])) {
            return 1;
        }
    }
    return 0;
}

f32 FindGround(const Vec3* pos, u16 count, const Vec3* verts, const u16* tris, s16* cache);

// The ground attribute under a point (0x11: no ground).
u8 FieldCellAttr(CameraField* field, const Vec2* pos, s16* cache) {
    Vec3 p;
    Vec2ToXZ(&p, pos);
    int cell = 0;
    FieldGround(field, &p, cache, &cell);
    if (cache[0] == -1) {
        return 0x11;
    }
    return FieldTriAttr(field->mCells[cell].mAttrs, cache[0]);
}

// The ground height under a point; cache[0] is the triangle (-1: none).
f32 FieldGround(const CameraField* field, const Vec3* pos, s16* cache, int* cell) {
    FieldCell* cells = field->mCells;
    f32 x = pos->x;
    u32 n = field->mCellCount;
    u32 i;
    for (i = 0; i < n; i++) {
        FieldCell* c = &cells[i];
        if (x >= c->mMinX && x <= c->mMaxX && pos->z >= c->mMinZ && pos->z <= c->mMaxZ) {
            *cell = i;
            f32 y = FindGround(pos, c->mTriCount, field->mVerts, c->mTris, cache);
            if (cache[0] != -1) {
                return y;
            }
        }
    }
    if (i == n) {
        FieldCachePush(-1, cache);
    }
    return 0.0f;
}

f32 CameraField::GroundY(const Vec3* pos, f32 fallback) {
    s16 cache[4];
    for (int i = 0; i < 4; i++) {
        cache[i] = -1;
    }
    int cell = 0;
    f32 y = FieldGround(this, pos, cache, &cell);
    if (cache[0] == -1) {
        return fallback;
    }
    return y;
}

bool CameraField::HasGround(const Vec3* pos) {
    s16 cache[4];
    for (int i = 0; i < 4; i++) {
        cache[i] = -1;
    }
    int cell = 0;
    f32 y = FieldGround(this, pos, cache, &cell);
    if (cache[0] != -1) {
        ((Vec3*)pos)->y = y;
    }
    return cache[0] != -1;
}

// The height of the triangle under a point: the cached ones first.
// Corner k (0..2) of a triangle.
static inline const Vec3* VertexOf(const Vec3* verts, const u16* tris, int tri, int k) {
    return &verts[tris[tri * 3 + k]];
}

f32 FindGround(const Vec3* pos, u16 count, const Vec3* verts, const u16* tris, s16* cache) {
    for (int i = 0; i < 4; i++) {
        if (cache[i] >= 0 && cache[i] < count) {
            int t = cache[i];
            const Vec3* a = VertexOf(verts, tris, t, 0);
            const Vec3* b = VertexOf(verts, tris, t, 1);
            const Vec3* c = VertexOf(verts, tris, t, 2);
            if (InTriangleXZ(pos, a, b, c)) {
                FieldCachePush(t, cache);
                if (a->y == b->y && b->y == c->y) {
                    return a->y;
                }
                return PlaneHeight(pos, a, b, c);
            }
        }
    }
    for (int i = 0; i < count; i++) {
        const Vec3* a = VertexOf(verts, tris, i, 0);
        const Vec3* b = VertexOf(verts, tris, i, 1);
        const Vec3* c = VertexOf(verts, tris, i, 2);
        if (InTriangleXZ(pos, a, b, c)) {
            FieldCachePush(i, cache);
            if (a->y == b->y && b->y == c->y) {
                return a->y;
            }
            return PlaneHeight(pos, a, b, c);
        }
    }
    FieldCachePush(-1, cache);
    return 0.0f;
}

u8 FieldTriAttr(const u8* attrs, s16 tri) {
    if (tri < 0) {
        return 0x11;
    }
    return attrs[tri];
}

// Loads one of the zone's files from a block in memory. Unused (the REL
// linker drops it); it is where SerLoader's vtable and weak destructor come
// from.
#ifndef LINK_ALL // dead code: the original's linker drops it, and its vtable comes from nowhere
class FieldMemLoader : public SerLoader {
public:
    FieldMemLoader(void* data, u32 size) : SerLoader(0) {
        mData = (u8*)data;
        mSize = size;
    }
    virtual ~FieldMemLoader();
    virtual void Read(void* dst, u32 size);
    virtual bool IsEnd();
    virtual u32 Tell();
    virtual void Seek(int offset, int whence);

    u8* mData;
    u32 mSize;
};

void FieldLoadFromMemory(CameraField* f, int file, void* data, u32 size, int heap) {
    FieldMemLoader loader(data, size);
    switch (file) {
    case 3:
        f->LoadFile3(&loader, heap);
        break;
    case 4:
        f->LoadFile4(&loader, heap);
        break;
    case 5:
        f->LoadFile5(&loader, heap);
        break;
    case 6:
        f->LoadFile6(&loader, heap);
        break;
    }
}
#endif

static const u32 sObjNoWalls[1] = {0x10};
static const u32 sObjUnkMask[1] = {0xFFFFFFFF};
static const u32 sObjDrawn[1] = {0x80000000};


// The objects (file 3; the host's copy reads no models).
void CameraField::LoadFile3(SerLoader* loader, int heap) {
    if (loader == 0) {
        return;
    }
    loader->Read(&mHead.mObjectCount, 4);
    mObjects = (FieldObject*)GameHeapAlloc(heap, mHead.mObjectCount * sizeof(FieldObject));
    for (u32 i = 0; i < mHead.mObjectCount; i++) {
        FieldObject* o = &mObjects[i];
        o->mModel = 0;
        o->mAnim = 0;
        o->mModelId = 0xFFFFFFFF;
        o->mAnimId = 0xFFFFFFFF;
        o->mFlags = 0;
        u32 model, anim, time;
        loader->Read(&model, 4);
        loader->Read(&anim, 4);
        loader->Read(&time, 4);
        loader->Read(&o->mPos, 0xC);
        loader->Read(&o->mRot, 0xC);
        loader->Read(&o->mScale, 0xC);
        u32 layer, flags;
        loader->Read(&layer, 4);
        loader->Read(&flags, 4);
        o->mFlags = flags;
    }
    if (mObjects == 0) {
        HANG();
    }
    for (u16 i = 0; i < mHead.mObjectCount; i++) {
        FieldObject* objs = mObjects;
        if (objs == 0) {
            HANG_CF();
        }
        if (i >= mHead.mObjectCount) {
            HANG_CF();
        }
        u32& flags = objs[i].mFlags;
        if (flags & 4) {
            flags |= sObjNoWalls[0];
        } else {
            flags &= ~0x10;
        }
    }
}

// A loaded resource (FindModule): its data and the data's size.
struct ResData {
    u8 unk0[0x10];
    u32 mSize;
};
struct ResEntry {
    ResData* mData;
};

// An object's animation (CreateAnimGroup).
struct FieldAnim {
    u8 unk0[4];
    TFHSubstNodeAnimation* mNode;
    u8 unk8[0x54];
    u32 mSize;
};

extern "C" {
ResEntry* FindModule(u32 id);
TFHSubstNode* FindSubstanceNode(TFHModelSubstance* m, int type);
void SetSubstanceEnvMap(TFHModelSubstance* m, int a);
FieldAnim* CreateAnimGroup(u32 id, void* buffer, u32 size, int align);
void StartAnimGroup(FieldAnim* anim);
void ModelGroupBind(FieldAnim* anim, TFHModelSubstance* model);
void StopAnimGroup(FieldAnim* anim);
f32 RandomRangeFrac(Random* r, int lo, int hi);
}

// The models drawn (TFHModelSubstance.cpp's list).
template <class T, int N>
struct TFHModelList {
    struct Node {
        Node* mNext;
        u8 mUsed;
        T mValue;
    };
    struct Iterator {
        Iterator() : mList(0), mNode(0) {}
        Iterator(TFHModelList* list, Node* node) : mList(list), mNode(node) {}
        T& operator*() {
            if (!mNode) {
                while (true) {
                }
            }
            return mNode->mValue;
        }
        void operator++() {
            if (mNode) {
                mNode = mNode->mNext;
            }
        }
        bool IsEnd() const { return mNode == 0; }

        TFHModelList* mList;
        Node* mNode;
    };

    Iterator Begin() { return Iterator(this, mHead); }
    Iterator Find(const T& value) {
        for (Iterator it = Begin(); !it.IsEnd(); ++it) {
            if (*it == value) {
                return it;
            }
        }
        return Iterator();
    }
    bool Erase(Iterator it) {
        if (!it.mList) {
            return false;
        }
        Node** p = &mHead;
        while (*p) {
            if (*p == it.mNode) {
                *p = it.mNode->mNext;
                if (it.mNode) {
                    it.mNode->mUsed = 0;
                    it.mNode->mNext = 0;
                }
                return true;
            }
            p = &(*p)->mNext;
        }
        return false;
    }
    bool Remove(const T& value) { return Erase(Find(value)); }

    Node* mHead;
    Node mNodes[N];
};
extern TFHModelList<TFHModelSubstance*, 1> gDrawnModels;

static inline u32 ResSize(u32 id) {
    ResEntry* e = FindModule(id);
    ResData* d = e != 0 ? e->mData : 0;
    return d->mSize;
}

static inline ResData* ResOf(u32 id) {
    ResEntry* e = FindModule(id);
    return e != 0 ? e->mData : 0;
}

static inline TFHSubstNodeTransform* RootOf(TFHModelSubstance* m) {
    return m->mNodes != 0 ? (TFHSubstNodeTransform*)m->mNodes[0] : 0;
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

// The objects with their models and animations (file 3 for the client).
void CameraField::LoadObjects(SerLoader* loader, int heap) {
    if (loader == 0) {
        return;
    }
    loader->Read(&mHead.mObjectCount, 4);
    mObjects = (FieldObject*)GameHeapAlloc(heap, mHead.mObjectCount * sizeof(FieldObject));
    u32 total = 0;
    CF_M10C = 0;
    for (u32 i = 0; i < mHead.mObjectCount; i++) {
        FieldObject* o = &mObjects[i];
        o->mModel = 0;
        o->mAnim = 0;
        o->mFlags = 0;
        u32 model, anim;
        f32 time;
        loader->Read(&model, 4);
        loader->Read(&anim, 4);
        loader->Read(&time, 4);
        loader->Read(&o->mPos, 0xC);
        loader->Read(&o->mRot, 0xC);
        loader->Read(&o->mScale, 0xC);
        u32 layer, flags;
        loader->Read(&layer, 4);
        loader->Read(&flags, 4);
        if (flags & 4) {
            flags |= sObjDrawn[0];
        }
        o->mFlags = flags;
        o->mAnimTime = time;
        if (model == 0xFFFFFFFF) {
            HANG();
        }
        o->mModelId = model;
        o->mAnimId = anim;
        o->mModel = CreateModuleInstance(model, 0, 0, 5);
        u8 animated = 0;
        if (o->mModel != 0 && FindSubstanceNode(o->mModel, 2) != 0) {
            animated = 1;
        }
        bool newModel = o->mModel != 0;
        bool newAnim = !(anim == 0xFFFFFFFF);
        for (u32 j = 0; j < i; j++) {
            FieldObject* p = &mObjects[j];
            if (model == p->mModelId) {
                newModel = 0;
            }
            if (anim == p->mAnimId) {
                newAnim = 0;
            }
        }
        if (newModel) {
            total += ResSize(model);
        }
        if (newAnim && ResOf(anim) != 0) {
            total += ResSize(anim);
        }
        if (o->mModel == 0 || AddToDrawList(o->mModel) < 0) {
            continue;
        }
        total += *(u32*)((u8*)o->mModel + 0x10);
        *(Vec3*)&RootOf(o->mModel)->mPos = Vec3(o->mPos.x, o->mPos.y, o->mPos.z);
        Vec3 rot(o->mRot.x, o->mRot.y, o->mRot.z);
        TFHSubstNodeTransform* root = RootOf(o->mModel);
        *(Vec3*)&root->mRot = rot;
        root->mRot.x = WrapAngle(root->mRot.x);
        root->mRot.y = WrapAngle(root->mRot.y);
        root->mRot.z = WrapAngle(root->mRot.z);
        *(Vec3*)&RootOf(o->mModel)->mScale = Vec3(o->mScale.x, o->mScale.y, o->mScale.z);
        o->mModel->mLightMask = 2;
        if (flags & 2) {
            SetSubstanceEnvMap(o->mModel, 1);
        } else {
            SetSubstanceEnvMap(o->mModel, 0);
        }
        layer -= 1000;
        RootOf(o->mModel)->SetLayer(layer);
        if (anim != 0xFFFFFFFF) {
            o->mAnim = CreateAnimGroup(anim, 0, 0, 5);
            FieldAnim* a = (FieldAnim*)o->mAnim;
            if (a != 0) {
                if (newAnim) {
                    total += a->mSize;
                }
                StartAnimGroup(a);
                ModelGroupBind((FieldAnim*)o->mAnim, o->mModel);
                if (animated) {
                    ((FieldAnim*)o->mAnim)->mNode->mLoop = 0;
                } else {
                    ((FieldAnim*)o->mAnim)->mNode->mLoop = 1;
                }
                if (flags & 1) {
                    f32 t = RandomRangeFrac(&gRandom, 0, (int)(1000.0f * *(f32*)((u8*)((FieldAnim*)o->mAnim)->mNode->mNode + 0x14))) / 1000.0f;
                    TFHSubstNodeAnimation* n = ((FieldAnim*)o->mAnim)->mNode;
                    n->mTime = t;
                    n->WrapTime();
                } else {
                    TFHSubstNodeAnimation* n = ((FieldAnim*)o->mAnim)->mNode;
                    n->mTime = time;
                    n->WrapTime();
                }
            }
        }
        if (flags & 4) {
            if (o->mModel != 0) {
                gDrawnModels.Remove(o->mModel);
            }
            if (o->mAnim != 0) {
                StopAnimGroup((FieldAnim*)o->mAnim);
            }
        }
    }
    CF_M10C = total;
    if (mObjects == 0) {
        HANG();
    }
    for (u16 i = 0; i < mHead.mObjectCount; i++) {
        FieldObject* objs = mObjects;
        if (objs == 0) {
            HANG();
        }
        if (i >= mHead.mObjectCount) {
            HANG();
        }
        u32& flags = objs[i].mFlags;
        if (flags & 4) {
            flags |= sObjNoWalls[0];
        } else {
            flags &= ~0x10;
        }
    }
}

// The following camera's model list (CameraFollow.cpp).
#if defined(MODULE_ALONE)
#define FollowAdd UseModelCamera
#define FollowRemove StopModelCamera
#elif defined(MODULE_CLIENT)
#define FollowAdd UseModelCamera
#define FollowRemove StopModelCamera
#else
#define FollowAdd UseModelCamera
#define FollowRemove StopModelCamera
#endif
extern "C" {
void FollowAdd(CameraFollow* f, TFHModelSubstance* model);
void FollowRemove(CameraFollow* f, TFHModelSubstance* model);
}

extern s32 gNotFirstPlay; // 0: the first-play adventure, 1: every other scene

static inline u32 RouteNodeCount(const CameraField* f) {
    return f->mRoute.mPointCount + f->mRoute.mMarkerCount + f->mRoute.mAreaCount + f->mRoute.mSpotCount;
}

// The same total narrowed to u16 (the route walkers).
static inline u16 RouteNodeCount16(const CameraField* f) {
    return f->mRoute.mPointCount + f->mRoute.mMarkerCount + f->mRoute.mAreaCount + f->mRoute.mSpotCount;
}

// The route data (file 6). The file has three variants of each part (both
// modes, one player, two players); those of the other mode are skipped.
void CameraField::LoadFile6(SerLoader* loader, int heap) {
    if (loader == 0) {
        return;
    }
    u8 buf[0x200];
    u16 counts[4][3];
    RouteMarker skip;
    u16 linkCounts[3];
    s8 maskOne[3] = {1, 1, 0};
    s8 maskTwo[3] = {1, 0, 1};
    f32 skipF;
    u16 triCount, vertCount;
    u16 skip0, skip1, skip2;
    s8* mask = maskTwo;
    if (gNotFirstPlay == 0) {
        mask = maskOne;
    }
    u32 total = 0x2C;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            loader->Read(&counts[i][j], 2);
        }
    }
    u16* totals[4] = {&mRoute.mPointCount, &mRoute.mMarkerCount, &mRoute.mAreaCount, &mRoute.mSpotCount};
    for (int i = 0; i < 4; i++) {
        *totals[i] = 0;
        for (int j = 0; j < 3; j++) {
            if (mask[j]) {
                *totals[i] += counts[i][j];
            }
        }
    }
    mRoute.mNodes = 0;
    u32 size;
    u16 n = RouteNodeCount(this);
    if (n != 0) {
        size = n * sizeof(RouteNode);
        mRoute.mNodes = (RouteNode*)GameHeapAlloc(heap, size);
        total += size;
        for (int i = 0; i < n; i++) {
            mRoute.mNodes[i].mUsed = 0;
        }
    }
    mRoute.mPoints = 0;
    if (mRoute.mPointCount != 0) {
        u32 size = (u16)(mRoute.mPointCount * sizeof(Vec2));
        mRoute.mPoints = (Vec2*)GameHeapAlloc(heap, size);
        total += size;
        if (mRoute.mPoints == 0) {
            HANG();
        }
    }
    int k = 0;
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < counts[0][j]; i++) {
            if (mask[j]) {
                loader->Read(&mRoute.mPoints[k].x, 4);
                loader->Read(&mRoute.mPoints[k].y, 4);
                k++;
            } else {
                loader->Read(&skipF, 4);
                loader->Read(&skipF, 4);
            }
        }
    }
    if (k != mRoute.mPointCount) {
        HANG();
    }
    mRoute.mMarkers = 0;
    if (mRoute.mMarkerCount != 0) {
        u32 size = (u16)(mRoute.mMarkerCount * sizeof(RouteMarker));
        mRoute.mMarkers = (RouteMarker*)GameHeapAlloc(heap, size);
        total += size;
        if (mRoute.mMarkers == 0) {
            HANG();
        }
    }
    k = 0;
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < counts[1][j]; i++) {
            if (mask[j]) {
                loader->Read(&mRoute.mMarkers[k].mFromX, 4);
                loader->Read(&mRoute.mMarkers[k].mFromY, 4);
                loader->Read(&mRoute.mMarkers[k].mToX, 4);
                loader->Read(&mRoute.mMarkers[k].mToY, 4);
                loader->Read(&mRoute.mMarkers[k].mTwoWay, 1);
                k++;
            } else {
                loader->Read(&skip.mFromX, 4);
                loader->Read(&skip.mFromY, 4);
                loader->Read(&skip.mToX, 4);
                loader->Read(&skip.mToY, 4);
                loader->Read(&skip.mTwoWay, 1);
            }
        }
    }
    if (k != mRoute.mMarkerCount) {
        HANG();
    }
    mRoute.mAreas = 0;
    if (mRoute.mAreaCount != 0) {
        u32 size = (u16)(mRoute.mAreaCount * sizeof(RouteArea));
        mRoute.mAreas = (RouteArea*)GameHeapAlloc(heap, size);
        total += size;
        if (mRoute.mAreas == 0) {
            HANG();
        }
    }
    k = 0;
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < counts[2][j]; i++) {
            loader->Read(&vertCount, 2);
            loader->Read(&triCount, 2);
            if (mask[j]) {
                mRoute.mAreas[k].mVertCount = vertCount;
                mRoute.mAreas[k].mTriCount = triCount;
                u16 vertSize = vertCount * sizeof(Vec2);
                mRoute.mAreas[k].mVerts = (Vec2*)GameHeapAlloc(heap, vertSize);
                total += vertSize;
                if (mRoute.mAreas[k].mVerts == 0) {
                    HANG();
                }
                loader->Read(mRoute.mAreas[k].mVerts, vertSize);
                u16 triSize = triCount * 6;
                mRoute.mAreas[k].mTris = (u16*)GameHeapAlloc(heap, triSize);
                total += triSize;
                if (mRoute.mAreas[k].mTris == 0) {
                    HANG();
                }
                loader->Read(mRoute.mAreas[k].mTris, triSize);
                k++;
            } else {
                u16 len = vertCount * sizeof(Vec2);
                if (len >= sizeof(buf)) {
                    HANG();
                }
                loader->Read(buf, len);
                len = triCount * 6;
                if (len >= sizeof(buf)) {
                    HANG();
                }
                loader->Read(buf, len);
            }
        }
    }
    if (k != mRoute.mAreaCount) {
        HANG();
    }
    mRoute.mSpots = 0;
    if (mRoute.mSpotCount != 0) {
        u32 size = (u16)(mRoute.mSpotCount * sizeof(Vec3));
        mRoute.mSpots = (Vec3*)GameHeapAlloc(heap, size);
        total += size;
        if (mRoute.mSpots == 0) {
            HANG();
        }
    }
    k = 0;
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < counts[3][j]; i++) {
            if (mask[j]) {
                loader->Read(&mRoute.mSpots[k], 0xC);
                k++;
            } else {
                loader->Read(buf, 0xC);
            }
        }
    }
    if (k != mRoute.mSpotCount) {
        HANG();
    }
    mRoute.mLinkCount = 0;
    for (int j = 0; j < 3; j++) {
        loader->Read(&linkCounts[j], 2);
        if (mask[j]) {
            mRoute.mLinkCount += linkCounts[j];
        }
    }
    if (mRoute.mLinkCount != 0) {
        u32 size = (u16)(mRoute.mLinkCount * 6);
        mRoute.mLinks = (u16*)GameHeapAlloc(heap, size);
        total += size;
        if (mRoute.mLinks == 0) {
            HANG();
        }
    }
    k = 0;
    int at = 0;
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < linkCounts[j]; i++) {
            u8 read = 0;
            if (j == 0 || j == 2) {
                if (gNotFirstPlay == 0) {
                    loader->Read(&skip0, 2);
                    loader->Read(&skip1, 2);
                    loader->Read(&skip2, 2);
                } else {
                    loader->Read(&mRoute.mLinks[at], 2);
                    loader->Read(&mRoute.mLinks[at] + 1, 2);
                    loader->Read(&mRoute.mLinks[at] + 2, 2);
                    read = 1;
                }
            }
            if (j == 0 || j == 1) {
                if (gNotFirstPlay == 0) {
                    loader->Read(&mRoute.mLinks[at], 2);
                    loader->Read(&mRoute.mLinks[at] + 1, 2);
                    loader->Read(&mRoute.mLinks[at] + 2, 2);
                    read = 1;
                } else {
                    loader->Read(&skip0, 2);
                    loader->Read(&skip1, 2);
                    loader->Read(&skip2, 2);
                }
            }
            if (read) {
                u16 node = mRoute.mLinks[at];
                if (node >= RouteNodeCount(this)) {
                    HANG();
                }
                mRoute.mNodes[node].mUsed = 1;
                k++;
                mRoute.mNodes[mRoute.mLinks[at]].mKind = 2;
                at += 3;
            }
        }
    }
    if (k != mRoute.mLinkCount) {
        HANG();
    }
    if (mRoute.mLinkCount != 0) {
        u32 size = (u16)(RouteNodeCount(this) * 2);
        mRoute.mLinkOf = (u16*)GameHeapAlloc(heap, size);
        total += size;
        if (mRoute.mLinkOf == 0) {
            HANG();
        }
        for (u32 i = 0; i < RouteNodeCount(this); i++) {
            mRoute.mLinkOf[i] = 0xFFFF;
        }
        for (int i = 0; i < mRoute.mLinkCount; i++) {
            u16 node = mRoute.mLinks[i * 3];
            if (node >= RouteNodeCount(this)) {
                HANG();
            }
            mRoute.mLinkOf[node] = i;
        }
    }
    mRoute.mRouteSize = total;
}

// Hides an object: off the draw list and out of the camera's models.
void FieldHideObject(CameraField* f, u16 i) {
    if (f->mObjects == 0) {
        HANG_CF();
    }
    if (i >= f->mHead.mObjectCount) {
        HANG_CF();
    }
    FieldObject* o = &f->mObjects[i];
    if (o->mFlags & 4) {
        return;
    }
    if (o->mModel != 0) {
        gDrawnModels.Remove(o->mModel);
        if (FindSubstanceNode(o->mModel, 2) != 0) {
            FollowRemove(&f->mHead.mFollow, o->mModel);
        }
    }
    if (o->mAnim != 0) {
        StopAnimGroup((FieldAnim*)o->mAnim);
    }
    o->mFlags |= 0x14;
}

// Shows an object again (at the given animation time if setTime).
void FieldShowObject(CameraField* f, u16 i, u8 setTime, int time) {
    FieldObject* o = f->GetObject(i);
    if (!(o->mFlags & 4)) {
        return;
    }
    if (o->mModel != 0) {
        AddToDrawList(o->mModel);
        if (FindSubstanceNode(o->mModel, 2) != 0) {
            FollowAdd(&f->mHead.mFollow, o->mModel);
        }
    }
    if (o->mAnim != 0) {
        StartAnimGroup((FieldAnim*)o->mAnim);
        if (o->mFlags & 1) {
            f32 ms = RandomRangeFrac(&gRandom, 0, (int)(1000.0f * *(f32*)((u8*)((FieldAnim*)o->mAnim)->mNode->mNode + 0x14)));
            TFHSubstNodeAnimation* n = ((FieldAnim*)o->mAnim)->mNode;
            n->mTime = ms / 1000.0f;
            n->WrapTime();
        } else {
            TFHSubstNodeAnimation* n = ((FieldAnim*)o->mAnim)->mNode;
            n->mTime = o->mAnimTime;
            n->WrapTime();
        }
        if (setTime) {
            TFHSubstNodeAnimation* n = ((FieldAnim*)o->mAnim)->mNode;
            n->mTime = (f32)time;
            n->WrapTime();
        }
    }
    o->mFlags &= ~0x14;
}

static const u32 sObjHidden[1] = {8};

// Shows or hides all the objects' models.
void FieldSetVisible(CameraField* f, u8 on) {
    FieldObject* objs = f->mObjects;
    if (objs == 0) {
        return;
    }
    u32 n = f->mHead.mObjectCount;
    for (u32 i = 0; i < n; i++) {
        FieldObject* o = &objs[i];
        if (on) {
            if (o->mFlags & 8) {
                if (o->mModel != 0) {
                    RootOf(o->mModel)->mVisible = on;
                }
                o->mFlags &= ~8;
            }
        } else if (!(o->mFlags & 8)) {
            if (o->mModel != 0) {
                RootOf(o->mModel)->mVisible = on;
            }
            o->mFlags |= sObjHidden[0];
        }
    }
}

void FieldSetAnimSpeed(CameraField* f, u16 i, f32 speed) {
    FieldAnim* a = (FieldAnim*)f->GetObject(i)->mAnim;
    if (a != 0) {
        a->mNode->mSpeed = speed;
    }
}

void FieldSetAnimSpeeds(CameraField* f, f32 speed) {
    FieldObject* objs = f->mObjects;
    if (objs == 0) {
        return;
    }
    u32 n = f->mHead.mObjectCount;
    for (u32 i = 0; i < n; i++) {
        FieldAnim* a = (FieldAnim*)objs[i].mAnim;
        if (a != 0) {
            a->mNode->mSpeed = speed;
        }
    }
}

// The ground mesh (file 4).
void CameraField::LoadFile4(SerLoader* loader, int heap) {
    u16 n, tris, m, cells;
    u32 size;
    if (loader == 0) {
        return;
    }
    loader->Read(&n, 2);
    mVertCount = n;
    size = n * sizeof(Vec3);
    mVerts = (Vec3*)GameHeapAlloc(heap, size);
    loader->Read(mVerts, size);
    u32 total = size;
    loader->Read(&m, 2);
    mEdgeCount = m;
    size = m * 4;
    mEdges = (u16*)GameHeapAlloc(heap, size);
    loader->Read(mEdges, size);
    total += size;
    loader->Read(&cells, 2);
    mCellCount = cells;
    size = mCellCount * sizeof(FieldCell);
    mCells = (FieldCell*)GameHeapAlloc(heap, size);
    total += size;
    for (u32 i = 0; i < mCellCount; i++) {
        FieldCell* c = &mCells[i];
        loader->Read(&tris, 2);
        c->mTriCount = tris;
        loader->Read(&c->mMinX, 4);
        loader->Read(&c->mMinZ, 4);
        loader->Read(&c->mMaxX, 4);
        loader->Read(&c->mMaxZ, 4);
        if (tris != 0) {
            size = tris * 6;
            c->mTris = (u16*)GameHeapAlloc(heap, size);
            loader->Read(c->mTris, size);
            total += size;
            u16 k = tris;
            c->mAttrs = (u8*)GameHeapAlloc(heap, k);
            loader->Read(c->mAttrs, k);
            total += k;
        }
        if (mMinX > c->mMinX) {
            mMinX = c->mMinX;
        }
        if (mMaxX < c->mMaxX) {
            mMaxX = c->mMaxX;
        }
        if (mMinZ > c->mMinZ) {
            mMinZ = c->mMinZ;
        }
        if (mMaxZ < c->mMaxZ) {
            mMaxZ = c->mMaxZ;
        }
    }
    mLoaded = 1;
    mMeshSize = total;
}

// The walls (file 5).
void CameraField::LoadFile5(SerLoader* loader, int heap) {
    if (loader == 0) {
        return;
    }
    u32 size;
    u32 total = 0;
    loader->Read(&mWallInfo.mWallCount, 4);
    if (mWallInfo.mWallCount != 0) {
        size = mWallInfo.mWallCount * sizeof(FieldWall);
        mWalls = (FieldWall*)GameHeapAlloc(heap, size);
        total = size;
    }
    for (u32 i = 0; i < mWallInfo.mWallCount; i++) {
        FieldWall* w = &mWalls[i];
        loader->Read(&w->mObject, 2);
        loader->Read(&w->mTriCount, 2);
        loader->Read(&w->mVertCount, 2);
        size = w->mVertCount * sizeof(Vec2);
        w->mVerts = (Vec2*)GameHeapAlloc(heap, size);
        loader->Read(w->mVerts, w->mVertCount * sizeof(Vec2));
        total += size;
        size = w->mTriCount * 6;
        w->mTris = (u16*)GameHeapAlloc(heap, size);
        loader->Read(w->mTris, size);
        w->mMinZ = 99999.0f;
        total += size;
        w->mMinX = 99999.0f;
        w->mMaxZ = -99999.0f;
        w->mMaxX = -99999.0f;
        for (int t = 0; t < w->mTriCount; t++) {
            int i0 = w->mTris[t * 3];
            int i1 = w->mTris[t * 3 + 1];
            int i2 = w->mTris[t * 3 + 2];
            f32 minX = MinOf(w->mVerts[i0].x, w->mVerts[i1].x);
            minX = MinOf(w->mVerts[i2].x, minX);
            f32 maxX = MaxOf(w->mVerts[i0].x, w->mVerts[i1].x);
            maxX = MaxOf(w->mVerts[i2].x, maxX);
            f32 minZ = MinOf(w->mVerts[i0].y, w->mVerts[i1].y);
            minZ = MinOf(w->mVerts[i2].y, minZ);
            f32 maxZ = MaxOf(w->mVerts[i0].y, w->mVerts[i1].y);
            maxZ = MaxOf(w->mVerts[i2].y, maxZ);
            w->mMinX = MinOf(w->mMinX, minX);
            w->mMinZ = MinOf(w->mMinZ, minZ);
            w->mMaxX = MaxOf(w->mMaxX, maxX);
            w->mMaxZ = MaxOf(w->mMaxZ, maxZ);
        }
    }
    mWallInfo.mWallSize = total;
}

// Where a node of the route data is: its kind (0 point, 1 marker, 2 area,
// 3 spot; 5 none) and its index among those.
int RouteNodeKind(const CameraField* f, u16 id, u16* index) {
    u16 node = id;
    if (node < f->mRoute.mPointCount) {
        *index = id;
        return 0;
    }
    int base = f->mRoute.mPointCount;
    if (node < base + f->mRoute.mMarkerCount) {
        *index = node - base;
        return 1;
    }
    base += f->mRoute.mMarkerCount;
    if (node < base + f->mRoute.mAreaCount) {
        *index = node - base;
        return 2;
    }
    base += f->mRoute.mAreaCount;
    if (node < base + f->mRoute.mSpotCount) {
        *index = node - base;
        return 3;
    }
    return 5;
}

u8 RoutePoint(CameraField* f, u16 node, Vec2* out) {
    u16 i;
    if (RouteNodeKind(f, node, &i) != 0) {
        return 0;
    }
    Vec2* pts = f->mRoute.mPoints;
    out->x = pts[i].x;
    out->y = pts[i].y;
    return 1;
}

u8 RouteMarkerLine(const CameraField* f, u16 node, Vec2* from, Vec2* to) {
    u16 i;
    if (RouteNodeKind(f, node, &i) != 1) {
        return 0;
    }
    const RouteMarker* m = f->mRoute.mMarkers;
    from->x = m[i].mFromX;
    from->y = m[i].mFromY;
    to->x = m[i].mToX;
    to->y = m[i].mToY;
    return 1;
}

u8 RouteSpot(CameraField* f, u16 node, Vec2* pos, f32* y) {
    u16 i;
    if (RouteNodeKind(f, node, &i) != 3) {
        return 0;
    }
    Vec3* spots = f->mRoute.mSpots;
    pos->x = spots[i].x;
    pos->y = spots[i].y;
    *y = spots[i].z;
    return 1;
}

// The gates a walker is inside (up to eight).
struct RouteGates {
    int Find(u16 node) {
        for (int i = 0; i < mCount; i++) {
            if (node == mGates[i]) {
                return i;
            }
        }
        return -1;
    }
    void Add(u16 node) {
        if (Find(node) < 0 && mCount < 8) {
            mGates[mCount++] = node;
        }
    }
    void Remove(u16 node) {
        int i;
        for (i = 0; i < mCount; i++) {
            if (node == mGates[i]) {
                break;
            }
        }
        if (i < mCount) {
            mCount--;
            for (; i < mCount; i++) {
                mGates[i] = mGates[i + 1];
            }
        }
    }

    u16 mGates[8];
    int mCount;
};

u8 RouteCrossesMarker(const CameraField* f, u16 marker, const Vec2* from, const Vec2* to, Vec2* hit);
u8 RouteInArea(const CameraField* f, u16 area, const Vec2* pos);
u8 RouteAtSpot(const CameraField* f, u16 spot, const Vec2* pos);
f32 GetDirAngle(s8 dir);
bool IsAngleNear(f32 a, f32 b, f32 tolerance);
extern "C" {
void StepAlongAngle(Vec2* pos, f32 angle, f32 distance);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
u8 SegmentIntersection(const Vec2* a, const Vec2* b, const Vec2* c, const Vec2* d, Vec2* out);
f32 Vec2Distance(const Vec2* from, const Vec2* to);
}

// Walks the gates from pos in direction dir.
void RouteWalk(const CameraField* f, const Vec2* pos, s8 dir, RouteGates* gates, f32 radius, f32 speed) {
    f32 t;
    gates->mCount = 0;
    u16 gate = RouteFirstGate(f, pos, pos, dir, &t, gates, radius, speed);
    while (gate != 0xFFFF) {
        gate = RouteNextGate(f, gate, pos, pos, dir, &t, gates, radius, speed);
    }
}

u16 RouteFirstGate(const CameraField* f, const Vec2* from, const Vec2* to, s8 dir, f32* t, RouteGates* gates, f32 radius,
                   f32 speed) {
    return RouteNextGate(f, 0xFFFF, from, to, dir, t, gates, radius, speed);
}

// The next gate after node that the step from -> to passes (0xFFFF: none);
// t is how far along a marker it was crossed.
u16 RouteNextGate(const CameraField* f, u16 node, const Vec2* from, const Vec2* to, s8 dir, f32* t, RouteGates* gates,
                  f32 radius, f32 speed) {
    Vec2 hit, a, b, ahead;
    Angle facing;
    f32 dirAngle;
    u16 index;
    f32 tol;
    f32 reach = radius + speed;
    *t = 0.5f;
    for (u16 i = node + 1; i < RouteNodeCount16(f); i++) {
        if (!f->mRoute.mNodes[i].mUsed) {
            continue;
        }
        switch (RouteNodeKind(f, i, &index)) {
        case 0:
            break;
        case 1: {
            ahead = *from;
            if (dir != -1) {
                StepAlongAngle(&ahead, GetDirAngle(dir), reach);
            }
            if (RouteCrossesMarker(f, index, from, &ahead, &hit)) {
                if (gates->Find(i) < 0) {
                    RouteMarkerLine(f, i, &a, &b);
                    fn_800087E0(&dirAngle, &a, &b);
                    facing.value = dirAngle;
                    facing += 1.5707964f;
                    if (index >= f->mRoute.mMarkerCount) {
                        HANG();
                    }
                    if (f->mRoute.mMarkers[index].mTwoWay) {
                        tol = 3.1415927f;
                    } else {
                        tol = 0.5235988f;
                    }
                    if (IsAngleNear(facing.value, GetDirAngle(dir), tol)) {
                        f32 len = Vec2Distance(&a, &b);
                        *t = Vec2Distance(&a, &hit) / len;
                        gates->Add(i);
                        return i;
                    }
                }
            } else {
                gates->Remove(i);
            }
            break;
        }
        case 2:
            if (RouteInArea(f, index, to) && !RouteInArea(f, index, from)) {
                if (gates->Find(i) < 0) {
                    gates->Add(i);
                    return i;
                }
            } else {
                gates->Remove(i);
            }
            break;
        case 3:
            if (RouteAtSpot(f, index, to) && !RouteAtSpot(f, index, from)) {
                if (gates->Find(i) < 0) {
                    gates->Add(i);
                    return i;
                }
            } else {
                gates->Remove(i);
            }
            break;
        }
    }
    return 0xFFFF;
}

u16 RouteFirstStep(CameraField* f, const Vec2* from, const Vec2* to, RouteGates* gates, Vec2* hit) {
    return RouteNextStep(f, 0xFFFF, from, to, gates, hit);
}

// The next node after node that the step from -> to enters (0xFFFF: none),
// and where.
u16 RouteNextStep(const CameraField* f, u16 node, const Vec2* from, const Vec2* to, RouteGates* gates, Vec2* hit) {
    u16 index;
    for (u16 i = node + 1; i < RouteNodeCount16(f); i++) {
        if (!f->mRoute.mNodes[i].mUsed) {
            continue;
        }
        switch (RouteNodeKind(f, i, &index)) {
        case 0:
            break;
        case 1:
            if (RouteCrossesMarker(f, index, from, to, hit)) {
                if (gates->Find(i) < 0) {
                    gates->Add(i);
                    return i;
                }
            } else {
                gates->Remove(i);
            }
            break;
        case 2:
            if (RouteInArea(f, index, to)) {
                if (gates->Find(i) < 0) {
                    *hit = *to;
                    gates->Add(i);
                    return i;
                }
            } else {
                gates->Remove(i);
            }
            break;
        case 3:
            if (RouteAtSpot(f, index, to)) {
                if (gates->Find(i) < 0) {
                    *hit = *to;
                    gates->Add(i);
                    return i;
                }
            } else {
                gates->Remove(i);
            }
            break;
        }
    }
    return 0xFFFF;
}

// The link from a node: the node it leads to and how (false: none).
u8 RouteLink(const CameraField* f, u16 node, u16* to, u16* how) {
    if (f->mRoute.mLinkCount == 0) {
        return 0;
    }
    int l = f->mRoute.mLinkOf[node];
    if (l == 0xFFFF) {
        return 0;
    }
    if (!f->mRoute.mNodes[node].mUsed) {
        return 0;
    }
    if (f->mRoute.mLinks[l * 3 + 1] == 0xFFFF) {
        return 0;
    }
    *to = f->mRoute.mLinks[l * 3 + 1];
    *how = f->mRoute.mLinks[l * 3 + 2];
    return 1;
}

// Whether pos is in a node (an area, or a spot's circle).
u8 FieldMark(CameraField* f, u16 node, Vec2* pos) {
    u16 i;
    switch (RouteNodeKind(f, node, &i)) {
    case 2:
        if (RouteInArea(f, i, pos)) {
            return 1;
        }
        break;
    case 3:
        if (RouteAtSpot(f, i, pos)) {
            return 1;
        }
        break;
    }
    return 0;
}

// The area or spot node at pos (0xFFFF: none).
u16 RouteNodeAt(CameraField* f, const Vec2* pos) {
    u16 node = f->mRoute.mPointCount + f->mRoute.mMarkerCount;
    u16 n = f->mRoute.mAreaCount;
    for (int i = 0; i < n; i++, node++) {
        if (RouteInArea(f, i, pos)) {
            return node;
        }
    }
    n = f->mRoute.mSpotCount;
    for (int i = 0; i < n; i++, node++) {
        if (RouteAtSpot(f, i, pos)) {
            return node;
        }
    }
    return 0xFFFF;
}

u8 RouteAtSpot(const CameraField* f, u16 spot, const Vec2* pos) {
    const Vec3* s = &f->mRoute.mSpots[spot];
    Vec2 c;
    c.x = s->x;
    c.y = s->y;
    return Vec2Distance(&c, pos) <= s->z;
}

u8 RouteCrossesMarker(const CameraField* f, u16 marker, const Vec2* from, const Vec2* to, Vec2* hit) {
    const RouteMarker* m = &f->mRoute.mMarkers[marker];
    Vec2 a, b;
    a.x = m->mFromX;
    a.y = m->mFromY;
    b.x = m->mToX;
    b.y = m->mToY;
    return SegmentIntersection(from, to, &a, &b, hit) != 0;
}

u8 RouteInArea(const CameraField* f, u16 area, const Vec2* pos) {
    const RouteArea* a = &f->mRoute.mAreas[area];
    return FieldInTriangles(pos, a->mTriCount, a->mVertCount, a->mVerts, a->mTris) != 0;
}


// Whether the line from -> to crosses the ground mesh's edge or a wall.
u8 IsBlocked__11CameraFieldFPC4Vec2PC4Vec2(const CameraField* f, const Vec2* from, const Vec2* to) {
    Vec2 a = *from;
    Vec2 b = *to;
    Vec2 hit;
    for (int i = 0; i < f->mEdgeCount; i++) {
        Vec2 p;
        p.x = f->mVerts[f->mEdges[i * 2]].x;
        p.y = f->mVerts[f->mEdges[i * 2]].z;
        Vec2 q;
        q.x = f->mVerts[f->mEdges[i * 2 + 1]].x;
        q.y = f->mVerts[f->mEdges[i * 2 + 1]].z;
        if (SegmentIntersection(&a, &b, &p, &q, &hit)) {
            return 1;
        }
    }
    if (f->mWalls != 0) {
        for (u32 i = 0; i < f->mWallInfo.mWallCount; i++) {
            FieldWall* w = &f->mWalls[i];
            if (!f->GetObject(w->mObject)->HasWalls()) {
                continue;
            }
            for (int t = 0; t < w->mTriCount; t++) {
                int i0 = w->mTris[t * 3];
                int i1 = w->mTris[t * 3 + 1];
                int i2 = w->mTris[t * 3 + 2];
                Vec2 c0;
                c0.x = w->mVerts[i0].x;
                c0.y = w->mVerts[i0].y;
                Vec2 c1;
                c1.x = w->mVerts[i1].x;
                c1.y = w->mVerts[i1].y;
                Vec2 c2;
                c2.x = w->mVerts[i2].x;
                c2.y = w->mVerts[i2].y;
                if (SegmentIntersection(&a, &b, &c0, &c1, &hit)) {
                    return 1;
                }
                if (SegmentIntersection(&a, &b, &c1, &c2, &hit)) {
                    return 1;
                }
                if (SegmentIntersection(&a, &b, &c2, &c0, &hit)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void RandomPointInTriangle(Vec2* out, const Vec2* a, const Vec2* b, const Vec2* c);
extern "C" f32 RandomTowardOne(Random* r); // 0..1
extern "C" f32 RandomRangeF32(Random* r, f32 lo, f32 hi);
extern "C" u16 RandomRangeU16(Random* r, u16 lo, u16 hi);

// Twice the signed area of a triangle (x/y plane).
static inline f32 TriCross(const Vec2* a, const Vec2* b, const Vec2* c) {
    return (c->x - a->x) * (b->y - a->y) - (b->x - a->x) * (c->y - a->y);
}

// A random point in an area (its triangles weighted by their size).
void RouteAreaRandomPoint(const RouteArea* a, Vec2* out) {
    f32 weights[256];
    Vec2 tri[3];
    const Vec2* v[3];
    int n = a->mTriCount;
    f32 total = 0.0f;
    if (n > 0xFF) {
        HANG();
    }
    {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < 3; j++) {
                v[j] = &a->mVerts[((u16 (*)[3])a->mTris)[i][j]];
            }
            f32 cross = TriCross(v[0], v[1], v[2]);
            weights[i] = cross >= 0.0f ? cross / 2.0f : cross / -2.0f;
            total += weights[i];
        }
    }
    f32 r = RandomRangeF32(&gRandom, 0.0f, total);
    int i;
    for (i = 0; i < n; i++) {
        r -= weights[i];
        if (r < 0.0f) {
            break;
        }
    }
    if (i >= n) {
        i = 0;
    }
    {
        for (int j = 0; j < 3; j++) {
            tri[j].x = a->mVerts[((u16 (*)[3])a->mTris)[i][j]].x;
            tri[j].y = a->mVerts[((u16 (*)[3])a->mTris)[i][j]].y;
        }
    }
    RandomPointInTriangle(out, &tri[0], &tri[1], &tri[2]);
}

// A random point in a spot's circle.
void RouteSpotRandomPoint(Vec3* spot, Vec2* out) {
    f32 a, r, s, c;
    r = spot->z * RandomTowardOne(&gRandom);
    a = RandomRangeF32(&gRandom, 0.0f, 6.2831855f);
    s = sin(a);
    out->x = spot->x + r * s;
    c = cos(a);
    out->y = spot->y + r * c;
}

// A random point of a node.
u8 RouteRandomPoint(const CameraField* f, u16 node, Vec2* out) {
    u16 i;
    switch (RouteNodeKind(f, node, &i)) {
    case 0: {
        Vec2* pts = f->mRoute.mPoints;
        out->x = pts[i].x;
        out->y = pts[i].y;
        return 1;
    }
    case 1:
        out->x = RandomRangeF32(&gRandom, f->mRoute.mMarkers[i].mFromX, f->mRoute.mMarkers[i].mToX);
        out->y = RandomRangeF32(&gRandom, f->mRoute.mMarkers[i].mFromY, f->mRoute.mMarkers[i].mToY);
        return 1;
    case 2:
        RouteAreaRandomPoint(&f->mRoute.mAreas[i], out);
        return 1;
    case 3:
        RouteSpotRandomPoint(&f->mRoute.mSpots[i], out);
        return 1;
    }
    return 0;
}

// A random point of a random area.
u8 RouteRandomAreaPoint(CameraField* f, Vec2* out) {
    u16 n = f->mRoute.mAreaCount;
    if (n == 0) {
        return 0;
    }
    u16 node = f->mRoute.mPointCount + f->mRoute.mMarkerCount;
    node += RandomRangeU16(&gRandom, 0, n - 1);
    u16 i;
    if (RouteNodeKind(f, node, &i) != 2) {
        HANG();
    }
    return RouteRandomPoint(f, node, out);
}

struct SkyColor {
    u8 r, g, b, a;
};

// The colour of a sky model's node: models 0 and 2 keep it in node 2,
// models 1 and 3 in node 1 (setting the wrong one hangs on a two-node model).
static inline SkyColor* SkyColorOf(TFHModelSubstance* m, int node) {
    return (SkyColor*)((u8*)m->GetNode(node) + 0xC);
}

void FieldSetSkyColor0(CameraField* f, const SkyColor* c) {
    SkyColor* d = SkyColorOf(f->CF_MODELS[0], 2);
    d->r = c->r;
    d->g = c->g;
    d->b = c->b;
    d->a = c->a;
}

void FieldSetSkyColor1(CameraField* f, const SkyColor* c) {
    SkyColor* d = SkyColorOf(f->CF_MODELS[1], 1);
    d->r = c->r;
    d->g = c->g;
    d->b = c->b;
    d->a = c->a;
}

void FieldSetSkyColor2(CameraField* f, const SkyColor* c) {
    SkyColor* d = SkyColorOf(f->CF_MODELS[2], 2);
    d->r = c->r;
    d->g = c->g;
    d->b = c->b;
    d->a = c->a;
}

void FieldSetSkyColor3(CameraField* f, const SkyColor* c) {
    SkyColor* d = SkyColorOf(f->CF_MODELS[3], 1);
    d->r = c->r;
    d->g = c->g;
    d->b = c->b;
    d->a = c->a;
}

SkyColor* FieldSkyColor0(CameraField* f) {
    return SkyColorOf(f->CF_MODELS[0], 2);
}

SkyColor* FieldSkyColor1(CameraField* f) {
    return SkyColorOf(f->CF_MODELS[1], 1);
}

SkyColor* FieldSkyColor2(CameraField* f) {
    return SkyColorOf(f->CF_MODELS[2], 2);
}

SkyColor* FieldSkyColor3(CameraField* f) {
    return SkyColorOf(f->CF_MODELS[3], 1);
}

// The sky's angle offset (degrees).
static const f32 sSkyOffset[1] = {17.5f};

// Places the sun at an angle (degrees).
void FollowSetup(CameraField* f, f32 hour) {
    f32 a = 6.2831855f * -(sSkyOffset[0] + hour) / 360.0f;
    f32 x = 10000.0f * (f32)sin(a);
    f32 z = 10000.0f * (f32)cos(a);
    TFHSubstNodeTransform* root = RootOf(f->CF_MODELS[0]);
    root->mPos.x = x;
    root->mPos.y = 10000.0f;
    root->mPos.z = z;
}

// Places the moon.
void FollowSetup2(CameraField* f) {
    f32 a = 6.2831855f * -sSkyOffset[0] / 360.0f;
    f32 x = 10000.0f * (f32)sin(a);
    f32 z = 10000.0f * (f32)cos(a);
    TFHSubstNodeTransform* root = RootOf(f->CF_MODELS[2]);
    root->mPos.x = x;
    root->mPos.y = 10000.0f;
    root->mPos.z = z;
}
