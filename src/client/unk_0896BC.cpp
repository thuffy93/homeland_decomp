// The IP address entry (client and alone): " a . b . c . d  OK" with the
// field under the cursor bracketed; a byte is typed with a MenuNumber.
// Calls back with the address, or on cancel. Placeholder names.
// NONMATCHING: the static initializer (99.4%): the first two points' x values
// (10 and 0x41) swap r4 and r5. Tried: MenuPoint's constructor and copy written
// in other ways, points made by an inline or a derived type, s16/u16/int
// arguments, a struct of four points, static/const/global, every GC compiler
// from 2.0 to 2.7.
#include "types.h"

#include "game/RelFrame.h"
#include "game/MenuNumber.h"
#include "game/main/Pad.h"
#include "game/common.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
void* memset(void* dst, int c, u32 n);
MenuStack* MenuStackForPlayer(int player);
}

typedef void (*IpInputCallback)(void* user, int ok, u32 address);

// Placeholder names.
struct IpInput {
    /* 0x00 */ int mState; // 0 idle, 1 open, 2 editing, 3 typing a byte, 4 in the number menu
    /* 0x04 */ FrameText* mText;
    /* 0x08 */ FrameText* mTitle;
    /* 0x0C */ const char* mTitleText;
    /* 0x10 */ u8 mAddress[4];
    /* 0x14 */ int mCursor; // 0-3 a byte, 4 OK
    /* 0x18 */ void* mUser;
    /* 0x1C */ IpInputCallback mCallback;
};

extern "C" {
IpInput* fn_3_896BC(IpInput* in);
void fn_3_896EC(IpInput* in);
void fn_3_89820(IpInput* in);
void fn_3_898D8(IpInput* in);
void fn_3_89AE8(IpInput* in);
void fn_3_89BC4(IpInput* in);
void fn_3_89C30(IpInput* in);
void fn_3_89C80(IpInput* in);
int fn_3_89B94(MenuNumber* menu, IpInput* in);
int fn_3_89BB4(MenuNumber* menu, IpInput* in);
}

// The frames' closed flag.
static const u8 sClosed = 0x40;

static char sNone[] = "";
static char sFormat[] = " %3d . %3d . %3d . %3d  \x8c\x88\x92\xe8 ";
static NumberSpec sByte = {0x14, 3, 0, 0xFF, 0, 3, (int (*)(MenuNumber*, CMyPlayer*))fn_3_89B94,
                           (int (*)(Menu*, CMyPlayer*))fn_3_89BB4};

static MenuPoint sBytePos[4] = {MenuPoint(10, 0xA0), MenuPoint(0x41, 0xA0), MenuPoint(0x76, 0xA0),
                                MenuPoint(0xAD, 0xA0)};

static inline u8 PadHeld(PlayerPad* pad, int bit) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> bit) & 1 : 0;
}

extern "C" IpInput* fn_3_896BC(IpInput* in) {
    fn_3_896EC(in);
    return in;
}

extern "C" void fn_3_896EC(IpInput* in) {
    in->mState = 0;
    in->mText = 0;
    in->mTitle = 0;
    in->mTitleText = 0;
    memset(in->mAddress, 0, 4);
    in->mUser = 0;
    in->mCallback = 0;
}

extern "C" void fn_3_89744(IpInput* in, const char* title, u32 address, void* user, IpInputCallback callback) {
    if (in->mText) {
        while (true) {
        }
    }
    fn_3_896EC(in);
    in->mTitleText = title;
    in->mAddress[0] = address >> 24;
    in->mAddress[1] = address >> 16;
    in->mAddress[2] = address >> 8;
    in->mAddress[3] = address;
    in->mUser = user;
    in->mCallback = callback;
    in->mState = 1;
}

extern "C" void fn_3_897C8(IpInput* in) {
    switch (in->mState) {
    case 1:
        fn_3_89820(in);
        break;
    case 2:
        fn_3_898D8(in);
        break;
    case 3:
        fn_3_89AE8(in);
        break;
    }
}

extern "C" void fn_3_89820(IpInput* in) {
    if (!in->mTitle) {
        in->mTitle = new FrameText(10, 0x50, 1, 1, in->mTitleText);
    }
    if (!in->mText) {
        in->mText = new FrameText(10, 0x78, 0x64, 0x14, sNone);
        in->mTitle->SetAutoSize(1);
    }
    in->mState = 2;
}

extern "C" void fn_3_898D8(IpInput* in) {
    PlayerPad pad = {0};
    if (PadConfirmHeld(&pad)) {
        if (in->mCursor == 4) {
            fn_3_89BC4(in);
        } else {
            in->mState = 3;
        }
        return;
    }
    if (PadCancelHeld(&pad)) {
        fn_3_89C30(in);
        return;
    }
    PadGetStatus(&pad);
    if (PadHeld(&pad, 0)) {
        if (in->mCursor > 0) {
            in->mCursor--;
        } else {
            in->mCursor = 4;
        }
    } else if (PadHeld(&pad, 1)) {
        if (in->mCursor < 4) {
            in->mCursor++;
        } else {
            in->mCursor = 0;
        }
    }
    char text[0x80];
    // The cursor's brackets, by field.
    static const u8 sBrackets[5][2] = {{0, 4}, {6, 10}, {12, 16}, {18, 22}, {23, 28}};
    sprintf(text, sFormat, in->mAddress[0], in->mAddress[1], in->mAddress[2], in->mAddress[3]);
    text[sBrackets[in->mCursor][0]] = '[';
    text[sBrackets[in->mCursor][1]] = ']';
    in->mText->SetCode((int)text);
}

extern "C" void fn_3_89AE8(IpInput* in) {
    if (in->mCursor < 0 || in->mCursor > 3) {
        while (true) {
        }
    }
    sByte.mValue = in->mAddress[in->mCursor];
    MenuStack* stack = MenuStackForPlayer(0);
    new MenuNumber(sBytePos[in->mCursor], in, stack, &sByte);
    in->mState = 4;
}

extern "C" int fn_3_89B94(MenuNumber* menu, IpInput* in) {
    in->mAddress[in->mCursor] = menu->mStrategy.mInput.mValue;
    in->mState = 1;
    return 1;
}

extern "C" int fn_3_89BB4(MenuNumber* menu, IpInput* in) {
    in->mState = 1;
    return 1;
}

extern "C" void fn_3_89BC4(IpInput* in) {
    in->mCallback(in->mUser, 1,
                  in->mAddress[0] << 24 | in->mAddress[1] << 16 | in->mAddress[2] << 8 | in->mAddress[3]);
    in->mState = 0;
    fn_3_89C80(in);
}

extern "C" void fn_3_89C30(IpInput* in) {
    in->mCallback(in->mUser, 0, 0);
    in->mState = 0;
    fn_3_89C80(in);
}

extern "C" void fn_3_89C80(IpInput* in) {
    if (in->mTitle) {
        ((u8*)in->mTitle)[2] |= sClosed;
        in->mTitle = 0;
    }
    if (in->mText) {
        ((u8*)in->mText)[2] |= sClosed;
        in->mText = 0;
    }
}
