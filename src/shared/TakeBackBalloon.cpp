// TakeBackBalloon (client and alone): the shared balloon drawn at a fixed
// spot on the screen (gTakeBackBalloon, drawn as a draw task), a Balloon
// with lines 50 characters wide. Placeholder names.
// Matching (alone and client).
#include "types.h"

#ifdef MODULE_ALONE
// Alone's copy defines the citizens' names first (the client's has them
// in a unit of their own, CitizenNames).
#include "alone/CitizenNames.h"
#include "shared/CitizenNames.inc"
#endif

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

#include "game/CCreature.h"
#include "game/common.h"
#include "game/RelFrame.h"
#ifdef MODULE_ALONE
#include "alone/TakeBackBalloon.h"
#endif

// The box and the wait mark.
static const TextColor sBoxColor = {0xB4, 0xB4, 0xB4, 0x5A};
static const TextColor sMarkColor = {0x80, 0x80, 0x80, 0x80};

struct TexRect;
extern "C" {
char* strcpy(char* dst, const char* src);
void SetScreenProjection();
void Setup2DColoredDepth();
void Setup2DTexturedTinted();
void SetupScreenFont();
void BeginTexQuadsColored(int count, int a, TextColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D();
int TextPixelWidth(const char* text); // its width
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetTevOp(int stage, int mode);
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetChanMatColor(int chan, TextColor color);
int BalloonLinesInUse(Balloon* b);
void DrawBalloonFrame(int x, int y, u32 w, u32 h, u8 tail, const TextColor* color, int tabW, int tabH, u32 tailX);
extern s16 gFontGlyphSize; // text size (main.dol)
extern s16 gFontLineSpacing;
extern TextColor gTextColorBlack; // the text colours (main.dol)
extern TextColor gTextColorBlue;
extern TextColor gTextColorMagenta;
extern const TexRect kRectNextArrow; // the wait mark
}

class TakeBackBalloon : public Balloon {
public:
    TakeBackBalloon() {}

    // All inline, Draw written first: the original emits Line and LogLine
    // after DrawTakeBackBalloon (their first use) and the rest after
    // __sinit, Draw ahead of SetLineChar.

    virtual void Draw(CCreature* owner, int height) {}
    virtual void SetLineChar(int line, int i, char c) { mWideLines[line][i] = c; }
    virtual void SetLine(int line, const char* text) { strcpy(mWideLines[line], text); }
    virtual s16 Width() { return 0x32; }
    virtual char* Line(int line) { return mWideLines[line]; }
    virtual void SetLogChar(int line, int i, char c) { mWideLog[line][i] = c; }
    virtual s16 LogWidth() { return 0x32; }
    virtual char* LogLine(int line) { return mWideLog[line]; }
    virtual char* Buffer() { return mWideBuffer; }
    virtual s16 BufferSize() { return 0x96; }

    /* 0x1A4 */ char mWideLines[3][0x33];
    /* 0x23D */ char mWideLog[3][0x33];
    /* 0x2D6 */ char mWideBuffer[0x96];
    /* 0x36C */ u8 unk36C[8];
};

extern "C" TakeBackBalloon gTakeBackBalloon;

// Sets the text colour.
static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// Draws it (a draw task).
extern "C" void DrawTakeBackBalloon(TakeBackBalloon* b) {
    SetScreenProjection();
    Setup2DColoredDepth();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    Setup2DColoredDepth();
    BalloonLinesInUse(b);
    int logs = 0;
    for (int i = 0; i < 3; i++) {
        if (b->LogLine(i)[0]) {
            logs++;
        }
    }
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    int width = 0;
    int lines;
    for (lines = 0; lines < 3; lines++) {
        if (!b->Line(lines)[0]) {
            break;
        }
        int w = TextPixelWidth(b->Line(lines));
        if (width < w) {
            width = w;
        }
    }
    logs = 0;
    for (int i = 0; i < 3; i++) {
        char* l = b->LogLine(i);
        if (l[0]) {
            int w = TextPixelWidth(l);
            if (width < w) {
                width = w;
            }
            logs++;
        }
    }
    f32 boxW = 500.0f;
    f32 left = 62.0f;
    f32 top = 324.0f;
    f32 height = 92.0f;
    f32 textX = 70.0f;
    f32 nameY = 314.0f;
    int nameW = 0;
    int nameH = 0;
    if (b->mName[0]) {
        gFontGlyphSize = 0x100;
        gFontLineSpacing = 2;
        nameW = TextPixelWidth(b->mName) + 0x10;
        nameH = 0x11;
        if ((f32)nameW > boxW) {
            boxW = nameW + 8;
        }
    }
    if (b->mShown || logs) {
        DrawBalloonFrame(left, top, boxW, height, 0, &sBoxColor, nameW, nameH, 0x10);
    }
    SetupScreenFont();
    SetColor(gTextColorBlack);
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    for (int i = 0; i < lines; i++) {
        PrintfFontText(textX, 332.0f + i * 0x16, 0, b->Line(i));
    }
    SetColor(gTextColorMagenta);
    int i;
    int k = b->mLogPos;
    for (i = 0; i < logs;) {
        char* l = b->LogLine(k);
        if (l[0]) {
            PrintfFontText(textX, 332.0f + i * 0x16, 0, l);
            i++;
        }
        k = (k + 1) % 3;
    }
    if (b->mName[0] && (b->mShown || logs + lines != 0)) {
        SetupScreenFont();
        SetColor(gTextColorBlue);
        gFontGlyphSize = 0x100;
        gFontLineSpacing = 2;
        PrintfFontText(textX, nameY, 0, b->mName);
    }
    if (b->mShown && (b->mFlags & 1) && b->mMode == 0) {
        f32 bx = left + boxW / 2.0f;
        f32 by = top + ((lines + logs) * 0x16 + 0x10);
        SetScreenProjection();
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, sMarkColor);
        EmitTexQuadS16(&kRectNextArrow, (s16)(bx - 12.0f), (s16)((by - 12.0f) + b->mBlinkFrame), (s16)(12.0f + bx),
                    (s16)((12.0f + by) + b->mBlinkFrame), 0);
        EndPrims2D();
    }
}

extern "C" {
TakeBackBalloon gTakeBackBalloon;
}
