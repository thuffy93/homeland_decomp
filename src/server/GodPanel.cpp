// The base of what the god view shows on a map (server): its memory comes
// from a CellArray, and deleting one first takes it off the view. Names are
// placeholders.
#include "types.h"
#include "game/common.h"
#include "game/GodState.h"


GodPanel::GodPanel() {}

GodPanel::~GodPanel() {}

void* GodPanel::operator new(u32 size) {
    return gGodPanels.Alloc(size);
}

void GodPanel::operator delete(void* p) {
    HidePanel((GodPanel*)p);
    CellArray* cells = &gGodPanels;
    cells->Free(gGodPanels.IndexOf(p));
}

void GodPanel::DrawBalloon() {}
