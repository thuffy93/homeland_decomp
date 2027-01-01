// The name and speech balloon over a creature: its text lines and log,
// typing a pending message out a character at a time (with the message's
// wait, speed and pause codes), and drawing it over the creature.
// Placeholder names. The server's copy (server Balloon.cpp) has no drawing,
// typing sounds or talk input: those are left out under MODULE_SERVER
// (include/server/Balloon.h maps the client names).
// What the original's code shows, for the next edit:
// - Register order follows the locals' declaration order: the lists that open
//   Draw, AddIcon and DrawBalloonsAround's points[] block are in the order that matches.
// - AddIcon and NextMessageChar re-read the character at every test, as with
//   opt_common_subs off; the rest of the file is compiled with it on (turning
//   it off for the whole file breaks six functions).
#include "types.h"

// The view the balloons are drawn with, set by the draw pass (after
// common.h's statics in .bss). Separate objects, not one struct: the
// original addresses them from the section base (...bss.0 + offset), which
// mwcc does for several pooled statics but not for one struct's members.
// The sUnk objects hold the layout; this file never reads them.
static u8 sUnk2C[0x25];
#ifdef MODULE_ALONE
#define lbl_3_bss_20F1 lbl_2_bss_19B9 // (used here before alone/Balloon.h)
#endif
#ifdef MODULE_SERVER
static u8 sUnk51;
#else
extern "C" {
u8 lbl_3_bss_20F1; // set by EventCommands.cpp (PsOn_029A); not read here
}
#endif
static f32 sProjection[7];
static f32 sViewport[6];
static u8 sUnk5C[4];
static f32 sUp[3];     // the camera's up vector
static f32 sPlane[4];  // through the eye, facing sideways
static f32 sPlaneD;    // the camera target's side of it
static u8 sUnk80[4];

#include "game/CCreature.h"
#include "game/Camera.h"
#include "game/NetMsg.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/Balloon.h"
#endif
#ifdef MODULE_SERVER
#include "server/Balloon.h"
#endif

// The head of the file's constants (see CCreature.cpp): a header colour
// pair, an action parameter and a table this file never reads.
// (Not in the server's copy.)
#ifndef MODULE_SERVER
static const u32 sHeaderColors[4] = {0xEBEBEBE6, 0x10101010, 0, 0};
static const u32 sReflectParam[2] = {6, 0};
static const u32 sUnkTable[116] = {
    0x1EC, 0x1EC, 0x1EC, 0x34, 0x1, 0x20, 0x1, 0x1EC,
    0x1, 0x1, 0x1, 0x1, 0x1, 0x2, 0xC, 0xC,
    0x2, 0x4, 0x4, 0x2, 0x2, 0x6, 0x18, 0x80,
    0x84, 0x4, 0x4, 0x2, 0xC, 0x2, 0x4, 0x8,
    0x4C, 0x4, 0x6, 0x80, 0x1C, 0x1C, 0x4, 0x4,
    0x8, 0x8, 0x4, 0xC, 0x2, 0x4, 0x2, 0x2,
    0x2, 0x8, 0x8, 0x8, 0x4, 0x4, 0x2, 0x2,
    0x10, 0x1EC, 0x10, 0x1EC, 0xC, 0x2, 0x4, 0x2E,
    0x2, 0x2E, 0x2, 0xC, 0x2, 0x4, 0x2, 0x4,
    0x8, 0x10, 0x8, 0xC, 0x2, 0x2, 0x4, 0x4,
    0x2, 0x2, 0x2, 0x4, 0x8, 0x8, 0x4, 0x8,
    0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x82, 0x4, 0x4, 0x20, 0x4, 0x1, 0x6, 0x4,
    0x1, 0x1, 0x1EC, 0x1070108, 0x109010A, 0x112012F, 0x1300140, 0xFFFF0000,
    0x1070108, 0x109010A, 0x12F0130, 0x140FFFF,
};
#endif

extern "C" {
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strcat(char* dst, const char* src);
unsigned long strlen(const char* s);
void* memcpy(void* dst, const void* src, unsigned long n);

void ResetBalloon(Balloon* b);
void ClearBalloonLines(Balloon* b);
void ClearBalloonLog(Balloon* b);
void ShowBalloonMessageNow(Balloon* b, const char* message);
void AddBalloonLogText(Balloon* b, const char* text);
void DropOldestBalloonLogLine(Balloon* b);
void FinishBalloonTyping(Balloon* b);
void TypeBalloonMessage(Balloon* b, CCreature* owner);
void UpdateBalloonTalkInput(Balloon* b, CCreature* owner);
void SetBalloonWaiting(Balloon* b, u8 on);
void SetBalloonSkippable(Balloon* b, u8 on);
u8 IsBalloonCharAudible(Balloon* b, u16 c);
u32 BalloonLinesInUse(Balloon* b);
int BalloonLineLength(Balloon* b, int line);
void HideEmptyBalloon(Balloon* b);
u16 ApplyKanaMark(u16 c, u16 mark); // a character with a voicing mark (main.dol)
u8 IsEventTalkFast(CCreature* player);
void PlayBalloonTextSound();
void PlayBalloonTextSoundAt(const Vec3* pos, u8 a);
extern u16 gFocusedCreatureId; // the creature in focus (Creature_2.cpp)
#ifndef MODULE_SERVER // (not in the server's copy)
u8 gBalloonDistanceScaling = 1; // set by a server message too (PsOn_0299, EventCommands.cpp)
#endif
}

extern CCreature* gLocalPlayer;

// The mFlags bits, loaded from memory (their definitions follow later).
extern const u16 sTyping;
extern const u16 sFlag2;

// A Shift-JIS lead byte, a control code (0xFD, 0xFE) or a whole character.
static inline bool IsLead(int c) {
    return ((u16)c >= 0x81 && (u16)c <= 0x9F) || ((u16)c >= 0xE0 && (u16)c <= 0xEF) || (u16)c == 0xFD ||
           (u16)c == 0xFE || (u16)c >= 0x100;
}

Balloon::Balloon() {
    ResetBalloon(this);
}

