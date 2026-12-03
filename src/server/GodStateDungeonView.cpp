// The god's map of a dungeon (server, id 2): entering it shows the tiles
// of the dungeon's floors (the range of the current dungeon map in the
// dungeons' table) with their lines; cancelling goes back to the world
// map. Names are placeholders.
// NONMATCHING: SetCursor loads both coordinates before storing; .data:
// ours keeps the weak TState<GodSystem> vtable the original's link dropped.
#include "types.h"
static const u8 sFrameHidden[1] = {0x40};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"

#define HANG() while (true) {}

// Each dungeon map's first floor tile (the next entry's ends it; 0x4D ends
// the table). GodStateHandler.cpp has it.
struct GodDungeonRange {
    int mMap;
    int mFirst;
};
extern const GodDungeonRange lbl_4_rodata_279F8[];
extern int lbl_4_bss_5A158; // the dungeon map shown
void GodShowCursor();       // unk_0A4860

// A screen position set up at startup.
struct InitScreenPos : public ScreenPos {
    InitScreenPos(s16 x, s16 y) {
        this->x = x;
        this->y = y;
    }
};

static InitScreenPos sCursor(320, 240);

void GodStateDungeonView::Enter(GodSystem* owner) {
    GodState::Enter(owner);
    mPicked = 0;
    GodLinesInit();
    GodPanelsInit();
    int map = lbl_4_bss_5A158;
    const GodDungeonRange* t = lbl_4_rodata_279F8;
    int n = 0;
    for (;;) {
        int m = t[n].mMap;
        if (m == 0x4D) {
            HANG();
        }
        if (map == m) {
            break;
        }
        n++;
    }
    const GodDungeonRange* r = &lbl_4_rodata_279F8[n];
    int end = r[1].mFirst;
    for (int i = r->mFirst; i < end; i++) {
        GodAreaTile* tile = ShowDungeonTile(i);
        if (tile != 0) {
            AddLines(tile);
        }
    }
    GodShowCursor();
}

static void OnBackToWorld(int a, int b, void* data);

void GodStateDungeonView::Cancel() {
    FadeOut(OnBackToWorld);
}

static void OnBackToWorld(int a, int b, void* data) {
    GodState* s = new (&gActingList) GodStateWorldView;
    GodStateHandler* sys = &gActingList;
    sys->Change(s);
}

void GodStateDungeonView::Exit(GodSystem* owner) {
    GodPanelsRelease();
    GodLinesRelease();
    mFrame->mFlags |= sFrameHidden[0];
    GodState::Exit(owner);
}

void GodStateDungeonView::GetCursor(ScreenPos* out) {
    out->x = sCursor.x;
    out->y = sCursor.y;
}

#pragma push
#pragma scheduling off
void GodStateDungeonView::SetCursor(const ScreenPos* pos) {
    sCursor.x = pos->x;
    sCursor.y = pos->y;
}
#pragma pop

int GodStateDungeonView::GetId() {
    return 2;
}
