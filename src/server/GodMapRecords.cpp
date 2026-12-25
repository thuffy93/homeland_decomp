// The god view's map records (server): a map's bounds and size, its value
// in the same table, and its area tile's record and marker kind. Names are
// placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

// A map's view (16 bytes).
struct GodMapView {
    ScreenPos mMin;
    ScreenPos mMax;
    ScreenPos mSize;
    int mValue;
};
extern const GodMapView gGodMapViews[];
extern const int gMapAreaTile[];         // each map's area tile (0x4D: none)
extern const GodAreaInfo gGodAreas[]; // the areas

void GodMapBounds(int map, ScreenPos* min, ScreenPos* max, ScreenPos* size) {
    if (map == -1) {
        return;
    }
    const GodMapView* v = &gGodMapViews[map];
    *min = v->mMin;
    *max = v->mMax;
    *size = v->mSize;
}

u32 GodMapValue(int map) {
    u32 value = 0xFFFFFFFF;
    if (map != -1) {
        const GodMapView* v = &gGodMapViews[map];
        value = v->mValue;
    }
    return value;
}

s16 GodMapKind(int map) {
    if (map == -1) {
        return 4;
    }
    int tile = gMapAreaTile[map];
    if (tile == 0x4D) {
        return 4;
    }
    return gGodAreas[tile].mKind;
}

const GodAreaInfo* GodMapArea(int map) {
    return &gGodAreas[gMapAreaTile[map]];
}
