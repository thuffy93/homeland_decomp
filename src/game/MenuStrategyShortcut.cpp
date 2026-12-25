// main.dol 0x80013120-0x800135C0: MenuStrategyShortcut, the pad handling of
// a shortcut menu: an entry is chosen by confirm or by its own buttons.
#include "game/main/Menu.h"

extern "C" {
// 2D drawing of the button icons (unk_8002EF60).
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EndPrims2D();
}

// Item and button colors (MenuFrame.cpp and Font.cpp).
extern TextColor gUnfocusedWindowColor;
extern TextColor gFocusedWindowColor;

MenuStrategyShortcut::MenuStrategyShortcut(int count, MenuShortcutItem** table, Menu* menu,
                                           void* user, CancelHandler cancel) {
    mCount = count;
    mTable = table;
    mMenu = menu;
    mUser = user;
    mCancel = cancel;
    mShowButtons = true;
}

int MenuStrategyShortcut::Choose(int sel) {
    MenuShortcutItem* item = mTable[sel];
    if (!item) {
        PlaySystemSound(0x12);
        return 0;
    }
    if (item->IsUsable(mUser)) {
        mResult = sel;
        mMenu->mFrame->SetCursor(sel);
        PlaySystemSound(0x10);
        return mTable[sel]->Run(mUser);
    }
    PlaySystemSound(0x12);
    return 0;
}

int MenuStrategyShortcut::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        return Choose(sel);
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        return mCancel ? mCancel(mUser) : 1;
    }
    for (int i = 0; i < mCount; i++) {
        if (mTable[i]) {
            if (PadButtonsHeld(pad, mTable[i]->GetButton())) {
                return Choose(i);
            }
        }
    }
    return 0;
}

void MenuStrategyShortcut::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    MenuShortcutItem* item = mTable[index];
    if (item) {
        bool usable = item->IsUsable(mUser);
        MenuSetItemColor((frame->mFrameFlags & 1) && usable);
        item->Draw(pos, frame);
        if (mShowButtons && mTable[index]->GetButton()) {
            Setup2DTexturedTinted();
            BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
            item->DrawButton(pos);
            EndPrims2D();
        }
    }
}
