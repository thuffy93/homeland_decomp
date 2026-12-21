// The money menu (client and alone): an amount typed a digit at a time,
// with the edited digit raised over a box. Placeholder names.
// NONMATCHING: DrawItem (99.1%): this/pos/last take r25/r26/r27 instead of
// r26/r27/r25 (all three over 28 neighbours; last is coloured before this
// and pos). Tried last first, a for-init, top declarations in both orders,
// const/long/s32/unsigned last, a count local (batch 61).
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
void fn_8002FFD4();
void DrawFilledRect(s16 x, s16 y, int z, u16 w, u16 h, const TextColor* color);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
double pow(double x, double y);
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
extern TextColor lbl_804D5C8C;
}

// The currency mark.
static char sCurrency[] = "\x83\x7B\x83\x8B";

MenuMoney::Strategy::Strategy(void* user, const MoneySpec* spec, MenuMoney* menu, int a, int money) {
    fn_3_5530(&mInput, 0, money, a, 6);
    mUser = user;
    mMenu = menu;
    mDigitSize = spec->mDigitSize;
    mDigitCount = spec->mDigitCount;
    mOnOk = spec->mOnOk;
    mOnCancel = (int (*)(MenuMoney*, void*))spec->mOnCancel;
}

int MenuMoney::Strategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        fn_80029D18(0x10);
        if (mOnOk) {
            return mOnOk(mMenu, (CMyPlayer*)mUser);
        }
        return 1;
    }
    if (PadCancelHeld(pad)) {
        mResult = -1;
        fn_80029D18(3);
        if (mOnCancel) {
            return mOnCancel(mMenu, mUser);
        }
        return 1;
    }
    fn_3_554C(&mInput, pad);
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
    fn_8002FFD4();
    lbl_804D7CDC = (s16)mDigitSize << 4;
    lbl_804D7CE6 = 2;
    GXSetChanMatColor(4, lbl_804D5C8C);
    if (mInput.mCount > 10) {
        while (true) {
        }
    }
    int i = mInput.mCount - 1;
    int last = i;
    for (; i >= 0; i--) {
        char digit[0x18];
        FormatFullWidthNumber(mInput.mValue / (int)pow(10.0, i) % 10, digit);
        int y = pos.y;
        if (i == mInput.mCursor) {
            y -= (u32)mDigitSize >> 2;
        }
        PrintfFontText(pos.x + mDigitSize * (last - i), y, 0, digit);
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