extern "C" void ResetBalloon(Balloon* b) {
    b->mLogPos = 0;
    b->mShown = 0;
    b->mName[0] = 0;
    ClearBalloonLines(b);
    ClearBalloonLog(b);
    char* buf = b->Buffer();
    buf[0] = 0;
    b->mPending = 0;
    b->mMode = 2;
    b->mFlags = 0;
    b->mInputDelay = 0;
    b->mPageTimer = 0;
    b->mShownHeight = 0;
    b->mShowTimer = 0;
    b->mWidth = b->Width();
}

s16 Balloon::Width() {
    return 30;
}

char* Balloon::Buffer() {
    return mBuffer;
}

void Balloon::Clear() {
    mLogPos = 0;
    mShown = 0;
    ClearBalloonLines(this);
    ClearBalloonLog(this);
    char* buf = Buffer();
    buf[0] = 0;
    mPending = 0;
    mMode = 2;
    mFlags = 0;
    mInputDelay = 0;
    mPageTimer = 0;
    mShowTimer = 0;
}

// Empties the lines.
extern "C" void ClearBalloonLines(Balloon* b) {
    for (int i = 0; i < 3; i++) {
        b->SetLineChar(i, 0, 0);
    }
    b->mRestart = 0;
}

void Balloon::SetLineChar(int line, int i, char c) {
    mLines[line][i] = c;
}

// Inline, as TakeBackBalloon's are: the original emits Line and LogLine after
// the first function that uses each: Draw, or in the server's copy (which has
// no Draw) AddIcon and AddBalloonLogText.
inline void Balloon::SetLine(int line, const char* text) {
    strcpy(mLines[line], text);
}

inline char* Balloon::Line(int line) {
    return mLines[line];
}

inline char* Balloon::LogLine(int line) {
    return mLog[line];
}

#include "game/RelFrame.h"

// The characters typing makes no sound for.
static const u16 sSilent[7] = {0x8164, 0x8142, 0x8145, 0x8149, 0x8148, '\r', '\n'};
#ifndef MODULE_SERVER // (not in the server's copy)
// The balloon colours: by side, and for the wait mark.
static const TextColor sColorNeutral = {0xB4, 0xB4, 0xB4, 0x5A};
static const TextColor sColorEnemy = {0xB4, 0xB4, 0x6E, 0x5A};
static const TextColor sColorOther = {0xB4, 0x5A, 0x5A, 0x5A};
static const TextColor sColorAlly = {0x64, 0xB4, 0x64, 0x5A};
static const TextColor sColorMark = {0x80, 0x80, 0x80, 0x80};
#endif
// The screen edges a point was outside (loaded from memory). Weak, so that
// the code addresses them by symbol (as the original does) though they are
// defined above it.
#ifndef MODULE_SERVER // (the server defines them with the left edge)
__declspec(weak) extern const u16 sEdgeTop = 1;
__declspec(weak) extern const u16 sEdgeBottom = 2;
__declspec(weak) extern const u16 sEdgeRight = 8;
#endif

