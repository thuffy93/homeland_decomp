// A line between two area tiles on the god's world map (server): its
// cell in GodLineManager's array, drawing it, and which tiles it joins.
// Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

extern "C" {
void fn_80030000(int n);  // begins n lines (main.dol)
void fn_80030030(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, u32 color);
void fn_8002FC38(void);   // ends them
}

void* GodLine::operator new(u32 size) {
    return gGodLines.Alloc(size);
}

void GodLine::operator delete(void* p) {
    CellArray* cells = &gGodLines;
    cells->Free(gGodLines.IndexOf(p));
}

void GodLine::Draw() {
    ScreenPos from;
    ScreenPos to;
    mFrom->GetPos(&from);
    mTo->GetPos(&to);
    fn_80030000(1);
    fn_80030030(from.x, from.y, 900, to.x, to.y, 900, 0xFF);
    fn_8002FC38();
}

bool GodLine::Links(GodAreaTile* a, GodAreaTile* b) {
    if (mFrom == a && mTo == b) {
        return true;
    }
    if (mFrom == b && mTo == a) {
        return true;
    }
    return false;
}

bool GodLine::Touches(GodAreaTile* tile) {
    if (mFrom == tile || mTo == tile) {
        return true;
    }
    return false;
}
