// The IP address entry (client and alone): " a . b . c . d  OK" with the
// field under the cursor bracketed; a byte is typed with a MenuNumber.
// Calls back with the address, or on cancel. Placeholder names.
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
IpInput* ConstructIpInput(IpInput* in);
void ResetIpInput(IpInput* in);
void OpenIpInputFrames(IpInput* in);
void EditIpInput(IpInput* in);
void OpenIpByteMenu(IpInput* in);
void AcceptIpInput(IpInput* in);
void CancelIpInput(IpInput* in);
void CloseIpInputFrames(IpInput* in);
int OnIpByteEntered(MenuNumber* menu, IpInput* in);
int OnIpByteCancel(MenuNumber* menu, IpInput* in);
}

// The frames' closed flag.
static const u8 sClosed = 0x40;

static char sNone[] = "";
static char sFormat[] = " %3d . %3d . %3d . %3d  \x8c\x88\x92\xe8 ";
static NumberSpec sByte = {0x14, 3, 0, 0xFF, 0, 3, (int (*)(MenuNumber*, CMyPlayer*))OnIpByteEntered,
                           (int (*)(Menu*, CMyPlayer*))OnIpByteCancel};

// A MenuPoint copied as a plain struct (RelMenu.h's has a copy constructor).
struct PlainPoint {
    u16 x;
    u16 y;
};
struct BytePoint : PlainPoint {
    BytePoint(u16 ax, u16 ay) {
        x = ax;
        y = ay;
    }
};
// Where each byte's number menu opens.
static BytePoint sBytePos[4] = {BytePoint(10, 0xA0), BytePoint(0x41, 0xA0), BytePoint(0x76, 0xA0),
                                BytePoint(0xAD, 0xA0)};

static inline u8 PadHeld(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (lbl_8030A138[pad->mPort].mButtons >> bit) & 1 : 0;
}

extern "C" IpInput* ConstructIpInput(IpInput* in) {
    ResetIpInput(in);
    return in;
}

extern "C" void ResetIpInput(IpInput* in) {
    in->mState = 0;
    in->mText = 0;
    in->mTitle = 0;
    in->mTitleText = 0;
    memset(in->mAddress, 0, 4);
    in->mUser = 0;
    in->mCallback = 0;
}

extern "C" void StartIpInput(IpInput* in, const char* title, u32 address, void* user, IpInputCallback callback) {
    if (in->mText) {
        while (true) {
        }
    }
    ResetIpInput(in);
    in->mTitleText = title;
    in->mAddress[0] = address >> 24;
    in->mAddress[1] = address >> 16;
    in->mAddress[2] = address >> 8;
    in->mAddress[3] = address;
    in->mUser = user;
    in->mCallback = callback;
    in->mState = 1;
}

extern "C" void UpdateIpInput(IpInput* in) {
    switch (in->mState) {
    case 1:
        OpenIpInputFrames(in);
        break;
    case 2:
        EditIpInput(in);
        break;
    case 3:
        OpenIpByteMenu(in);
        break;
    }
}

extern "C" void OpenIpInputFrames(IpInput* in) {
    if (!in->mTitle) {
        in->mTitle = new FrameText(10, 0x50, 1, 1, in->mTitleText);
    }
    if (!in->mText) {
        in->mText = new FrameText(10, 0x78, 0x64, 0x14, sNone);
        in->mTitle->SetAutoSize(1);
    }
    in->mState = 2;
}

extern "C" void EditIpInput(IpInput* in) {
    PlayerPad pad = {0};
    if (PadConfirmHeld(&pad)) {
        if (in->mCursor == 4) {
            AcceptIpInput(in);
        } else {
            in->mState = 3;
        }
        return;
    }
    if (PadCancelHeld(&pad)) {
        CancelIpInput(in);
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

extern "C" void OpenIpByteMenu(IpInput* in) {
    if (in->mCursor < 0 || in->mCursor > 3) {
        while (true) {
        }
    }
    sByte.mValue = in->mAddress[in->mCursor];
    MenuStack* stack = MenuStackForPlayer(0);
    new MenuNumber((const MenuPoint&)sBytePos[in->mCursor], in, stack, &sByte);
    in->mState = 4;
}

extern "C" int OnIpByteEntered(MenuNumber* menu, IpInput* in) {
    in->mAddress[in->mCursor] = menu->mStrategy.mInput.mValue;
    in->mState = 1;
    return 1;
}

extern "C" int OnIpByteCancel(MenuNumber* menu, IpInput* in) {
    in->mState = 1;
    return 1;
}

extern "C" void AcceptIpInput(IpInput* in) {
    in->mCallback(in->mUser, 1,
                  in->mAddress[0] << 24 | in->mAddress[1] << 16 | in->mAddress[2] << 8 | in->mAddress[3]);
    in->mState = 0;
    CloseIpInputFrames(in);
}

extern "C" void CancelIpInput(IpInput* in) {
    in->mCallback(in->mUser, 0, 0);
    in->mState = 0;
    CloseIpInputFrames(in);
}

extern "C" void CloseIpInputFrames(IpInput* in) {
    if (in->mTitle) {
        ((u8*)in->mTitle)[2] |= sClosed;
        in->mTitle = 0;
    }
    if (in->mText) {
        ((u8*)in->mText)[2] |= sClosed;
        in->mText = 0;
    }
}
