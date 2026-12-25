// A creature's speech balloon on the god's map (server): the client's
// Balloon::Draw in 2D. The text shrinks with the distance from the cursor
// (320 within 100 pixels, down to 192 at 350 and beyond, never under 128;
// 320 while the creature's zone has an event), the box is tinted by the
// creature's condition, then the lines and the log are drawn. Names are
// placeholders.
// Shapes the original's code shows: lineH, line and logCount are declared
// first (their save registers follow that order); the size is the client's
// near/far lerp (Balloon.cpp DrawBalloonsAround) with the heights as locals, which
// keeps the -128 load after the clamp; the kind is compared signed (cmpwi on
// the halfword), as elsewhere in the project.
#include "types.h"
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"

extern "C" {
void GodMapToScreen(const Vec2* pos, ScreenPos* out); // a map point on the screen (GodMapScreen)
int BalloonLinesInUse(Balloon* b);                        // its line count (the server's Balloon)
u16 ClampBalloonToScreen(f32* x, f32* y, u8* visible);       // keeps a point on the screen
void DrawBalloonFrame(int x, int y, u32 width, u32 height, u8 tail, const TextColor* color, int tabW, int tabH,
               int tailX);                        // draws the box
int TextPixelWidth(const char* text);                // a text's width
void SetScreenProjection(void);
void Setup2DColoredDepth(void);
void Setup2DTexturedTinted(void);
void SetupScreenFont(void);
void GXSetTevOp(int stage, int mode);
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetChanMatColor(int chan, TextColor color);
void PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
double __frsqrte(double);
extern s16 gFontGlyphSize; // the text size
extern TextColor gTextColorBlack;
extern TextColor gTextColorMagenta;
}
int HurtLevel(SCreature* c);

static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

static inline f32 Min(f32 limit, f32 v) {
    return v < limit ? v : limit;
}

static inline f32 Max(f32 limit, f32 v) {
    return v > limit ? v : limit;
}

void DrawMapBalloon(Balloon* b, const Vec2* pos, SCreature* owner) {
    int lineH;
    int line;
    int logCount;
    ScreenPos cursor;
    ((GodState*)gActingList.mHandler.mState)->GetCursor(&cursor);
    Vec2 cursorF = Vec2(cursor.x, cursor.y);
    GodMapToScreen(&cursorF, &cursor);
    Vec2 p = *pos;
    ScreenPos at;
    GodMapToScreen(&p, &at);
    f32 dx = __fabs(cursor.x - at.x);
    f32 dy = __fabs(cursor.y - at.y);
    f32 dist = SqrtF(dx * dx + dy * dy);
    f32 nearH = 320.0f;
    f32 farH = 192.0f;
    f32 t = Max(0.0f, Min(1.0f, (dist - 100.0f) / 250.0f));
    f32 size = nearH + t * (farH - nearH);
    SZone* zone = owner->mZone;
    if (zone != 0 && ((GodZone*)zone)->mEventOn != 0) {
        size = nearH;
    }
    if (size < 128.0f) {
        size = 128.0f;
    }
    int height = size;
    b->mShownHeight = height;
    gFontGlyphSize = height;
    SetScreenProjection();
    Setup2DColoredDepth();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    Setup2DColoredDepth();
    int lines = BalloonLinesInUse(b);
    int logs = 0;
    for (int i = 0; i < 3; i++) {
        if (b->mLog[i][0]) {
            logs++;
        }
    }
    int h;
    if (logs + lines != 0) {
        if (b->mShownHeight != 0) {
            if (b->mShownHeight / 4 == height / 4) {
                b->mShownHeight = height;
            } else {
                b->mShownHeight = height > b->mShownHeight ? b->mShownHeight + 2 : b->mShownHeight - 2;
            }
        } else {
            b->mShownHeight = height;
        }
        h = b->mShownHeight;
    } else {
        h = height;
        b->mShownHeight = 0;
    }
    gFontGlyphSize = h - 32;
    int rows = (h - 32) / 16;
    int width = 0;
    for (line = 0; line < 3; line++) {
        if (!b->mLines[line][0]) {
            break;
        }
        int w = TextPixelWidth(b->mLines[line]);
        if (width < w) {
            width = w;
        }
    }
    logCount = 0;
    for (int i = 0; i < 3; i++) {
        if (b->mLog[i][0]) {
            int w = TextPixelWidth(b->mLog[i]);
            if (width < w) {
                width = w;
            }
            logCount++;
        }
    }
    u8 visible;
    f32 sx = at.x;
    f32 sy = at.y;
    ClampBalloonToScreen(&sx, &sy, &visible);
    lineH = rows + 2;
    f32 bx = at.x;
    f32 by = at.y;
    bx -= rows * 2;
    by -= lineH * 3;
    sx = bx;
    sy = by;
    int boxW = width < rows * 5 ? rows * 5 : width;
    f32 boxWidth = boxW + 16;
    int shown = line + logCount;
    f32 boxHeight = shown * lineH + 16;
    u16 edges = ClampBalloonToScreen(&bx, &by, &visible);
    f32 left = bx;
    f32 top = by;
    if (b->mShown || logCount != 0) {
        static const TextColor grey = {0xB4, 0xB4, 0xB4, 0x5A};
        TextColor other = {0xB4, 0xB4, 0x6E, 0x5A};
        static const TextColor red = {0xB4, 0x5A, 0x5A, 0x5A};
        static const TextColor green = {0x64, 0xB4, 0x64, 0x5A};
        TextColor color;
        if ((int)owner->mModelId == 0x249) {
            color = green;
        } else {
            switch (HurtLevel(owner)) {
            case 0:
                color = grey;
                break;
            case 1:
                color = other;
                break;
            case 2:
                color = red;
                break;
            }
        }
        int tailX;
        if (edges & 4) {
            tailX = 16;
        } else if (edges & 8) {
            tailX = sx > bx ? 16.0f + (sx - bx) : 16.0f;
        } else {
            tailX = 16;
        }
        u32 boxH = boxHeight;
        u32 boxWW = boxWidth;
        DrawBalloonFrame((int)(left - 8.0f), (int)(top - 8.0f), boxWW, boxH, 0, &color, 0, 0, tailX);
    }
    SetupScreenFont();
    GXSetChanMatColor(4, gTextColorBlack);
    gFontGlyphSize = h - 32;
    for (int i = 0; i < line; i++) {
        PrintfFontText(left, top + i * lineH, 0, b->mLines[i]);
    }
    GXSetChanMatColor(4, gTextColorMagenta);
    for (int i = 0, k = b->mLogPos; i < logCount;) {
        if (b->mLog[k][0]) {
            PrintfFontText(left, top + i * lineH, 0, b->mLog[k]);
            i++;
        }
        k = (k + 1) % 3;
    }
    SetScreenProjection();
    Setup2DColoredDepth();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 0);
}
