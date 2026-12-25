// The number menu (client and alone): a signed number typed a digit at a
// time, the edited digit marked by a box; NumberInput, the digit entry it
// and the money menu edit. Placeholder names.
#include "types.h"

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};

#ifdef MODULE_ALONE
#include "alone/MenuNumber_Strategy.h"
#endif
#include "game/MenuNumber.h"
#include "game/main/Pad.h"
#include "game/common.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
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

// Whether the button (bit) auto-repeats this frame.
static inline u8 PadRepeat(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mRepeat >> bit) & 1 : 0;
}

extern "C" void InitNumberInput(NumberInput* in, int min, int max, int value, int count) {
    in->mMin = min;
    in->mMax = max;
    in->mValue = value;
    in->mCount = count;
    in->mCursor = 0;
}

extern "C" void UpdateNumberInput(NumberInput* in, PlayerPad* pad) {
    int old = in->mValue;
    if (PadRepeat(pad, 24)) {
        if (in->mCursor < (int)in->mCount - 1) {
            PlaySystemSound(4);
            in->mCursor++;
        }
    } else if (PadRepeat(pad, 25)) {
        if (in->mCursor > 0) {
            PlaySystemSound(4);
            in->mCursor--;
        }
    } else if (PadRepeat(pad, 27)) {
        in->mValue = in->mValue + pow(10.0, in->mCursor);
        if (in->mValue > in->mMax) {
            in->mValue = in->mMax;
        }
    } else if (PadRepeat(pad, 26)) {
        in->mValue = in->mValue - pow(10.0, in->mCursor);
        if (in->mValue < in->mMin) {
            in->mValue = in->mMin;
        }
    }
    if (in->mValue != old) {
        PlaySystemSound(4);
    }
}

MenuNumber::Strategy::Strategy(void* user, const NumberSpec* spec, MenuNumber* menu) {
    InitNumberInput(&mInput, spec->mMin, spec->mMax, spec->mValue, spec->mDigits);
    mUser = user;
    mMenu = menu;
    mFontSize = spec->mFontSize;
    mWidth = spec->mWidth;
    mOnOk = spec->mOnOk;
    mOnCancel = spec->mOnCancel;
}

int MenuNumber::Strategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        PlaySystemSound(0x10);
        if (mOnOk) {
            return mOnOk(mMenu, (CMyPlayer*)mUser);
        }
        return 1;
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        if (mOnCancel) {
            return mOnCancel(mMenu, (CMyPlayer*)mUser);
        }
        return 1;
    }
    UpdateNumberInput(&mInput, pad);
    return 0;
}

void MenuNumber::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    static const TextColor sCursor = {0xFF, 0x64, 0x64, 0xC8};
    TextColor cursor = sCursor;
    Setup2DColoredDepth();
    DrawFilledRect(pos.x + 0.45f * (f32)(int)(mFontSize * (mInput.mCount - mInput.mCursor)), pos.y, 0,
                0.5f * mFontSize, mFontSize, &cursor);
    SetupScreenFont();
    gFontGlyphSize = (s16)mFontSize << 4;
    gFontLineSpacing = 2;
    GXSetChanMatColor(4, gTextColorBlack);
    if (mInput.mCount > 10) {
        while (true) {
        }
    }
    char text[0x10];
    int value = mMenu->mStrategy.mInput.mValue;
    u32 n = value;
    if (value < 0) {
        n = -value;
        text[0] = '-';
    } else {
        text[0] = ' ';
    }
    sprintf(text + 1, "%*d", mInput.mCount, n % (u32)pow(10.0, (int)mInput.mCount));
    PrintfFontText(pos.x, pos.y, 0, text);
}

int MenuNumber::Strategy::Close() {
    mResult = -3;
    return mOnCancel(mMenu, (CMyPlayer*)mUser);
}

MenuNumber::MenuNumber(const MenuPoint& pos, void* user, MenuStack* stack, const NumberSpec* spec)
    : Menu(stack), mStrategy(user, spec, this) {
    MenuPoint size(spec->mWidth * spec->mFontSize + 0x10, spec->mFontSize + 0x10);
    mFrame = new MenuFrame(pos, size, this, &mStrategy, spec->mFontSize);
    Show();
}

MenuNumber::~MenuNumber() {}
