// main.dol 0x8002CBA0-0x8002D31C: the loading screen: a progress text and
// three lamps that light up as the load advances. Names are guesses.
#include "game/main/Frame.h"

// Texture coordinates of an icon in the 2D sheet.
struct TexRect {
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;

    TexRect& operator=(const TexRect& o) {
        u0 = o.u0;
        v0 = o.v0;
        u1 = o.u1;
        v1 = o.v1;
        return *this;
    }
};

// An icon size.
struct IconSize {
    s16 w;
    s16 h;
};

// A screen position.
struct IconPos {
    s16 x;
    s16 y;
};

extern "C" {
char* strcpy(char* dst, const char* src);
void GXSetChanMatColor(u32 chan, TextColor color);
void GXSetTevOp(int stage, int mode);
// Text (Font.cpp).
int TextPixelWidth(const char* text); // width
void PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void SetFontBlendMode(int a);
extern TextColor gTextColorWhite;
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
// 2D drawing (unk_8002EF60).
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EndPrims2D();
void EmitTexQuadS16(const TexRect* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags);
void SetScreenProjection();
void SetupScreenFont();

void ResetLoadingScreen();
void DrawLoadingLamps(s16 x, s16 y);
int LoadingProgressPercent();
void SetLoadingText(const char* text);
}

int GetModeIndex();

extern const char* const gMsgPleaseWait; // NoticeTexts

// Icon texture coordinates (Font.cpp's .rodata).
extern const TexRect kRectLoadingArrow;
extern const TexRect kRectLoadingDisc;
extern const TexRect kRectLoadingConsole;
extern const TexRect kRectLoadingMemoryCard;
extern const TexRect kRectLoadingNetwork;

// The total of each kind of load.
int gLoadingTotals[22] = {
    0,   0x20E, 0x20E, 0x1E0, 0x1E0, 0x20E, 0xFD,  0x1CB, 0x2E3, 0xFC, 0x105,
    0xFC, 0x1CB, 0x111, 0x135, 0x112, 0x110, 0x134, 0x110, 4,    9,     0x16,
};

int gLoadingScreenKind; // kind of load (0: none)
int gLoadingDone; // done
int gLoadingTotal; // total
int gLoadingDoneLimit; // limit of done (0: none)
int gLoadingScreenStyle; // style
u8 gLoadingScreenFrame;  // frame counter
char gLoadingText[0x8C];

extern "C" void ResetLoadingScreen() {
    gLoadingScreenKind = 0;
    gLoadingDone = 0;
    gLoadingTotal = 0;
    gLoadingDoneLimit = 0;
    SetLoadingText(gMsgPleaseWait);
    gLoadingScreenStyle = 0;
    gLoadingScreenFrame = 0;
}

extern "C" void TickLoadingScreen() {
    gLoadingScreenFrame++;
}

extern "C" void DrawLoadingScreen() {
    if (gLoadingScreenKind == 0) {
        return;
    }
    SetScreenProjection();
    SetupScreenFont();
    TextColor color = gTextColorWhite;
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    GXSetChanMatColor(4, color);
    SetFontBlendMode(0);
    int x = (640 - TextPixelWidth(gLoadingText)) / 2;
    PrintfFontText(x, 0x140, 0, gLoadingText);
    DrawLoadingLamps(x, 0x166);
}

