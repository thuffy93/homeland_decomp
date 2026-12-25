// The money menu (client and alone): an amount typed a digit at a time,
// with the edited digit raised over a box. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuMoney_Strategy.h"
#endif
#include "game/MenuMoney.h"
#include "game/main/Pad.h"
#include "game/common.h"

extern "C" {
void FormatFullWidthNumber(int value, char* out);                           // formats a number (main.dol)
void Setup2DColoredDepth();
void SetupScreenFont();
void DrawFilledRect(s16 x, s16 y, int z, u16 w, u16 h, const TextColor* color);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
double pow(double x, double y);
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
extern TextColor gTextColorBlack;
}

// The currency mark.
static char sCurrency[] = "\x83\x7B\x83\x8B";

MenuMoney::Strategy::Strategy(void* user, const MoneySpec* spec, MenuMoney* menu, int a, int money) {
    InitNumberInput(&mInput, 0, money, a, 6);
    mUser = user;
    mMenu = menu;
    mDigitSize = spec->mDigitSize;
    mDigitCount = spec->mDigitCount;
    mOnOk = spec->mOnOk;
    mOnCancel = (int (*)(MenuMoney*, void*))spec->mOnCancel;
}

int MenuMoney::Strategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        PlaySystemSound(0x10);
        if (mOnOk) {
            return mOnOk(mMenu, (CMyPlayer*)mUser);
        }
        return 1;
    }
    if (PadCancelHeld(pad)) {
        mResult = -1;
        PlaySystemSound(3);
        if (mOnCancel) {
            return mOnCancel(mMenu, mUser);
        }
        return 1;
    }
    UpdateNumberInput(&mInput, pad);
    return 0;
}

void MenuMoney::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    char number[0x18];
    FormatFullWidthNumber(mInput.mValue, number);
    static const TextColor sCursor = {0xFF, 0x64, 0x64, 0xC8};
    TextColor cursor = sCursor;
    Setup2DColoredDepth();
    DrawFilledRect(pos.x + mDigitSize * (mInput.mCount - 1 - mInput.mCursor), pos.y + (mDigitSize >> 1), 0,
                mDigitSize, mDigitSize >> 1, &cursor);
    SetupScreenFont();
    gFontGlyphSize = (s16)mDigitSize << 4;
    gFontLineSpacing = 2;
    GXSetChanMatColor(4, gTextColorBlack);
    if (mInput.mCount > 10) {
        while (true) {
        }
    }
    for (int i = mInput.mCount - 1; i >= 0; i--) {
        char digit[0x18];
        FormatFullWidthNumber(mInput.mValue / (int)pow(10.0, i) % 10, digit);
        int y = pos.y;
        if (i == mInput.mCursor) {
            y -= (u32)mDigitSize >> 2;
        }
        PrintfFontText(pos.x + mDigitSize * (mInput.mCount - 1 - i), y, 0, digit);
    }
    PrintfFontText(pos.x + mInput.mCount * mDigitSize, pos.y, 0, sCurrency);
}

int MenuMoney::Strategy::Close() {
    mResult = -3;
    if (mOnCancel) {
        return mOnCancel(mMenu, mUser);
    }
    return 3;
}

MenuMoney::MenuMoney(const MenuPoint& pos, void* user, void* stack, MoneySpec* spec, int a, int money)
    : Menu((MenuStack*)stack), mStrategy(user, spec, this, a, money) {
    MenuPoint size(spec->mDigitCount * spec->mDigitSize + 0x10, spec->mDigitSize + 0x10);
    mFrame = new MenuFrame(pos, size, this, &mStrategy, spec->mDigitSize);
    Show();
}

MenuMoney::~MenuMoney() {}
