// The REL's copies of two inline frame functions, which the other frame
// classes share (alone, client and server).
#include "game/RelMenu.h"

int MenuFrameRowCol::HasCursorColumn() {
    return 1;
}

void MenuFrame::Update() {}
