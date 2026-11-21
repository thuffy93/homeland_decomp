// The lines between the god's world map tiles (server, "GodLineManager"):
// their cells, adding, finding and drawing them. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

extern "C" {
void fn_8002FF78(void);
void fn_8002F36C(void);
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
    fn_8002FF78();
    fn_8002F36C();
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
