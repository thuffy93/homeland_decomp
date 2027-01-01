// The password entry (client): a message first (shown again for each
// retry), then the software keyboard, the text shown masked; calls back
// with the text, or on cancel. Placeholder names.
#ifdef MODULE_SERVER
#include "server/PasswordEntry.h"
#endif
#include "types.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
u32 strlen(const char* s);
void OpenKtieEditor(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, char* text, int c,
                 int d);         // starts text entry (main.dol)
void CloseKtieEditorForPort(int port);      // ends it
void SetKtiePredictionEnabled(int a);
const char* GetKtieText();       // the text entered so far
void KtieTextToHalfWidth(char* dst, int size, const char* src);
void OpenMessageDialog(int message, int a, int b, void* user, void (*onClose)()); // a message box (MS_SHOW_MESSAGE)
extern int gPasswordMessages[];       // the messages, by retry (main.dol)
extern const int kPasswordTries;   // the retries
extern const char* gMsgEnterProviderPassword; // the prompt
extern s16 gKtieWindowX;         // text entry window position (main.dol)
extern s16 gKtieWindowY;
extern u8 gKtieWindowMovable;
extern u8 gKtieLearnsText;
extern u8 gKtieWindowPlaced;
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
void ResetPasswordInput(PasswordInput* in);
void ShowPasswordMessage(PasswordInput* in);
void OnPasswordMessageClosed();
void OpenPasswordKeyboard(PasswordInput* in);
void UpdatePasswordMask(PasswordInput* in);
void OnPasswordKeyboardDone(int result);
void ClosePasswordFrames(PasswordInput* in);
}

// The frames' closed flag.
static const u8 sClosed = 0x40;

static char sNone[] = "";
static char sMask[] = "\x81\x96";

static PasswordInput* sCurrent;

extern "C" PasswordInput* ConstructPasswordInput(PasswordInput* in) {
    ResetPasswordInput(in);
    return in;
}

extern "C" void ResetPasswordInput(PasswordInput* in) {
    in->mState = 0;
    in->mText = 0;
    in->mPrompt = 0;
    in->mUser = 0;
    in->mCallback = 0;
    in->mTries = 0;
}

extern "C" void UpdatePasswordInput(PasswordInput* in) {
    switch (in->mState) {
    case 1:
        ShowPasswordMessage(in);
        break;
    case 3:
        OpenPasswordKeyboard(in);
        break;
    case 4:
        UpdatePasswordMask(in);
        break;
    }
}

extern "C" void StartPasswordInput(PasswordInput* in, void* user, PasswordCallback callback) {
    sCurrent = in;
    if (in->mText) {
        while (true) {
        }
    }
    ResetPasswordInput(in);
    in->mUser = user;
    in->mCallback = callback;
    in->mState = 1;
}

extern "C" void RetryPasswordInput(PasswordInput* in, void* user, PasswordCallback callback) {
    ResetPasswordInput(in);
    in->mUser = user;
    in->mCallback = callback;
    in->mState = 3;
}

extern "C" void ShowPasswordMessage(PasswordInput* in) {
    OpenMessageDialog(gPasswordMessages[in->mTries], 0, 0, in, OnPasswordMessageClosed);
    in->mState = 2;
}

extern "C" void OnPasswordMessageClosed() {
    sCurrent->mTries++;
    if (sCurrent->mTries < kPasswordTries) {
        sCurrent->mState = 1;
    } else {
        sCurrent->mTries = 0;
        sCurrent->mState = 3;
    }
}

extern "C" void OpenPasswordKeyboard(PasswordInput* in) {
    ClosePasswordFrames(in);
    OpenKtieEditor(0x100, 0, 0, OnPasswordKeyboardDone, 2, 0, -1, 3);
    gKtieLearnsText = 0;
    SetKtiePredictionEnabled(0);
    gKtieWindowX = 10;
    gKtieWindowY = 0x78;
    gKtieWindowPlaced = 1;
    gKtieWindowMovable = 0;
    in->mPrompt = new FrameText(10, 0x50, 1, 1, gMsgEnterProviderPassword);
    in->mText = new FrameText(10, 0x10E, 0x250, 0x14, sNone);
    in->mState = 4;
}

extern "C" void UpdatePasswordMask(PasswordInput* in) {
    u32 n = strlen(GetKtieText());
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

extern "C" void OnPasswordKeyboardDone(int result) {
    char text[0x101] = {0};
    if (result == 2) {
        KtieTextToHalfWidth(text, 0x101, GetKtieText());
    }
    sCurrent->mCallback(sCurrent->mUser, result == 2 ? 1 : 0, text);
    sCurrent->mState = 0;
    ClosePasswordFrames(sCurrent);
    CloseKtieEditorForPort(0);
}

extern "C" void ClosePasswordFrames(PasswordInput* in) {
    if (in->mPrompt) {
        ((u8*)in->mPrompt)[2] |= sClosed;
        in->mPrompt = 0;
    }
    if (in->mText) {
        ((u8*)in->mText)[2] |= sClosed;
        in->mText = 0;
    }
}