struct TexRect;
extern "C" {
void SetScreenProjection();
void Setup2DColoredDepth();
void Setup2DTexturedTinted();
void SetupScreenFont();
void BeginTexQuadsColored(int count, int a, TextColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D();
int TextPixelWidth(const char* text); // its width
int PrintfFontText(s16 x, int y, int color, const char* format, ...);
void GXSetTevOp(int stage, int mode);
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetChanMatColor(int chan, TextColor color);
void GXProject(f32 x, f32 y, f32 z, const f32 mtx[3][4], const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void PSVECScale(const void* src, void* dst, f32 scale);
u8 WearsAreaCostume(CCreature* c);
int HurtLook(CCreature* c); // its side: 0 neutral, 1 enemy, 2 other
u16 ClampBalloonToScreen(f32* x, f32* y, u8* visible);
extern s16 gFontGlyphSize; // text size (main.dol)
extern s16 gFontLineSpacing;
extern TextColor gTextColorBlack; // the text colours (main.dol)
extern TextColor gTextColorTeal;
extern TextColor gTextColorBlue;
extern TextColor gTextColorMagenta;
extern const TexRect kRectNextArrow; // the wait mark
}
extern f32 gTFHViewMtx[3][4];
extern "C" void DrawBalloonFrame(int x, int y, int w, int h, bool tail, const TextColor* color, int tabW, int tabH,
                          u32 tailX);
#define CAM(T, off) (*(T*)((u8*)&gCamera + CAM_OFS(off)))
#ifndef MODULE_SERVER // (not in the server's copy)
// (as TakeBackBalloon.cpp has it)
static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

void Balloon::Draw(CCreature* owner, int height) {
    int line;
    int logCount;
    int rows;
    int lineH;
    int textH;
    int width;
    SetScreenProjection();
    Setup2DColoredDepth();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    Setup2DColoredDepth();
    int lines = BalloonLinesInUse(this);
    int logs = 0;
    for (int i = 0; i < 3; i++) {
        if (LogLine(i)[0]) {
            logs++;
        }
    }
    int h;
    if (logs + lines != 0) {
        if (mShownHeight != 0) {
            if (mShownHeight / 4 == height / 4) {
                mShownHeight = height;
            } else {
                mShownHeight = height > mShownHeight ? mShownHeight + 2 : mShownHeight - 2;
            }
        } else {
            mShownHeight = height;
        }
        h = mShownHeight;
    } else {
        h = height;
        mShownHeight = 0;
    }
    rows = (h - 32) / 16;
    int nameSize = (0.5f + 0.8f * (h - 32)) / 16.0f;
    if (nameSize < 4) {
        nameSize = 4;
    }
    gFontGlyphSize = h - 32;
    width = 0;
    for (line = 0; line < 3; line++) {
        if (!Line(line)[0]) {
            break;
        }
        int w = TextPixelWidth(Line(line));
        if (width < w) {
            width = w;
        }
    }
    logCount = 0;
    for (int i = 0; i < 3; i++) {
        char* l = LogLine(i);
        if (l[0]) {
            int w = TextPixelWidth(l);
            if (width < w) {
                width = w;
            }
            logCount++;
        }
    }
    f32 sx;
    f32 sy;
    f32 sz;
    GXProject(mPos18[0], mPos18[1], mPos18[2], gTFHViewMtx, sProjection, sViewport, &sx, &sy, &sz);
    u8 visible = 1;
    u16 off = ClampBalloonToScreen(&sx, &sy, &visible);
    u8 behind = 0;
    if (off) {
        f32 side = mPos18[0] * sPlane[0] + mPos18[1] * sPlane[1] + mPos18[2] * sPlane[2] +
                   sPlane[3];
        if ((sPlaneD <= 0.0f && side > 0.0f) || (sPlaneD >= 0.0f && side < 0.0f)) {
            behind = 1;
        }
    }
    Vec3 up;
    PSVECScale(sUp, &up, mHeight);
    f32 bx;
    f32 by;
    f32 bz;
    if (!behind) {
        GXProject(mPos[0] + up.x, mPos[1] + up.y, mPos[2] + up.z, gTFHViewMtx, sProjection, sViewport,
                  &bx, &by, &bz);
    } else {
        GXProject(mPos[0] + up.x, mPos[1] + up.y, up.z + CAM(f32, 0x130), gTFHViewMtx, sProjection,
                  sViewport, &bx, &by, &bz);
    }
    f32 left;
    f32 top;
    int boxW = width < rows * 5 ? rows * 5 : width;
    f32 boxWidth = boxW + 16;
    lineH = rows + 2;
    int shown = line + logCount;
    textH = shown * lineH + 16;
    f32 boxHeight = textH;
    int tabW = 0;
    int tabH = 0;
    bx -= rows * 2;
    by -= lineH * 3;
    sx = bx;
    sy = by;
    if (!mHideName && mName[0]) {
        gFontGlyphSize = (s16)nameSize * 16;
        gFontLineSpacing = 2;
        tabW = TextPixelWidth(mName) + 16;
        tabH = nameSize + 1;
        if (tabW > boxWidth) {
            boxWidth = tabW + 8;
        }
    }
    f32 mid = 304.0f;
    if (bx > mid) {
        bx = bx - rows * (5.0f * ((bx - mid) / 320.0f));
    }
    visible = 1;
    u16 edges = ClampBalloonToScreen(&bx, &by, &visible);
    u16 offScreen = edges;
    f32 inner = boxHeight - 16.0f;
    if (by < 38.0f) {
        by = 38.0f;
        edges |= sEdgeTop;
    } else if (by + inner > 440.0f) {
        by = 440.0f - inner;
        edges |= sEdgeBottom;
    }
    if (bx < 16.0f) {
        bx = 16.0f;
    } else if (-16.0f + bx > 624.0f) {
        bx = 640.0f;
        edges |= sEdgeRight;
    }
    u8 right = 0;
    if ((left = bx) > mid) {
        right = 1;
    }
    if (offScreen) {
        tabH = 0;
        tabW = 0;
    }
    if (left + boxWidth - 16.0f > 624.0f) {
        left = 16.0f + (624.0f - boxWidth);
    }
    top = by;
    if (mShown || logCount != 0) {
        TextColor other = sColorEnemy;
        TextColor color;
        if ((int)owner->mModelId == 0x249) {
            color = sColorAlly;
        } else if ((int)owner->mModelId == 8 && WearsAreaCostume(owner)) {
            color = sColorAlly;
        } else {
            switch (HurtLook(owner)) {
            case 0:
                color = sColorNeutral;
                break;
            case 1:
                color = other;
                break;
            case 2:
                color = sColorOther;
                break;
            }
        }
        int tailX;
        if (right) {
            tailX = sx > bx ? 16.0f + (sx - bx) : 16.0f;
        } else if (edges & 4) {
            tailX = 16;
        } else if (edges & 8) {
            tailX = sx > bx ? 16.0f + (sx - bx) : 16.0f;
        } else {
            tailX = 16;
        }
        DrawBalloonFrame((int)(left - 8.0f), (int)(top - 8.0f), (u32)boxWidth, (u32)boxHeight,
                         visible && !offScreen && line < 3, &color, tabW, tabH, tailX);
    }
    SetupScreenFont();
    if ((int)owner->mModelId == 8 && WearsAreaCostume(owner)) {
        SetColor(gTextColorTeal);
    } else {
        SetColor(gTextColorBlack);
    }
    gFontGlyphSize = h - 32;
    for (int i = 0; i < line; i++) {
        PrintfFontText(left, top + i * lineH, 0, Line(i));
    }
    SetColor(gTextColorMagenta);
    for (int i = 0, k = mLogPos; i < logCount;) {
        char* l = LogLine(k);
        if (l[0]) {
            PrintfFontText(left, top + i * lineH, 0, l);
            i++;
        }
        k = (k + 1) % 3;
    }
    if (mName[0] && (mShown || logCount + line != 0) && !mHideName && !offScreen) {
        SetupScreenFont();
        SetColor(gTextColorBlue);
        gFontGlyphSize = nameSize * 16;
        PrintfFontText(left, top - nameSize - 2.0f, 0, mName);
    }
    if (mShown && (mFlags & 1) && mMode == 0) {
        bx = (left - 8.0f) + boxWidth / 2.0f;
        by = (top - 8.0f) + textH;
        SetScreenProjection();
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, sColorMark);
        EmitTexQuadS16(&kRectNextArrow, bx - 12.0f, (by - 12.0f) + mBlinkFrame, 12.0f + bx, (12.0f + by) + mBlinkFrame, 0);
        EndPrims2D();
    }
}
#endif

// The balloon frame's pieces (main.dol).
extern "C" {
extern const TexRect kRectBalloonTopLeft; // top left
extern const TexRect kRectBalloonTopRight; // top right
extern const TexRect kRectBalloonBottomLeft; // bottom left
extern const TexRect kRectBalloonBottomRight; // bottom right
extern const TexRect kRectBalloonTop; // top
extern const TexRect kRectBalloonBottom; // bottom
extern const TexRect kRectBalloonLeft; // left
extern const TexRect kRectBalloonRight; // right
extern const TexRect kRectBalloonTail; // the tail
extern const TexRect kRectBalloonInside; // inside
}

// The balloon's frame, with the name's tab on top and the tail below.
extern "C" void DrawBalloonFrame(int x, int y, int w, int h, bool tail, const TextColor* color, int tabW, int tabH,
                          u32 tailX) {
    int count = 9;
    if (tail) {
        count = 10;
    }
    if (tabW > 0 && tabH > 0) {
        count += 5;
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    BeginTexQuadsColored(count, 3, *color);
    if (tabW <= 0 || tabH <= 0) {
        EmitTexQuadS16(&kRectBalloonTopLeft, x, y, x + 8, y + 8, 0);
    }
    int right = x + w;
    int innerRight;
    EmitTexQuadS16(&kRectBalloonTop, x + 8, y, innerRight = right - 8, y + 8, 0);
    EmitTexQuadS16(&kRectBalloonTopRight, innerRight, y, right, y + 8, 0);
    int bottom = y + h;
    int innerBottom;
    EmitTexQuadS16(&kRectBalloonLeft, x, y + 8, x + 8, innerBottom = bottom - 8, 0);
    EmitTexQuadS16(&kRectBalloonInside, x + 8, y + 8, innerRight, innerBottom, 0);
    EmitTexQuadS16(&kRectBalloonRight, innerRight, y + 8, right, innerBottom, 0);
    EmitTexQuadS16(&kRectBalloonBottomLeft, x, innerBottom, x + 8, bottom, 0);
    EmitTexQuadS16(&kRectBalloonBottom, x + 8, innerBottom, innerRight, bottom, 0);
    EmitTexQuadS16(&kRectBalloonBottomRight, innerRight, innerBottom, right, bottom, 0);
    if (tabW > 0 && tabH > 0) {
        int top;
        int edge;
        int tabBottom = y + 3;
        top = tabBottom - tabH;
        edge = top + 8;
        EmitTexQuadS16(&kRectBalloonTopLeft, x, top, x + 8, edge, 0);
        int tabRight = x + tabW;
        int tabInner;
        EmitTexQuadS16(&kRectBalloonTop, x + 8, top, tabInner = tabRight - 8, edge, 0);
        EmitTexQuadS16(&kRectBalloonTopRight, tabInner, top, tabRight, edge, 0);
        EmitTexQuadS16(&kRectBalloonLeft, x, edge, x + 8, y + 8, 0);
        EmitTexQuadS16(&kRectBalloonInside, x + 8, edge, tabInner, tabBottom, 0);
        EmitTexQuadS16(&kRectBalloonRight, tabInner, edge, tabRight, tabBottom, 0);
    }
    if (tail) {
        if (tailX > w - 32) {
            tailX = w - 32;
        }
        int tx = x + tailX;
        EmitTexQuadS16(&kRectBalloonTail, tx, bottom - 4, tx + 0x18, bottom + 0xC, 0);
    }
    EndPrims2D();
}

// Counts down the shown time and the log's, blinks the wait mark, and
// types on.
extern "C" void UpdateBalloonTimers(Balloon* b, CCreature* owner) {
    if (b->mShown && !b->mPending && b->mShowTimer > 0 && --b->mShowTimer <= 0) {
        ClearBalloonLines(b);
        b->mLogPos = 0;
        ClearBalloonLog(b);
        HideEmptyBalloon(b);
    }
    if (b->mLogTimer > 0 && --b->mLogTimer <= 0) {
        DropOldestBalloonLogLine(b);
        b->mLogTimer = 300;
    }
    if (b->mShown && (b->mFlags & 1)) {
        if (--b->mBlink < 0) {
            b->mBlink = 6;
            if (++b->mBlinkFrame > 2) {
                b->mBlinkFrame = 0;
            }
        }
    }
    TypeBalloonMessage(b, owner);
}

struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

// Updates every creature's balloon.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" void UpdateAllBalloons() {
    for (ObjectRange r = ObjectRange(&gCamera); r.mCur < r.mEnd;) {
        CCreature* c = *r.mCur;
        r.Next();
        UpdateBalloonTimers(c->GetBalloon(), c);
    }
}
#endif

extern "C" {
void PSMTXInverse(const f32 src[3][4], f32 inv[3][4]);
void PSMTXMultVecSR(const f32 m[3][4], const void* src, void* dst);
void GXSetProjection(const f32 m[4][4], int type);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* viewport);
void qsort(void* base, unsigned long n, unsigned long size, int (*compare)(const f32*, const f32*));
double sin(double x);
double cos(double x);
int CompareBalloonDistance(const f32* a, const f32* b); // sorts farthest first
extern u8 gEventSceneOn; // the camera is free (placeholder)
}
struct Plane;
void MakePlane(Plane* out, const Vec3* a, const Vec3* b, const Vec3* c); // the plane through three points (Geometry002CAC.cpp)
extern f32 gTFHProjMtx[4][4];
extern int gTFHProjection;


