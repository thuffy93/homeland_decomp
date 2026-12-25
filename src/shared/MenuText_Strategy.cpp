// A menu showing a message (alone and client): the text is drawn as its one
// item; after an optional delay, confirm or cancel closes it through the
// owner's callback.
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
int TextPixelWidth(const char* text); // text width (main.dol)
int TextLineCount(const char* text); // text line count (main.dol)
extern s16 gFontGlyphSize;           // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
}

MenuText::MenuText(const MenuPoint& pos, void* user, MenuStack* stack, Callback callback, s16 delay)
    : Menu(stack), mStrategy(this, user, callback, delay) {
    MenuPoint size(0x150, 0x24);
    MenuFrame* frame = new MenuFrame(pos, size, this, &mStrategy, 0x14);
    if (!frame) {
        while (true) {
        }
    }
    mFrame = frame;
    Show();
}

MenuText::Strategy::Strategy(MenuText* menu, void* user, Callback callback, s16 delay) {
    mMenu = menu;
    mUser = user;
    mCallback = callback;
    mDelay = delay;
}

void MenuText::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    PrintfFontText(pos.x, pos.y, 0, mMenu->mText);
}

int MenuText::Strategy::Input(int sel, PlayerPad* pad) {
    int result = 1;
    if (mDelay != 0) {
        mDelay--;
    } else {
        mMenu->mFrame->mShowArrow = 1;
        if (PadConfirmHeld(pad)) {
            PlaySystemSound(0x10);
            mResult = 0;
            if (mCallback) {
                result = mCallback(mUser, mResult);
            }
            return result;
        }
        if (PadCancelHeld(pad)) {
            PlaySystemSound(3);
            mResult = -1;
            if (mCallback) {
                result = mCallback(mUser, mResult);
            }
            return result;
        }
    }
    return 0;
}

int MenuText::Strategy::Close() {
    mResult = -3;
    int result = 1;
    if (mCallback) {
        result = mCallback(mUser, mResult);
    }
    return result;
}

static inline void SetFontSize(s16 size) {
    gFontGlyphSize = size * 16;
    gFontLineSpacing = 2;
}

int MenuText::TextWidth(const char* text, int fontSize) {
    SetFontSize(fontSize);
    return TextPixelWidth(text) + 0x10;
}

int MenuText::TextHeight(const char* text, int fontSize) {
    SetFontSize(fontSize);
    return fontSize * TextLineCount(text) + 0x10;
}

MenuPoint MenuText::Place(MenuPoint pos, const char* text, int fontSize) {
    u16 y = pos.y - TextHeight(text, fontSize) / 2;
    return MenuPoint(pos.x - TextWidth(text, fontSize) / 2, y);
}

