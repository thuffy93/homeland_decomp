// The lines between the god's world map tiles (server, "GodLineManager"):
// their cells, adding, finding and drawing them. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

extern "C" {
void SetScreenProjection(void);
void Setup2DColoredDepth(void);
void GXSetLineWidth(u8 width, int texOffsets);
}

TCellArray<GodLine> gGodLines;

void GodLinesInit() {
    gGodLines.Create(2, 8, 0x4B, (int)"GodLineManager");
}

void GodLinesRelease() {
    gGodLines.Release();
}

void AddLine(GodAreaTile* from, GodAreaTile* to) {
    new GodLine(from, to);
}

void DrawLines() {
    SetScreenProjection();
    Setup2DColoredDepth();
    GXSetLineWidth(0x12, 0);
    for (CellArrayIterator3 it = CellArrayIterator3(&gGodLines); it.IsEnd() != true; it.Next()) {
        ((GodLine*)it.Get())->Draw();
    }
}

GodLine* FindLine(GodAreaTile* a, GodAreaTile* b) {
    for (CellArrayIterator3 it = CellArrayIterator3(&gGodLines); it.IsEnd() != true; it.Next()) {
        GodLine* line = (GodLine*)it.Get();
        if (line->Links(a, b)) {
            return line;
        }
    }
    return 0;
}