// The balloons drawn at most: the array sizes the frame (0x110 bytes less
// in the alone copy).
#ifdef MODULE_ALONE
enum { kMaxBalloons = 48 };
#else
enum { kMaxBalloons = 65 };
#endif

// A balloon to draw, by its distance.
struct BalloonEntry {
    f32 mDistance;
    Balloon* mBalloon;
    CCreature* mOwner;
    f32 mHeight;
};

#ifndef MODULE_SERVER // (not in the server's copy)
// The square root of a positive value (the caller checks).
static inline f32 SqrtF(f32 x) {
    double guess = __frsqrte((double)x);
    guess = 0.5 * guess * (3.0 - guess * guess * x);
    guess = 0.5 * guess * (3.0 - guess * guess * x);
    guess = 0.5 * guess * (3.0 - guess * guess * x);
    volatile f32 y = (f32)(x * guess);
    return y;
}

// (as server GodBalloon.cpp has them)
static inline f32 Min(f32 limit, f32 v) {
    return v < limit ? v : limit;
}

static inline f32 Max(f32 limit, f32 v) {
    return v > limit ? v : limit;
}
#endif

// Draws the balloons of the creatures around a point, farthest first:
// names only within range, balloons higher the farther they are.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" void DrawBalloonsAround(f32 x, f32 z, f32 range, f32 nearHeight, f32 farHeight) {
    BalloonEntry entries[kMaxBalloons];
    int count = 0;
    for (ObjectRange r = ObjectRange(&gCamera); r.mCur < r.mEnd;) {
        CCreature* c = *r.mCur;
        r.Next();
        BalloonEntry* e = &entries[count];
        if (!c->FieldCheckA()) {
            continue;
        }
        e->mBalloon = c->GetBalloon();
        f32 dx = x - c->mPos.x;
        f32 dz = z - c->mPos.y;
        double ax = __fabs(dx);
        double az = __fabs(dz);
        dx = ax;
        dz = az;
        f32 d = dx * dx + dz * dz;
        if (d > 0.0f) {
            d = SqrtF(d);
        }
        e->mDistance = d;
        e->mBalloon->mHideName = e->mDistance > range ? 1 : 0;
        e->mOwner = c;
        if (e->mBalloon->mHideName) {
            e->mHeight = e->mBalloon->mShownHeight = gBalloonDistanceScaling ? 128.0f : nearHeight;
        } else {
            f32 t = Max(0.0f, Min(1.0f, (e->mDistance - 10.0f) / range));
            f32 h = nearHeight + t * (farHeight - nearHeight);
            if (h < 128.0f) {
                h = 128.0f;
            }
            e->mHeight = h;
        }
        count++;
    }
    if (count > 1) {
        qsort(entries, count, sizeof(BalloonEntry), CompareBalloonDistance);
    }
    f32 inverse[3][4];
    PSMTXInverse(gTFHViewMtx, inverse);
    struct {
        f32 x, y, z;
    } up = {0.0f, 1.0f, 0.0f};
    PSMTXMultVecSR(inverse, &up, sUp);
    GXSetProjection(gTFHProjMtx, gTFHProjection);
    GXGetProjectionv(sProjection);
    GXGetViewportv(sViewport);
    SetScreenProjection();
    Vec3 points[3]; // the eye, beside it, above it
    Camera* cam = &gCamera;
    points[0].x = cam->mFollow.mCur.mFocus.x;
    points[0].y = cam->mFollow.mCur.mFocus.y;
    points[0].z = cam->mFollow.mCur.mFocus.z;
    f32 yaw = cam->mFollow.mRoll;
    if (yaw > 0.0f) {
        yaw = 90.0f + yaw;
    } else {
        yaw = yaw - 90.0f;
    }
    while (yaw < 0.0f) {
        yaw += 360.0f;
    }
    while (yaw > 360.0f) {
        yaw -= 360.0f;
    }
    f32 sn;
    f32 cs;
    f32 angle = 6.2831855f * -yaw / 360.0f;
    sn = sin(angle);
    cs = cos(angle);
    points[1].x = points[0].x + 10.0f * sn;
    points[1].y = points[0].y;
    points[1].z = points[0].z + 10.0f * cs;
    points[2].x = points[0].x;
    points[2].y = points[0].y + 100.0f;
    points[2].z = points[0].z;
    MakePlane((Plane*)sPlane, &points[0], &points[1], &points[2]);
    sPlaneD = sPlane[0] * cam->mFollow.mCur.mTarget.x + sPlane[1] * cam->mFollow.mCur.mTarget.y +
              sPlane[2] * cam->mFollow.mCur.mTarget.z + sPlane[3];
    for (int i = 0; i < count; i++) {
        entries[i].mBalloon->Draw(entries[i].mOwner, (int)entries[i].mHeight);
    }
}
#endif

