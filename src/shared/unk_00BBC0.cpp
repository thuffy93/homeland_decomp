// The zone's camera-side helpers (client and alone; gCamera is the
// zone): its map, the zone cells (32 points with an ID and a value), the
// route nodes' flags, and the nearest creature in the way of a point.
// Placeholder names. The alone unit also holds the host's FindSpotNear
// and a name lookup, not written here.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_SERVER
#include "server/unk_00BBC0.h"
#endif
#ifdef MODULE_ALONE
#include "alone/unk_00BBC0.h"
#endif
#include "game/Zone.h"
#include "game/CCreature.h"
#include "game/TargetFilter.h"
#include "game/common.h"

extern "C" {
u8 IsCreatureBlockingAt(CCreature* self, const Vec2* to, CCreature* other, int mode); // whether other is in the way
f32 Vec2Distance(const Vec2* a, const Vec2* b); // the distance between two points
}
u8 RouteLink(CameraField* f, u16 node, u16* to, u16* how); // SerLoader.cpp

// A zone cell. Placeholder names.
struct ZonePointCell {
    /* 0x00 */ Vec3 mPos;
    /* 0x0C */ u16 mId;
    /* 0x10 */ f32 mValue;
};

// Zone::mLoader's offset.
static const int kLoaderOffset = ZONE_SLOTS * 4 + 4;

static inline Zone* ZoneOf(Camera* camera) {
    return (Zone*)camera;
}

static inline ZonePointCell* CellsOf(Zone* zone) {
    return (ZonePointCell*)zone->mCells;
}

static inline u32 NodeCount(CameraField* f) {
    return f->mRoute.mPointCount + f->mRoute.mMarkerCount + f->mRoute.mAreaCount + f->mRoute.mSpotCount;
}

CameraField* Camera::GetField() {
    // The loaded flag is read as a byte of the zone (as an offset, not
    // through the map member, which would fold into one lbzu).
    if (!((u8*)this)[kLoaderOffset]) {
        return 0;
    }
    return &ZoneOf(this)->mLoader;
}

extern "C" u8 fn_3_BBDC(Camera* camera, const Vec3* pos, u16 id, f32 value) {
    Zone* zone = ZoneOf(camera);
    if (zone->m4CC < 0x20) {
        CellsOf(zone)[zone->m4CC].mPos = *pos;
        CellsOf(zone)[zone->m4CC].mId = id;
        CellsOf(zone)[zone->m4CC].mValue = value;
        zone->m4CC++;
        return 1;
    }
    return 0;
}

extern "C" u8 fn_3_BC48(Camera* camera, u16 id) {
    Zone* zone = ZoneOf(camera);
    for (int i = 0; i < zone->m4CC; i++) {
        if (CellsOf(zone)[i].mId == id) {
            for (i++; i < zone->m4CC; i++) {
                CellsOf(zone)[i - 1].mPos.x = CellsOf(zone)[i].mPos.x;
                CellsOf(zone)[i - 1].mPos.y = CellsOf(zone)[i].mPos.y;
                CellsOf(zone)[i - 1].mPos.z = CellsOf(zone)[i].mPos.z;
                CellsOf(zone)[i - 1].mId = CellsOf(zone)[i].mId;
                CellsOf(zone)[i - 1].mValue = CellsOf(zone)[i].mValue;
            }
            zone->m4CC--;
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_3_BCE4(Camera* camera, u16 node, u8 used, u32 kind) {
    CameraField* f = &ZoneOf(camera)->mLoader;
    if (node >= NodeCount(f)) {
        while (true) {
        }
    }
    f->mRoute.mNodes[node].mUsed = used;
    f->mRoute.mNodes[node].mKind = kind;
}

// Clears the nodes without a link.
extern "C" void ClearUnlinkedRouteNodes(Camera* camera) {
    Zone* zone = ZoneOf(camera);
    u32 n = NodeCount(&zone->mLoader);
    for (u32 i = 0; i < n; i++) {
        u16 to;
        u16 how;
        if (!RouteLink(&zone->mLoader, i, &to, &how)) {
            zone->mLoader.mRoute.mNodes[(u16)i].mUsed = 0;
        }
    }
}

// The nearest creature in the way of at.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" CCreature* fn_3_BDB8(Camera* camera, CCreature* self, const Vec2* at, int level) {
    CreatureIter it = CreatureIter(camera);
    CCreature* best = 0;
    f32 bestDist = -1.0f;
    while (it.mCur < it.mEnd) {
        CCreature* c = *it.mCur;
        if (c != self && IsCreatureBlockingAt(self, at, c, level)) {
            f32 d = Vec2Distance(&c->mPos, at);
            if (bestDist < 0.0f || bestDist > d) {
                bestDist = d;
                best = c;
            }
        }
        it.Next();
    }
    return best;
}
#endif

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
class SZone;
class SCreature;
u8 CanWalkTo(SCreature* c, SZone* zone, Vec2* to, int flag); // Creature_2.cpp
extern "C" int FindFreePos__FP9CCreatureP4Vec2iiP4Vec2PfiiffUs(CCreature* c, Vec2* out, int a, SZone* area, Vec2* from, f32* angle, int tries, int b, f32 range,
                f32 step, u16 exclude); // Creature_2.cpp

extern "C" char* strcpy(char* dst, const char* src);

// A free spot for c near to, searching rings step apart up to range: to
// itself if c can walk there, else the first free position on a ring.
// FindSpotNear(SZone*, Vec2*, SCreature*, Vec2*, f32*, f32, f32), defined
// with C linkage so that it stays in address order with the fn_3_ ones.
extern "C" u8 FindSpotNear__FP5SZoneP4Vec2P9SCreatureP4Vec2Pfff(SZone* zone, Vec2* out, SCreature* c, Vec2* to, f32* angle, f32 range, f32 step) {
    f32 r;
    for (r = 0.0f; r <= range; r += step) {
        if (r == 0.0f) {
            if (CanWalkTo(c, zone, to, 0)) {
                Vec2 v = *to;
                *out = v;
                return 1;
            }
        } else if (FindFreePos__FP9CCreatureP4Vec2iiP4Vec2PfiiffUs((CCreature*)c, out, 1, zone, to, angle, 8, 0, r, 0.3926991f, 0xFFFF)) {
            return 1;
        }
    }
    return 0;
}

// The name of a place (sPlaceNames: 0x146 entries; -1: none).
extern "C" const char* sPlaceNames[];
static char sPlaceName[0x2C];

extern "C" const char* PlaceName(int id) {
    sPlaceName[0] = 0;
    if (id == -1) {
        return sPlaceName;
    }
    if (id >= 0x146) {
        for (;;) {
        }
    }
    if (id < 0) {
        for (;;) {
        }
    }
    strcpy(sPlaceName, sPlaceNames[id]);
    return sPlaceName;
}
#endif
