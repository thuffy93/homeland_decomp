// The base of what the god view shows on a map (server): its memory comes
// from a CellArray, and deleting one first takes it off the view. Names are
// placeholders.
#include "types.h"
#include "game/common.h"
#include "game/GodState.h"
#include "game/main/CellArray.h"

extern CellArray lbl_4_bss_59E88; // the panels' cells
extern "C" void fn_4_984FC(GodPanel* panel); // takes it off the view

GodPanel::GodPanel() {}

GodPanel::~GodPanel() {}

void* GodPanel::operator new(u32 size) {
    return lbl_4_bss_59E88.Alloc(size);
}

void GodPanel::operator delete(void* p) {
    fn_4_984FC((GodPanel*)p);
    CellArray* cells = &lbl_4_bss_59E88;
    cells->Free(lbl_4_bss_59E88.IndexOf(p));
}

void GodPanel::DrawBalloon() {}