// The draw pass: around the local player (or the free camera's target).
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" void DrawAllBalloons() {
    f32 x;
    f32 z;
    f32 range;
    f32 nearHeight;
    f32 farHeight;
    if (gEventSceneOn) {
        range = 50.0f;
        x = CAM(f32, 0x134);
        z = CAM(f32, 0x13C);
        if (gBalloonDistanceScaling) {
            nearHeight = 320.0f;
            farHeight = 192.0f;
        } else {
            farHeight = 320.0f;
            nearHeight = farHeight;
        }
    } else {
        x = gLocalPlayer->mPos.x;
        z = gLocalPlayer->mPos.y;
        if (((u8*)gLocalPlayer->V4C())[5] == 8) {
            range = 100.0f;
        } else {
            range = 50.0f;
        }
        if (((u8*)gLocalPlayer->V4C())[5] == 8) {
            nearHeight = 320.0f;
            farHeight = 192.0f;
        } else if (((u8*)gLocalPlayer->V4C())[5] == 7) {
            nearHeight = 224.0f;
            farHeight = 64.0f;
        } else {
            nearHeight = 320.0f;
            farHeight = 192.0f;
        }
    }
    DrawBalloonsAround(x, z, range, nearHeight, farHeight);
}
#endif

// Sorts farthest first.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" int CompareBalloonDistance(const f32* a, const f32* b) {
    if (*a < *b) {
        return 1;
    }
    if (*a > *b) {
        return -1;
    }
    return 0;
}
#endif

#pragma push
#pragma opt_common_subs off
// The next character of a message (two bytes for a lead byte or '#').
extern "C" u16 NextMessageChar(const char* s, const char** next) {
    u8 b = *(const u8*)s++;
    u16 c = b;
    if (IsLead(c) || c == '#') { // a two-byte character or a #-code
        c <<= 8;
        c |= *(const u8*)s++;
    }
    *next = s;
    return c;
}
#pragma pop

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
// Skips past the next page mark.
extern "C" const char* SkipPastPageMark(const char* s) {
    const char* next;
    while (*s) {
        u16 c = NextMessageChar(s, &next);
        s = next;
        // (two tests: the original does not fold them into a range)
        if (c == 0x81A4) {
            break;
        }
        if (c == 0x81A5) {
            break;
        }
    }
    return s;
}
#endif

void Balloon::Set(const void* message) {
    ClearBalloonLines(this);
    ShowBalloonMessageNow(this, (const char*)message);
}

