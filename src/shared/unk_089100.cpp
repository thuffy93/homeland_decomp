// The password entry (client): a message first (shown again for each
// retry), then the software keyboard, the text shown masked; calls back
// with the text, or on cancel. Placeholder names.
// NONMATCHING: draft.
#ifdef MODULE_SERVER
#include "server/unk_089100.h"
#endif
#include "types.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
u32 strlen(const char* s);
void fn_8001BCF4(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, char* text, int c,
                 int d);         // starts text entry (main.dol)
void fn_8001BF98(int port);      // ends it
void fn_8001C1EC(int a);
const char* fn_8001C28C();       // the text entered so far
void fn_800200D4(char* dst, int size, const char* src);
void fn_3_42EC(int message, int a, int b, void* user, void (*onClose)()); // a message box (MS_SHOW_MESSAGE)
extern int lbl_800E2EC0[];       // the messages, by retry (main.dol)
extern int lbl_804D966C;         // the retries
extern const char* lbl_804D9668; // the prompt
extern s16 lbl_804D58A8;         // text entry window position (main.dol)
extern s16 lbl_804D58AA;
extern u8 lbl_804D58B1;
extern u8 lbl_804D58B2;
extern u8 lbl_804D7639;
}

typedef void (*PasswordCallback)(void* user, int ok, const char* text);

// Placeholder names.
struct PasswordInput {
    /* 0x00 */ int mState; // 0 idle, 1 message, 2 waiting, 3 keyboard, 4 typing
    /* 0x04 */ FrameText* mText;
    /* 0x08 */ FrameText* mPrompt;
    /* 0x0C */ void* mUser;
    /* 0x10 */ PasswordCallback mCallback;
    /* 0x14 */ int mTries;
};

extern "C" {
void fn_3_89130(PasswordInput* in);
void fn_3_89258(PasswordInput* in);
void fn_3_892B4();
void fn_3_89308(PasswordInput* in);
void fn_3_89428(PasswordInput* in);
void fn_3_894B4(int result);
void fn_3_8957C(PasswordInput* in);
}

// The frames' closed flag.
static const u8 sClosed = 0x40;

static char sNone[] = "";
static char sMask[] = "\x81\x96";

static PasswordInput* sCurrent;

extern "C" PasswordInput* fn_3_89100(PasswordInput* in) {
    fn_3_89130(in);
    return in;
}

extern "C" void fn_3_89130(PasswordInput* in) {
    in->mState = 0;
    in->mText = 0;
    in->mPrompt = 0;
    in->mUser = 0;
    in->mCallback = 0;
    in->mTries = 0;
}

extern "C" void fn_3_89150(PasswordInput* in) {
    switch (in->mState) {
    case 1:
        fn_3_89258(in);
        break;
    case 3:
        fn_3_89308(in);
        break;
    case 4:
        fn_3_89428(in);
        break;
    }
}

extern "C" void fn_3_891A8(PasswordInput* in, void* user, PasswordCallback callback) {
    sCurrent = in;
    if (in->mText) {
        while (true) {
        }
    }
    fn_3_89130(in);
    in->mUser = user;
    in->mCallback = callback;
    in->mState = 1;
}

extern "C" void fn_3_8920C(PasswordInput* in, void* user, PasswordCallback callback) {
    fn_3_89130(in);
    in->mUser = user;
    in->mCallback = callback;
    in->mState = 3;
}

extern "C" void fn_3_89258(PasswordInput* in) {
    fn_3_42EC(lbl_800E2EC0[in->mTries], 0, 0, in, fn_3_892B4);
    in->mState = 2;
}

extern "C" void fn_3_892B4() {
    int max = lbl_804D966C;
    sCurrent->mTries++;
    if (sCurrent->mTries < max) {
        sCurrent->mState = 1;
    } else {
        sCurrent->mTries = 0;
        sCurrent->mState = 3;
    }
}

extern "C" void fn_3_89308(PasswordInput* in) {
    fn_3_8957C(in);
    fn_8001BCF4(0x100, 0, 0, fn_3_894B4, 2, 0, -1, 3);
    lbl_804D58B2 = 0;
    fn_8001C1EC(0);
    lbl_804D58A8 = 10;
    lbl_804D58AA = 0x78;
    lbl_804D7639 = 1;
    lbl_804D58B1 = 0;
    in->mPrompt = new FrameText(10, 0x50, 1, 1, lbl_804D9668);
    in->mText = new FrameText(10, 0x10E, 0x250, 0x14, sNone);
    in->mState = 4;
}

extern "C" void fn_3_89428(PasswordInput* in) {
    u32 n = strlen(fn_8001C28C());
    if (n > 0x40) {
        n = 0x40;
    }
    char text[0x41];
    for (int i = 0; i < (int)n; i += 2) {
        memcpy(text + i, sMask, 2);
    }
    text[n] = 0;
    in->mText->SetCode((int)text);
}

extern "C" void fn_3_894B4(int result) {
    char text[0x101] = {0};
    if (result == 2) {
        fn_800200D4(text, 0x101, fn_8001C28C());
    }
    sCurrent->mCallback(sCurrent->mUser, result == 2 ? 1 : 0, text);
    sCurrent->mState = 0;
    fn_3_8957C(sCurrent);
    fn_8001BF98(0);
}

extern "C" void fn_3_8957C(PasswordInput* in) {
    if (in->mPrompt) {
        ((u8*)in->mPrompt)[2] |= sClosed;
        in->mPrompt = 0;
    }
    if (in->mText) {
        ((u8*)in->mText)[2] |= sClosed;
        in->mText = 0;
    }
}
