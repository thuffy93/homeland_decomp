// FrameDialog (client and server): the one message box. A text (or, as a form, the
// three network settings) waits out a delay, then shows a blinking mark
// and closes on any button, or closes by itself after a time; closing
// calls back. Placeholder names.
#ifdef MODULE_SERVER
#define lbl_3_rodata_34F0 lbl_4_rodata_3AE0 // link-all: the server name (tools/linkall/map_nowhere.py)
#endif
#ifdef MODULE_SERVER
#define lbl_3_rodata_3C14 lbl_4_rodata_4204 // link-all: the server name (tools/linkall/map_nowhere.py)
#endif
#include "types.h"
#ifdef MODULE_SERVER
#include "server/FrameDialog.h"
#endif
#include "game/RelFrame.h"
#include "game/main/Pad.h"
#include "game/common.h"

struct TexRect;
extern "C" {
int sprintf(char* s, const char* format, ...);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
u32 strlen(const char* s);
int TextWindowHeight(const char* text, int size); // a text's height (main.dol)
int TextWindowWidth(const char* text);           // its width
void InitFrameCentered(Frame* frame, int a, u16 width, u16 height);
void SetPadMode(int a, PlayerPad* pad);
void SetScreenProjection();
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int count, int a, TextColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D();
extern TextColor lbl_804D5C8C;
extern const TexRect lbl_800F47C8; // the wait mark
extern const char* lbl_804D9694;   // the guidance texts (main.dol)
extern const char* lbl_804D9698;
extern const char* lbl_804D969C;
extern const char* lbl_804D96A0;
extern const char* const lbl_3_rodata_3C14[]; // the error kinds (12 bytes each)
extern const char* const lbl_3_rodata_34F0[]; // the error places (16 bytes each)
}

typedef void (*DialogCallback)(void* ctx);

// The frames' flags.
// The default delay; MsConnect passes it by its label (MS_ANNOUNCE_TITLE).
#ifdef MODULE_SERVER
#define sDelay lbl_4_rodata_98E8
#else
#define sDelay lbl_3_rodata_92F8
#endif
extern "C" const int sDelay[1] = {0x2D};
static const u8 sShownFlag[1] = {0x01};
static const TextColor sMarkColor = {0x80, 0x80, 0x80, 0x80};
static const u8 sClosed = 0x40;

class FrameDialog : Frame { // private: its RTTI lists no base
public:
    FrameDialog();
    virtual ~FrameDialog();
    virtual void Update();
    virtual void Draw();
    void SetText(const char* text, int a);
    void SetForm(u8 a, u8 b, const char* c); // server
    void DrawMark();
    void Close();

    /* 0x18 */ u8 mForm; // the network settings form
    /* 0x1C */ const char* mValues[3];
    /* 0x28 */ int m28;
    /* 0x2C */ s16 mDelay; // before buttons are taken
    /* 0x2E */ s16 mTimer;
    /* 0x30 */ u8 mMode;   // 0 closed by a button, 1 by time
    /* 0x34 */ void* mContext;
    /* 0x38 */ DialogCallback mCallback;
};

static char sLabel0[20] = "\x83\x6c\x83\x62\x83\x67\x82\xc5\x82\xda\x82\xa4\x82\xaf\x82\xf1\x81\x46";
static char sLabel1[20] = "\x82\xa9\x82\xdd\x82\xb3\x82\xdc\x83\x76\x83\x8c\x83\x43\x81\x46";
static const char* sLabels[2] = {sLabel0, sLabel1};
#ifdef MODULE_SERVER
// The form's values: "can", "cannot".
static char sCan[12] = "\x82\xc5\x82\xab\x82\xdc\x82\xb7";
static char sCannot[12] = "\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1";
static const char* sAbility[2] = {sCan, sCannot};
#endif
static char sNewline[] = "\n";
static PlayerPad sPad = {0};
static char sIpLabel[16] = "\x82\x68\x82\x6f\x83\x41\x83\x68\x83\x8c\x83\x58\x81\x46";

static char sText[0x200];
static u8 sOpen;

FrameDialog::FrameDialog() {
    if (sOpen) {
        while (true) {
        }
    }
    sOpen = 1;
    mForm = 0;
}

FrameDialog::~FrameDialog() {
    sOpen = 0;
}

