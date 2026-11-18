// main.dol 0x800168CC-0x80016B04: MenuRing, a menu whose items sit on a ring
// (its frame is a MenuFrameRing).
// Code matches 100% once fn_800168CC is renamed to
// __ct__8MenuRingFRC9MenuPointPvP9MenuStackP10MenuLayoutiUcRC9MenuPointPCc;
// it keeps the old name while the REL code (StateCCPHPZero) uses it.
#include "game/main/Menu.h"

MenuRing::MenuRing(const MenuPoint& center, void* user, MenuStack* stack, MenuLayout* layout,
                   int dir, u8 flag, const MenuPoint& offset, const char* caption)
    : Menu(stack) {
    mFrame = new MenuFrameRing(center, user, layout, this, dir, flag, offset, caption);
    Show();
}

void MenuRing::Lock() {
    GetFrame()->mLocked = true;
}

void MenuRing::SetCenter(const MenuPoint& center) {
    GetFrame()->SetCenter(center);
}

MenuRing::~MenuRing() {}
