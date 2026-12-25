// main.dol 0x8000D598-0x8000DAF0: the system message box, a window with a
// text that closes on a button press (type 0, with a blinking arrow), after
// a timeout (type 1) or when its owner closes it (type 2). A message only
// replaces one of lower or equal priority (3 never replaces 3). The REL
// sources call ShowConfirmMessageBox by address; other names are guesses.
#include "game/main/Frame.h"
#include "game/main/Pad.h"

typedef void (*MessageCallback)(void* arg);

extern "C" {
char* strcpy(char* dst, const char* src);
// Draws a window background (Frame.cpp).
void DrawWindowBack(int a, const TextColor& color, int style, const int* rect);
// Pad focus (pad.cpp).
void ClearPadInput(PlayerPad* pad);
void HoldPadFocus(PlayerPad* pad);
void ReleasePadFocus(PlayerPad* pad);
// Text (Font.cpp).
int TextPixelWidth(const char* text); // width
int TextLineCount(const char* text); // line count
void PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
// 2D drawing (unk_8002EF60).
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EndPrims2D();
void EmitTexQuadS16(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags);
void SetScreenProjection();
void SetupScreenFont();
void GXSetChanMatColor(u32 chan, TextColor color);
extern TextColor gTextColorBlack; // Font.cpp
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
extern u8 kRectNextArrow[]; // the arrow icon

void ResetMessageBox();
void OpenMessageBox(const char* text, int priority, int type, s16 timer, void* arg, MessageCallback cb);
void ShowMessageBox(const char* text, int priority, void* arg, MessageCallback cb);
void ShowConfirmMessageBox(const char* text, int priority, void* arg, MessageCallback cb);
void ShowTimedMessageBox(const char* text, int priority, s16 timer, void* arg, MessageCallback cb);
void UpdateMessageBox();
void DrawMessageBox();
void CloseMessageBox(int priority, u8 runCallback);
void RunMessageBoxCallback();
}

enum {
    TYPE_BUTTON,  // closes on any button
    TYPE_TIMEOUT, // closes when sTimer runs out
    TYPE_MANUAL,  // closed by its owner
};

static const TextColor sWindowColor = {0xEB, 0xEB, 0xEB, 0xE6};
static const TextColor sArrowColor = {0x80, 0x80, 0x80, 0x80};

static int sRect[4];
static char sText[0x104];
static PlayerPad sPad = {0, {0, 0, 0, 0, 0, 0, 5}};
static void* sArg;
static MessageCallback sCallback;
// Read by other units and the RELs (FrameNetWait), so global, under their
// address names.
s8 gMessageBoxShown; // a message is shown
long gMessageBoxPriority; // its priority; long, not int: see OpenMessageBox
static int sType;
static s16 sTimer; // the timeout, or the arrow's animation frame

static inline void SetTextSize(s16 size) {
    gFontGlyphSize = size << 4;
    gFontLineSpacing = 2;
}

// The text colour; a by-value argument built inside an inline gets its own
// stack slot (the order of the two temporaries in DrawMessageBox depends on it).
static inline void SetColor(const TextColor& c) {
    GXSetChanMatColor(4, c);
}

extern "C" void ResetMessageBox() {
    gMessageBoxShown = 0;
    gMessageBoxPriority = 0;
    sType = TYPE_MANUAL;
    sArg = 0;
    sCallback = 0;
}

extern "C" void OpenMessageBox(const char* text, int priority, int type, s16 timer, void* arg,
                            MessageCallback cb) {
    if (gMessageBoxPriority > priority || (gMessageBoxPriority == priority && priority == 3)) {
        return;
    }
    // The comparisons mix long (gMessageBoxPriority) and int, so mwcc's front end
    // doesn't share its load with this call (which reloads it).
    CloseMessageBox(gMessageBoxPriority, 1);
    if (type == TYPE_BUTTON) {
        HoldPadFocus(&sPad);
        ClearPadInput(&sPad);
    }
    strcpy(sText, text);
    gMessageBoxPriority = priority;
    sType = type;
    sTimer = timer;
    sArg = arg;
    sCallback = cb;
    gMessageBoxShown = 1;
    SetTextSize(20);
    int width = TextPixelWidth(sText) + 16;
    int x = (640 - width) / 2;
    int lines = TextLineCount(sText);
    sRect[0] = x;
    sRect[2] = x + width;
    sRect[1] = 200;
    sRect[3] = lines * 22 + 216;
}

extern "C" void ShowMessageBox(const char* text, int priority, void* arg, MessageCallback cb) {
    OpenMessageBox(text, priority, TYPE_MANUAL, 0, arg, cb);
}

extern "C" void ShowConfirmMessageBox(const char* text, int priority, void* arg, MessageCallback cb) {
    if (cb == 0) {
        while (true) {
        }
    }
    OpenMessageBox(text, priority, TYPE_BUTTON, 0, arg, cb);
}

extern "C" void ShowTimedMessageBox(const char* text, int priority, s16 timer, void* arg,
                            MessageCallback cb) {
    OpenMessageBox(text, priority, TYPE_TIMEOUT, timer, arg, cb);
}

extern "C" void UpdateMessageBox() {
    switch (sType) {
    case TYPE_BUTTON:
        if (PadButtonsHeld(&sPad, 0xFFFFFFFF)) {
            CloseMessageBox(gMessageBoxPriority, 1);
        }
        break;
    case TYPE_TIMEOUT:
        if (--sTimer <= 0) {
            CloseMessageBox(gMessageBoxPriority, 1);
        }
        break;
    }
}

extern "C" void DrawMessageBox() {
    if (!gMessageBoxShown) {
        return;
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    DrawWindowBack(0, sWindowColor, 0, sRect);
    SetupScreenFont();
    SetColor(gTextColorBlack);
    SetTextSize(20);
    PrintfFontText(sRect[0] + 8, sRect[1] + 8, 0, sText);
    if (sType == TYPE_BUTTON) {
        int x = sRect[0] + (sRect[2] - sRect[0]) / 2 - 8;
        int y = sRect[3] - 2;
        SetScreenProjection();
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, sArrowColor);
        int ay = y + sTimer / 6;
        EmitTexQuadS16(kRectNextArrow, x - 12, ay - 12, x + 12, ay + 12, 0);
        EndPrims2D();
        if (++sTimer > 18) {
            sTimer = 0;
        }
    }
}

extern "C" void CloseMessageBox(int priority, u8 runCallback) {
    if (gMessageBoxPriority == priority && gMessageBoxShown) {
        if (runCallback) {
            RunMessageBoxCallback();
        }
        if (sType == TYPE_BUTTON) {
            ClearPadInput(&sPad);
            ReleasePadFocus(&sPad);
        }
        ResetMessageBox();
    }
}

extern "C" void RunMessageBoxCallback() {
    if (sCallback) {
        sCallback(sArg);
    }
    sArg = 0;
    sCallback = 0;
}