extern "C" FrameDialog* OpenMessageDialog(const char* text, int a, int delay, void* ctx, DialogCallback callback) {
    FrameDialog* d = new FrameDialog();
    d->SetText(text, a);
    d->mDelay = delay;
    d->mTimer = 0;
    d->mMode = 0;
    d->mContext = ctx;
    d->mCallback = callback;
    InitFrameCentered((Frame*)d, 0, TextWindowWidth(sText), TextWindowHeight(sText, 0x14));
    ((u8*)d)[2] |= sShownFlag[0];
    return d;
}

#ifdef MODULE_SERVER
// The network settings form: two yes/no values and a text.
extern "C" FrameDialog* OpenFormDialog(u8 a, u8 b, const char* c, void* ctx, DialogCallback callback) {
    FrameDialog* d = new FrameDialog();
    d->SetForm(a, b, c);
    d->mDelay = 0x2D;
    d->mTimer = 0;
    d->mMode = 0;
    d->mContext = ctx;
    d->mCallback = callback;
    InitFrameCentered((Frame*)d, 0, 0x15A, 0x52);
    ((u8*)d)[2] |= sShownFlag[0];
    return d;
}

void FrameDialog::SetForm(u8 a, u8 b, const char* c) {
    mValues[0] = sAbility[a ? 0 : 1];
    mValues[1] = sAbility[b ? 0 : 1];
    mValues[2] = c;
    mForm = 1;
}
#endif

// The guidance for an error: its code, kind and place.
extern "C" void ShowErrorGuidance(int unused, int code, int kind, int place, void* ctx, DialogCallback callback) {
    sprintf(sText, lbl_804D9694);
    sprintf(sText + strlen(sText), lbl_804D9698, code);
    if (kind != 0xFF) {
        strcat(sText, sNewline);
        if ((u8)kind >= 0xF) {
            while (true) {
            }
        }
        const char* s = lbl_3_rodata_3C14[kind * 3];
        sprintf(sText + strlen(sText), lbl_804D969C, s);
    }
    if (place != 0xFF) {
        strcat(sText, sNewline);
        if ((u32)place >= 0x3C) {
            while (true) {
            }
        }
        const char* s = lbl_3_rodata_34F0[place * 4];
        sprintf(sText + strlen(sText), lbl_804D96A0, s);
    }
    OpenMessageDialog(sText, 0, sDelay[0], ctx, callback);
}

void FrameDialog::SetText(const char* text, int a) {
    strcpy(sText, text);
    m28 = a;
}

void FrameDialog::Update() {
    switch (mMode) {
    case 0:
        if (mDelay > 0) {
            mDelay--;
        } else if (PadButtonsHeld(&sPad, 0xFFFFFFFF)) {
            Close();
            SetPadMode(1, &sPad);
        }
        break;
    case 1:
        mTimer--;
        if (mTimer <= 0) {
            Close();
        }
        break;
    }
}

void FrameDialog::Draw() {
    BeginDraw();
    if (mForm) {
        DrawText(8, 8, sLabels[0], lbl_804D5C8C, 0x14);
        DrawText(8, 0x1F, sLabels[1], lbl_804D5C8C, 0x14);
        DrawText(8, 0x36, sIpLabel, lbl_804D5C8C, 0x14);
        DrawText(0xC6, 8, mValues[0], lbl_804D5C8C, 0x14);
        DrawText(0xC6, 0x1F, mValues[1], lbl_804D5C8C, 0x14);
        DrawText(0xC6, 0x36, mValues[2], lbl_804D5C8C, 0x14);
    } else {
        DrawText(8, 8, sText, lbl_804D5C8C, 0x14);
    }
    DrawMark();
}

void FrameDialog::DrawMark() {
    if (mMode == 0 && mDelay <= 0) {
        int x = mX + (mRight - mX) / 2 - 8;
        int y = mBottom;
        SetScreenProjection();
        Setup2DTexturedTinted();
        TextColor color = sMarkColor;
        BeginTexQuadsColored(1, 3, color);
        int at = y + mTimer / 6;
        EmitTexQuadS16(&lbl_800F47C8, x - 0xC, at - 0xC, x + 0xC, at + 0xC, 0);
        EndPrims2D();
        if (++mTimer > 0x12) {
            mTimer = 0;
        }
    }
}

void FrameDialog::Close() {
    if (mCallback) {
        mCallback(mContext);
    }
    ((u8*)this)[2] |= sClosed;
}
