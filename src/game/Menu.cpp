// main.dol 0x800135C0-0x800139F4: Menu, the base of the menus: registration
// with the menu manager and the player's menu stack, and the per-frame pad
// handling that drives its frame.
#include "game/main/Menu.h"

extern "C" {
void SetPadMode(int mode, PlayerPad* pad); // pad.cpp
void LockPadDirections(PlayerPad* pad);           // pad.cpp
}

Menu::Menu(MenuStack* stack) {
    mFlags = 0xC;
    mStack = stack;
    mFrame = 0;
    RegisterMenu(this);
    PushMenu(stack, this);
}

Menu::~Menu() {
    RemoveMenuFromStack(mStack, this);
    UnregisterMenu(this);
}

void* Menu::operator new(unsigned long size) {
    return MenuCellAlloc(size);
}

void Menu::operator delete(void* p) {
    MenuCellFree(p);
}

void Menu::Update() {
    if (mFlags & 8) {
        mFlags &= ~8;
        return;
    }
    PlayerPad* pad = &mStack->mPad;
    if (!(mFlags & 1) || !IsPadUsable(pad)) {
        return;
    }
    SetPadMode(mFrame->mPadMode, pad);
    int result = mFrame->CheckTimeout(pad);
    if (result == 0) {
        result = mFrame->Input(pad);
    }
    switch (result) {
    case 1:
        Close();
        break;
    case 2:
        CloseMenusFrom(mStack, MenuAtOffset(mStack, this, -1));
        Close();
        break;
    case 3:
        CloseMenusFromTop(mStack, this);
        break;
    }
}

void Menu::SetFocus(bool focus) {
    if (focus) {
        static const u32 focused = 1;
        mFlags |= focused;
        LockPadDirections(&mStack->mPad);
    } else {
        mFlags &= ~1;
    }
    if (mFrame) {
        if (focus) {
            static const u16 frameFocused = 1;
            mFrame->mFrameFlags |= frameFocused;
        } else {
            mFrame->mFrameFlags &= ~1;
        }
    }
}

void Menu::Close() {
    static const u32 closed = 2;
    mFlags |= closed;
    if (mFrame) {
        static const u8 frameClosed = 0x40;
        mFrame->mFlags |= frameClosed;
    }
}

void Menu::Show() {
    static const u32 shown = 4;
    mFlags |= shown;
}

void Menu::Hide() {
    mFlags &= ~4;
}

bool Menu::IsShown() {
    bool shown = false;
    if ((mFlags & 4) && mStack->mFocused) {
        shown = true;
    }
    return shown;
}

void Menu::SetTimeout(s16 frames, s8 fixed) {
    mFrame->SetTimeout(frames, fixed);
}

int Menu::GetResult() {
    return false;
}
