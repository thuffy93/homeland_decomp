// The god's world map screen (server, id 1): entering it shows the tiles
// of the areas whose god flags are set and of the live zones, with their
// lines; it keeps its cursor across visits. Names are placeholders.
// NONMATCHING: SetCursor loads both coordinates before storing.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

#define HANG() while (true) {}
#define GOD_FLAG_MAX 0x146

extern s8 lbl_4_bss_53370[]; // the god flag bits
extern CellArray sZones;     // TState_GodSystem
extern "C" GodZone* fn_80019178(CellArray* cells, int index); // CellArray::Get
void GodHide();              // unk_0A4860

static inline bool IsGodFlag(int id) {
    s16 i = id;
    if ((u32)i >= GOD_FLAG_MAX) {
        HANG();
    }
    return (1 << (i & 7)) & lbl_4_bss_53370[(u32)i >> 3];
}

// A screen position set up at startup.
struct InitScreenPos : public ScreenPos {
    InitScreenPos(s16 x, s16 y) {
        this->x = x;
        this->y = y;
    }
};

static InitScreenPos sCursor(320, 240);

void GodStateWorldView::Enter(GodSystem* owner) {
    GodHide();
    GodState::Enter(owner);
    GodPanelsInit();
    GodLinesInit();
    mPicked = 0;
    for (int i = 0; i < GOD_FLAG_MAX; i++) {
        if (IsGodFlag(i)) {
            GodAreaTile* tile = ShowMapTile(i);
            if (tile != 0) {
                AddLines(tile);
            }
        }
    }
    for (u32 i = 0; i < 0x24; i++) {
        GodZone* zone = fn_80019178(&sZones, (s8)i);
        if (zone != 0) {
            GodAreaTile* tile = ShowZoneTile(zone);
            if (tile != 0) {
                AddLines(tile);
            }
        }
    }
}

void GodStateWorldView::Exit(GodSystem* owner) {
    GodPanelsRelease();
    GodLinesRelease();
    GodState::Exit(owner);
}

void GodStateWorldView::OnZoneAdded(SZone* zone) {
    GodState::OnZoneAdded(zone);
    if (FindZoneTile((GodZone*)zone) == 0) {
        GodAreaTile* tile = ShowZoneTile((GodZone*)zone);
        if (tile != 0) {
            AddLines(tile);
        }
    }
}

void GodStateWorldView::OnZoneRemoved(SZone* zone) {
    GodState::OnZoneRemoved(zone);
}

void GodStateWorldView::GetCursor(ScreenPos* out) {
    out->x = sCursor.x;
    out->y = sCursor.y;
}

void GodStateWorldView::SetCursor(const ScreenPos* pos) {
    sCursor.x = pos->x;
    sCursor.y = pos->y;
}

int GodStateWorldView::GetId() {
    return 1;
}
