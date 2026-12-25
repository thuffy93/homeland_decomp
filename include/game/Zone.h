#ifndef GAME_ZONE_H
#define GAME_ZONE_H

#include "types.h"
#include "game/Camera.h"

// The zone base shared with the client's CZone (RTTI "Zone"; it has no
// vtable). Server and client offsets: the table has 0x41 words and the
// loader is one word shorter on the server, so its zone is alone's + 0x40
// from 0x23C on (the client's, + 0x44).
#if defined(MODULE_SERVER) || defined(MODULE_CLIENT)
#define ZONE_SLOTS 0x41
#else
#define ZONE_SLOTS 0x30
#endif

// The object-table slots (placeholder).
struct ZoneTable {
    ZoneTable() {
        int i = ZONE_SLOTS;
        while (i--) {
            mSlots[i] = 0;
        }
    }
    void* mSlots[ZONE_SLOTS];
};

// A 0x14-byte cell of the zone (its empty constructor is CZone.cpp's in
// alone; placeholder).
struct ZoneCell {
#ifdef MODULE_SERVER
    ZoneCell() {} // (the host emits it inline, in SZone)
#else
    ZoneCell(); // (out of line, CZone.cpp)
#endif
    /* 0x00 */ f32 m0;
    /* 0x04 */ f32 m4;
    /* 0x08 */ f32 m8;
    /* 0x0C */ u16 mC;
    /* 0x10 */ f32 m10;
};

class Zone {
public:
    Zone() : mMap(-1), m23C(0), mCellCount(0) {}

    /* 0x000 */ ZoneTable mTable;
    /* 0x0C0 / 0x104 */ int mMap; // -1: none
    /* 0x0C4 / 0x108 */ CameraField mLoader; // the zone map (Camera.h)
    /* 0x23C / 0x27C */ u8 m23C;
    /* 0x23D / 0x27D */ u8 mMapName[0xC]; // (the cells are 4-aligned)
    /* 0x24C / 0x28C */ ZoneCell mCells[0x20];
    /* 0x4CC / 0x50C */ int mCellCount;
};

#endif