// Shows a message at once: its characters, and whether it stays.
extern "C" void ShowBalloonMessageNow(Balloon* b, const char* message) {
    u16 mark = 0;
    const char* next;
    u16 c = NextMessageChar(message, &next);
    while (c) {
        if (c == 0x81A1 || c == 0x819A) {
            mark = c;
        } else if (c != 0x81A5 && c != 0x81A4) {
            u8 hi = c >> 8; // 0xFE, 0xFD: control codes, not shown
            if (hi != 0xFE && hi != 0xFD) {
                b->AddIcon(c);
            }
        } else if (c == 0x81A5) {
            b->mRestart = 1;
        }
        c = NextMessageChar(next, &next);
    }
    if (mark == 0x819A) {
        b->mShowTimer = 0;
    } else {
        b->mShowTimer = 90;
    }
}

// The characters AddIcon treats specially, as 16-bit values (it compares them
// unsigned): the kana marks ApplyKanaMark takes (KtieEditor.cpp) are among them.
static const u16 kNewline = '\n';
static const u16 kVoicedMark = 0x814A; // (Shift-JIS)
static const u16 kSemiVoicedMark = 0x814B;
static const u16 kPlainMark = 0x81A0;

#pragma push
#pragma opt_common_subs off
// Adds a character, wrapping and scrolling the lines.
void Balloon::AddIcon(u16 c) {
    int width;
    int line;
    int col;
    mShowTimer = 0;
    if (mRestart) {
        ClearBalloonLines(this);
        mLogPos = 0;
        col = 0;
        line = 0;
        ClearBalloonLog(this);
    } else {
        for (line = 0; line < 2; line++) {
            if (!Line(line + 1)[0]) {
                break;
            }
        }
        char* s = Line(line);
        width = mWidth;
        col = 0;
        for (int k = width; k > 0; k--) {
            if (!s[col]) {
                break;
            }
            if (s[col] == '\n') {
                col = 0;
                line++;
                break;
            }
            col++;
        }
        if (col >= width || (IsLead(c) && col >= width - 1)) {
            s[col] = 0;
            line++;
            col = 0;
        }
    }
    if (c == kNewline) {
        char* l = Line(line);
        if (col != 0) {
            l[col] = '\n';
            col++;
        }
        l[col] = 0;
        return;
    }
    char* at;
    if (c == kVoicedMark || c == kSemiVoicedMark || c == kPlainMark) {
        // A voicing mark joins the character before it.
        if (col == 0) {
            at = Line(line - 1);
            if (line > 0) {
                at = &at[BalloonLineLength(this, line - 1) - 2];
            } else {
                at = 0;
            }
        } else if (line >= 3) {
            at = Line(2);
            at = &at[BalloonLineLength(this, 2) - 2];
        } else {
            at = &Line(line)[col - 2];
        }
        if (at) {
            u16 prev = *(u16*)at;
            if (!IsLead(prev)) {
                while (true) {
                }
            }
            c = ApplyKanaMark(prev, c);
        }
    } else {
        if (line >= 3) {
            AddBalloonLogText(this, Line(0));
            for (int i = 1; i < 3; i++) {
                SetLine(i - 1, Line(i));
            }
            col = 0;
            line--;
        }
        at = Line(line) + col;
    }
    if (at) {
        if (IsLead(c)) {
            *(u16*)at = c;
            at += 2;
        } else if (((c >> 8) & 0xFF) == '#') {
            *(u16*)at = c;
            at += 2;
        } else {
            *at = c;
            at++;
        }
        *at = 0;
        mShown = 1;
    }
}
#pragma pop

// Takes the last character back off.
void Balloon::ClearIcon() {
    int line;
    mShowTimer = 0;
    for (line = 0; line < 2; line++) {
        if (!Line(line + 1)[0]) {
            break;
        }
    }
    char* s = Line(line);
    u8 lead = 0;
    int width = mWidth;
    int n = 0;
    while (n < width) {
        if (!s[n]) {
            break;
        }
        if (IsLead(s[n])) {
            lead = 1;
            n++;
        } else {
            lead = 0;
        }
        n++;
    }
    if (n > 0) {
        int k = n - 1;
        if (lead) {
            k = n - 2;
        }
        if (k < 0) {
            while (true) {
            }
        }
        s[k] = 0;
        s[k + 1] = 0;
    }
}

// Empties the log.
extern "C" void ClearBalloonLog(Balloon* b) {
    for (int i = 0; i < 3; i++) {
        b->SetLogChar(i, 0, 0);
    }
}

void Balloon::SetLogChar(int line, int i, char c) {
    mLog[line][i] = c;
}

// Adds text to the log, as many lines as it takes.
// Copies as much of src as fits in width columns, not splitting a two-byte
// character; returns the bytes taken.
static inline int CopyFitting(char* dst, const char* src, int width) {
    int n = (u16)strlen(src);
    if (n <= width) {
        strcpy(dst, src);
        return n;
    }
    u8 lead = 0;
    n = 0;
    for (int k = 0; k < width; k++) {
        *dst = *src++;
        if (!lead) {
            if (*(u8*)dst >= 0x80) {
                lead = 1;
                if (n >= width - 1) {
                    break;
                }
            }
        } else {
            lead = 0;
        }
        n++;
        dst++;
    }
    *dst = 0;
    return n;
}

// (Defined in a block: after a lone extern "C" definition mwcc emits the
// inline LogLine one function later than the server's copy has it.)
extern "C" {
void AddBalloonLogText(Balloon* b, const char* text) {
    int length = strlen(text);
    int pos = 0;
    while (pos < length) {
        pos += CopyFitting(b->LogLine(b->mLogPos), text + pos, b->LogWidth());
        b->mLogPos = (b->mLogPos + 1) % 3;
    }
    b->mLogTimer = 300;
}
}

s16 Balloon::LogWidth() {
    return 30;
}

// Drops the oldest log line.
extern "C" void DropOldestBalloonLogLine(Balloon* b) {
    int i = b->mLogPos;
    for (int left = 2; left > 0; left--) {
        if (!b->LogLine(i)[0]) {
            break;
        }
        i = (i + 1) % 3;
    }
    b->SetLogChar(i, 0, 0);
    b->mLogPos = (i + 1) % 3;
}