extern "C" void DrawLoadingLamps(s16 x, s16 y) {
    IconSize lamp = {24, 32};
    IconSize size0 = {32, 32};
    IconSize size1 = {40, 40};
    IconSize size1b = {40, 40};
    IconSize size2 = {48, 56};
    IconSize leftSize;
    IconSize rightSize;
    int level;
    int i;
    if (LoadingProgressPercent() >= 100) {
        level = 3;
    } else {
        level = LoadingProgressPercent() / 33;
        if (level >= 3) {
            level = 2;
        }
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 3);
    TextColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    TextColor grey = {0x40, 0x40, 0x40, 0xFF};
    TexRect rect;
    switch (gLoadingScreenStyle) {
    case 0:
        rect = kRectLoadingDisc;
        leftSize.w = size0.w;
        leftSize.h = size0.h;
        break;
    case 1:
        rect = kRectLoadingConsole;
        leftSize.w = size1.w;
        leftSize.h = size1.h;
        break;
    case 2:
        rect = kRectLoadingNetwork;
        leftSize.w = size2.w;
        leftSize.h = size2.h;
        break;
    }
    IconPos pos = {0, 0};
    pos.x = 272 - leftSize.w;
    pos.y = y + (32 - leftSize.h) / 2;
    BeginTexQuadsColored(1, 3, white);
    EmitTexQuadS16(&rect, pos.x, pos.y, pos.x + leftSize.w, pos.y + leftSize.h, 0);
    EndPrims2D();

    TexRect rect2;
    switch (gLoadingScreenStyle) {
    case 0:
    case 2:
        rect2 = kRectLoadingConsole;
        rightSize.w = size1.w;
        rightSize.h = size1.h;
        break;
    case 1:
        rect2 = kRectLoadingMemoryCard;
        rightSize.w = size1b.w;
        rightSize.h = size1b.h;
        break;
    }
    IconPos pos2 = {368, 0};
    pos2.y = y + (32 - rightSize.h) / 2;
    BeginTexQuadsColored(1, 3, white);
    EmitTexQuadS16(&rect2, pos2.x, pos2.y, pos2.x + rightSize.w, pos2.y + rightSize.h, 0);
    EndPrims2D();

    IconPos pos3 = {0, 0};
    pos3.x = 272 - lamp.w;
    pos3.y = y + (32 - lamp.h) / 2;
    for (i = 0; i < 3; i++) {
        u8 states[4][3] = {{1, 0, 0}, {1, 1, 0}, {1, 1, 1}, {2, 2, 2}};
        u8 state = gLoadingScreenKind == 0x15 ? states[2][i] : states[level][i];
        switch (state) {
        case 0:
            BeginTexQuadsColored(1, 3, grey);
            break;
        case 1:
            if (gLoadingScreenFrame % 13 <= 10) {
                BeginTexQuadsColored(1, 3, white);
            } else {
                BeginTexQuadsColored(1, 3, grey);
            }
            break;
        case 2:
            BeginTexQuadsColored(1, 3, white);
            break;
        }
        int lx = 284 + i * 24;
        EmitTexQuadS16(&kRectLoadingArrow, lx, pos3.y, lx + lamp.w, pos3.y + lamp.h, 0);
        EndPrims2D();
    }
}

// The load's progress in percent.
extern "C" int LoadingProgressPercent() {
    f32 p = 1.0 + 100.0f * ((f32)gLoadingDone / (f32)gLoadingTotal);
    return (int)((int)p > 100 ? 100.0f : p);
}

// Starts a load of the given kind.
extern "C" void StartLoadingScreen(int kind) {
    ResetLoadingScreen();
    gLoadingScreenKind = kind;
    int total = gLoadingTotals[kind];
    gLoadingDoneLimit = 0;
    gLoadingTotal = total;
    if (kind == 0x15) {
        gLoadingDone = total;
    }
}

extern "C" void EndLoadingScreen() {
    ResetLoadingScreen();
}

extern "C" void AddLoadingProgress(int n) {
    gLoadingDone += n;
    if (gLoadingDoneLimit > 0L && gLoadingDone > gLoadingDoneLimit) {
        gLoadingDone = gLoadingDoneLimit;
    }
}

extern "C" void SetLoadingText(const char* text) {
    strcpy(gLoadingText, text);
}

extern "C" void SetLoadingScreenStyle(int style) {
    if (style != 2 || GetModeIndex() != 1) {
        gLoadingScreenStyle = style;
    }
}

