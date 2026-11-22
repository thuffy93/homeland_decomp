// The god view's panels (server, "GodPanelManager"): the cells they live
// in, the draw list (front first), adding an area's, a dungeon's or a
// creature's panel (to the front), finding them, hit testing, and updating
// and drawing them all; also the lines between the area tiles. Names are
// placeholders.
// NONMATCHING: ShowPanel/HidePanel (99%): register allocation.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

#define HANG() while (true) {}

extern const int lbl_4_rodata_266A0[]; // each map's area tile (0x4D: none)
TCellArray<GodPanel> gGodPanels;
GodPanel* gGodDrawList[0x4C];
s8 sShowBalloons;

void ClearDrawList();

void GodPanelsInit() {
    ClearDrawList();
    gGodPanels.Create(2, 0x1C4, 0x4C, (int)"GodPanelManager");
    sShowBalloons = 1;
}

void GodPanelsRelease() {
    ClearDrawList();
    gGodPanels.Release();
}

void ClearDrawList() {
    for (int i = 0; i < 0x4C; i++) {
        gGodDrawList[i] = 0;
    }
}

GodAreaTile* ShowZoneTile(GodZone* zone) {
    return ShowTile(lbl_4_rodata_266A0[zone->mMap]);
}

GodAreaTile* ShowMapTile(int map) {
    return ShowTile(lbl_4_rodata_266A0[map]);
}

GodAreaTile* ShowTile(int tile) {
    if (tile == 0x4D) {
        return 0;
    }
    GodAreaTile* p = FindTile(tile);
    if (p != 0) {
        return p;
    }
    p = new GodAreaTile(tile);
    ShowPanel(p);
    return p;
}

GodAreaTile* ShowDungeonTile(u32 dungeon) {
    GodAreaTile* p = new GodAreaTile(dungeon);
    ShowPanel(p);
    return p;
}

GodCreature* ShowCreature(SCreature* c) {
    GodCreature* p = new GodCreature(c);
    ShowPanel(p);
    return p;
}

void GodPanels97FC4(SZone* zone) {}

GodAreaTile* FindTile(int tile) {
    if (tile == 0x4D) {
        return 0;
    }
    for (CellArrayIterator3 it = CellArrayIterator3(&gGodPanels); it.IsEnd() != true; it.Next()) {
        GodAreaTile* t = (GodAreaTile*)it.Get();
        if (tile == t->mTile) {
            return t;
        }
    }
    return 0;
}

GodAreaTile* FindZoneTile(GodZone* zone) {
    return FindTile(lbl_4_rodata_266A0[zone->mMap]);
}

GodAreaTile* FindMapTile(int map) {
    return FindTile(lbl_4_rodata_266A0[map]);
}

GodCreature* FindCreaturePanel(u16 id) {
    for (CellArrayIterator3 it = CellArrayIterator3(&gGodPanels); it.IsEnd() != true; it.Next()) {
        GodCreature* c = (GodCreature*)it.Cur();
        if (id == c->GetId()) {
            return c;
        }
    }
    return 0;
}

GodPanel* PanelAt(const ScreenPos* at) {
    for (int i = 0; i < 0x4C; i++) {
        GodPanel* p = gGodDrawList[i];
        if (p != 0 && p->HitTest(at)) {
            return p;
        }
    }
    return 0;
}

void UpdatePanels() {
    for (CellArrayIterator3 it = CellArrayIterator3(&gGodPanels); it.IsEnd() != true; it.Next()) {
        GodCreature* c = (GodCreature*)it.Get();
        if (c != 0) {
            c->Update();
        }
    }
}

void DrawPanels() {
    for (int i = 0x4B; i >= 0; i--) {
        if (gGodDrawList[i] != 0) {
            gGodDrawList[i]->Draw();
        }
    }
    if (sShowBalloons) {
        for (int i = 0x4B; i >= 0; i--) {
            if (gGodDrawList[i] != 0) {
                gGodDrawList[i]->DrawBalloon();
            }
        }
    }
}

void AddLines(GodAreaTile* from) {
    for (int i = 0; i < 5; i++) {
        GodAreaTile* to = FindTile(from->mInfo->mLinks[i]);
        if (to != 0 && FindLine(from, to) == 0) {
            AddLine(from, to);
        }
    }
}

void RemoveLines(GodAreaTile* to) {
    GodLine* line;
    bool done;
    CellArrayIterator3 it = CellArrayIterator3(&gGodLines);
    do {
        done = true;
        for (it.First(); !it.IsEnd(); it.Next()) {
            line = (GodLine*)it.Get();
            if (line->Touches(to)) {
                delete line;
                done = false;
                break;
            }
        }
    } while (!done);
}

void ShowPanel(GodPanel* p) {
    if (gGodDrawList[0] == p) {
        return;
    }
    HidePanel(p);
    int n;
    for (n = 1; n < 0x4C; n++) {
        if (gGodDrawList[n] == 0) {
            break;
        }
    }
    if (n >= 0x4C) {
        HANG();
    }
    for (int i = n; i > 0; i--) {
        gGodDrawList[i] = gGodDrawList[i - 1];
    }
    gGodDrawList[0] = p;
}

void HidePanel(GodPanel* p) {
    for (int i = 0; i < 0x4C; i++) {
        if (gGodDrawList[i] == p) {
            gGodDrawList[i] = 0;
            return;
        }
    }
}