extern "C" void FinishBalloonMessage(Balloon* b) {
    FinishBalloonTyping(b);
    b->mShowTimer = 90;
}

// Shows the rest of the pending message at once.
extern "C" void FinishBalloonTyping(Balloon* b) {
    if (b->mPending) {
        ShowBalloonMessageNow(b, b->mPending);
        b->mPending = 0;
    }
    SetBalloonWaiting(b, 0);
    b->mInputDelay = 0;
}

// The lines joined.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" void JoinBalloonLines(Balloon* b, char* out) {
    out[0] = 0;
    for (int i = 0; i < 3; i++) {
        if (!b->Line(i)[0]) {
            break;
        }
        strcat(out, b->Line(i));
    }
}
#endif

// Starts typing a message (mode 0 talking, 1, 2 free).
extern "C" void StartBalloonMessage(Balloon* b, int length, const char* text, int mode, u8 flag2, u8 keep) {
    if (b->mPending) {
        if (mode == 2 && b->mMode != 2) {
            return;
        }
        if (*b->mPending) {
            ShowBalloonMessageNow(b, b->mPending);
        }
    }
    b->mMode = mode;
    if (!keep) {
        ClearBalloonLines(b);
        b->mSpeed = 1;
        b->mLogPos = 0;
        ClearBalloonLog(b);
    }
    char* buffer = b->Buffer();
    if (length >= b->BufferSize()) {
        while (true) {
        }
    }
    strncpy(buffer, text, length);
    buffer[length] = 0;
    b->mFlags = 0;
    SetBalloonSkippable(b, flag2);
    b->mPending = buffer;
    b->mWait = 0;
    b->mInputDelay = 0;
    b->mBlink = 6;
    b->mBlinkFrame = 0;
}

s16 Balloon::BufferSize() {
    return 0x78;
}

extern "C" void ClearBalloonMessage(Balloon* b) {
    b->mPending = 0;
    b->Set("");
    b->mShown = 0;
}

// Types the pending message on: control codes, then one character.
extern "C" void TypeBalloonMessage(Balloon* b, CCreature* owner) {
    if (!b->mPending) {
        return;
    }
    if (b->mFlags & 1) {
        if (b->mMode == 0) {
#ifndef MODULE_SERVER
            UpdateBalloonTalkInput(b, owner);
#endif
            return;
        }
        if (b->mMode == 1) {
            return;
        }
    }
    if (b->mWait > 1) {
        b->mWait--;
        return;
    }
#ifndef MODULE_SERVER
    CCreature* me = gLocalPlayer;
    u16 myId;
    u16 id;
#endif
    int c;
    u8 quiet = 0;
    while (true) {
        const char* next;
        u16 ch = NextMessageChar(b->mPending, &next);
        c = ch;
        if (c == 0) {
#ifndef MODULE_SERVER
            if (b->mMode == 0) {
                myId = me->mId;
                id = owner->mId;
                if (NetMsgBegin(0x158)) {
                    NetMsgWriteU16(id);
                    NetMsgWriteU16(myId);
                    NetMsgEnd();
                }
            }
#endif
            if (quiet) {
                b->mShowTimer = 0;
            } else {
                b->mShowTimer = 90;
            }
            b->mPending = 0;
            return;
        }
        b->mPending = next;
        SetBalloonWaiting(b, 0);
        b->mPageTimer = 0;
        switch (c) {
        case 0x81A1:
            ClearBalloonLines(b);
            b->mLogPos = 0;
            ClearBalloonLog(b);
            quiet = 0;
            b->mShown = 0;
            continue;
        case 0x819A:
            quiet = 1;
            continue;
        case 0x81A5:
            b->mRestart = 1;
        case 0x81A4:
            if (b->mMode != 2) {
                SetBalloonWaiting(b, 1);
                b->mBlink = 6;
                b->mBlinkFrame = 0;
                b->mInputDelay = 0;
                b->mWait = 1;
#ifdef MODULE_SERVER
                b->mPageTimer = 90;
#else
                if (IsEventTalkFast(me)) {
                    b->mPageTimer = 90;
                } else {
                    b->mPageTimer = 900;
                }
#endif
            }
            b->mShowTimer = 0;
            return;
        }
        switch (c >> 8) {
        case 0xFE:
            b->mWait = c & 0xFF;
            return;
        case 0xFD:
            b->mWait = b->mSpeed = c & 0xFF;
            continue;
        case '#':
            b->AddIcon(ch);
            continue;
        }
        b->AddIcon(ch);
        b->mWait = b->mSpeed;
#ifndef MODULE_SERVER
        if (IsBalloonCharAudible(b, ch)) {
            if (gFocusedCreatureId == owner->mId) {
                PlayBalloonTextSound();
            } else {
                const Vec3& pos = owner->GetPosition();
                PlayBalloonTextSoundAt(&pos, gBalloonDistanceScaling);
            }
        }
#endif
        return;
    }
}

#include "game/main/Pad.h"

// Talking: waits for the player to page on (or skip) and tells the host.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" void UpdateBalloonTalkInput(Balloon* b, CCreature* owner) {
    if (!(b->mFlags & 1) || b->mMode != 0) {
        return;
    }
    if (b->mInputDelay > 0) {
        b->mInputDelay--;
    }
    if (b->mInputDelay > 0) {
        return;
    }
    CCreature* me = gLocalPlayer;
    PlayerPad pad = *(PlayerPad*)((u8*)me + 0x418);
    u8 fast = IsEventTalkFast(me);
    if (b->mFlags & 2) {
        if (fast || PadCancelHeld(&pad)) {
            u16 myId = me->mId;
            u16 id = owner->mId;
            if (NetMsgBegin(0x159)) {
                NetMsgWriteU16(id);
                NetMsgWriteU16(myId);
                NetMsgEnd();
            }
            b->mInputDelay = 30;
            return;
        }
    }
    u8 timeout = 0;
#ifdef MODULE_ALONE
    // Offline the timeout only runs while IsEventTalkFast holds; online it always does.
    if (fast)
#endif
    {
        if (b->mPageTimer > 0) {
            b->mPageTimer--;
        }
        if (b->mPageTimer <= 0) {
            timeout = 1;
        }
    }
    if (timeout || PadConfirmHeld(&pad) || (u8)(IsPadUsable(&pad) ? (gPads[pad.mPort].mPressed >> 9) & 1 : 0)) {
        u16 myId = me->mId;
        u16 id = owner->mId;
        if (NetMsgBegin(0x158)) {
            NetMsgWriteU16(id);
            NetMsgWriteU16(myId);
            NetMsgEnd();
        }
        b->mInputDelay = 30;
    }
}
#endif

// The flags (typing, 2) and the left screen edge.
__declspec(weak) extern const u16 sTyping = 1;
__declspec(weak) extern const u16 sFlag2 = 2;
__declspec(weak) extern const u16 sEdgeLeft = 4;
#ifdef MODULE_SERVER
__declspec(weak) extern const u16 sEdgeRight = 8;
__declspec(weak) extern const u16 sEdgeTop = 1;
__declspec(weak) extern const u16 sEdgeBottom = 2;
#endif

extern "C" void SetBalloonWaiting(Balloon* b, u8 on) {
    if (on) {
        b->mFlags |= sTyping;
    } else {
        b->mFlags &= ~1;
    }
}

extern "C" void SetBalloonSkippable(Balloon* b, u8 on) {
    if (on) {
        b->mFlags |= sFlag2;
    } else {
        b->mFlags &= ~2;
    }
}


// Whether a character makes the typing sound.
#ifndef MODULE_SERVER // (not in the server's copy)
extern "C" u8 IsBalloonCharAudible(Balloon* b, u16 c) {
    for (int i = 0; i < 7; i++) {
        if (c == sSilent[i]) {
            return 0;
        }
    }
    return 1;
}
#endif

// The name, cut before a split double-byte character.
#ifndef MODULE_SERVER // (not in the server's copy)
void Balloon::SetText(const char* name) {
    memcpy(mName, name, 0x14);
    int last = -1;
    const char* p = name;
    for (int i = 0; i < 0x14;) {
        u8 b = *(const u8*)p;
        if (IsLead(b)) {
            last = i;
            p += 2;
            i += 2;
        } else {
            p++;
            i++;
        }
    }
    if (last == 0x13) {
        mName[0x13] = 0;
    }
    mName[0x14] = 0;
}
#endif

// The screen edges a point was outside (loaded from memory).
extern const u16 sEdgeTop;
extern const u16 sEdgeBottom;
extern const u16 sEdgeLeft;
extern const u16 sEdgeRight;

// How far a line through the centre has gone one way when it is `at` the other
// way.
static inline f32 CrossAt(f32 d, f32 across, f32 at) {
    f32 slope = d / across;
    return slope * at;
}

// Keeps a balloon's point on screen: which edges it was past. A point off
// screen is moved along the line from the centre (and is not visible).
extern "C" u16 ClampBalloonToScreen(f32* x, f32* y, u8* visible) {
    u16 edges = 0;
    f32 size = 0.0f; // a point has none, but the far-edge tests add it
    f32 centreX = 320.0f;
    f32 centreY = 239.0f;
    if (*y < 38.0f) {
        edges = 1;
    } else if (*y > 440.0f) {
        edges = 2;
    }
    if (*x < 16.0f) {
        edges |= sEdgeLeft;
    } else if (*x > 624.0f) {
        edges |= sEdgeRight;
    }
    if (edges) {
        f32 dx = *x - centreX;
        f32 dy = *y - centreY;
        f32 ax = dx;
        f32 ay = dy;
        if (0.0f == dx) {
            *y = (edges & 1) ? 38.0f : 440.0f;
        } else if (0.0f == dy) {
            *x = (edges & 4) ? 16.0f : 624.0f;
        } else {
            if (edges & 1) {
                ax = CrossAt(dx, dy, -201.0f);
            }
            if (edges & 2) {
                ax = CrossAt(dx, dy, 201.0f);
            }
            if (ax < -304.0f) {
                edges |= sEdgeLeft;
            } else if (ax + size > 304.0f) {
                edges |= sEdgeRight;
            } else {
                *x = ax + centreX;
                if (edges & 1) {
                    *y = 38.0f;
                }
                if (edges & 2) {
                    *y = 440.0f;
                }
                edges ^= 0xC;
            }
            if (edges & 4) {
                ay = CrossAt(dy, dx, -304.0f);
            }
            if (edges & 8) {
                ay = CrossAt(dy, dx, 304.0f);
            }
            if (ay < -201.0f) {
                edges |= sEdgeTop;
            } else if (ay > 201.0f) {
                edges |= sEdgeBottom;
            } else {
                *y = ay + centreY;
                if (edges & 4) {
                    *x = 16.0f;
                }
                if (edges & 8) {
                    *x = 624.0f;
                }
                edges ^= 3;
            }
            if (*y < 38.0f) {
                *y = 38.0f;
                *visible = 0;
            } else if (*y + size > 440.0f) {
                *y = 440.0f;
                *visible = 0;
            }
            if (*x < 16.0f) {
                *x = 16.0f;
                *visible = 0;
            } else if (*x + size > 624.0f) {
                *x = 624.0f;
                *visible = 0;
            }
        }
    }
    return edges;
}

// The lines in use.
extern "C" u32 BalloonLinesInUse(Balloon* b) {
    int i;
    for (i = 0; i < 3; i++) {
        if (!b->Line(i)[0]) {
            break;
        }
    }
    return i;
}

// A line's length.
extern "C" int BalloonLineLength(Balloon* b, int line) {
    char* s = b->Line(line);
    int max = b->mWidth + 1;
    int n = 0;
    for (int k = max; k > 0; k--) {
        if (!*s) {
            break;
        }
        n++;
        s++;
    }
    if (n == max) {
        while (true) {
        }
    }
    return n;
}

// Hides an empty balloon.
extern "C" void HideEmptyBalloon(Balloon* b) {
    if (BalloonLinesInUse(b) == 0) {
        b->mShown = 0;
        b->mShowTimer = 0;
    }
}

