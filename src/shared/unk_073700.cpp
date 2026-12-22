// The text that floats over a creature (client and alone): three lines
// that fade, a new one pushing the others up; numbers pop in bigger; drawn
// for the creatures near the player. Placeholder names.
// NONMATCHING: DrawNearbyFloatText (99.9%): only the float registers around the two
// __fabs calls differ (the original puts dz in the register of the loaded
// mPos.y and takes the fabs of dx in place). Tried without effect or worse:
// __fabsf, fabs folded into the declarations, separate names for the absolute
// values, dz first, a Dist(a, b) inline (fabs inside or outside), e->mText
// first, declaration orders (declorder.py), tricks.py and rsearch.py.
#include "types.h"

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

// The view the text is drawn with.
static u8 sViewUnk0[0x28];
static f32 sProjection[7];
static f32 sViewport[6];
static u8 sViewUnk5C[4];
static f32 sUp[3];

#include "game/CCreature.h"
#include "game/Camera.h"
#include "game/common.h"
#ifdef MODULE_ALONE
#include "alone/unk_073700.h"
#endif

// A GX colour, passed by value.
struct RGBA {
    u8 r, g, b, a;
};

extern "C" {
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
unsigned long strlen(const char* s);
int sprintf(char* out, const char* format, ...);
void FormatFullWidthNumber(int value, char* out);
void SetScreenProjection();
void Setup2DColoredDepth();
void Setup2DTexturedTinted();
void fn_8002FFD4();
void DrawTexturedRectColored(s16 x, s16 y, int z, u16 w, u16 h, struct RGBA color, int r); // a rounded box (main.dol)
int fn_8002E214(int x, int y, int color, const char* format, ...);              // outlined text (main.dol)
void GXSetTevOp(int stage, int mode);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, int clamp, int reg);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetChanMatColor(int chan, struct RGBA color);
void GXProject(f32 x, f32 y, f32 z, const f32 mtx[3][4], const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void PSVECScale(const void* src, void* dst, f32 scale);
void PSMTXInverse(const f32 src[3][4], f32 inv[3][4]);
void PSMTXMultVecSR(const f32 m[3][4], const void* src, void* dst);
void GXSetProjection(const f32 m[4][4], int type);
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* viewport);
int GetInputMode__19CControllablePlayerCFv(CCreature* player);
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
extern u8 lbl_3_bss_5B748;
extern const char* const lbl_3_rodata_268C8; // "%s" with the damage mark
extern const char* const lbl_3_rodata_268D0; // "MISS"
extern const char* const lbl_3_rodata_268D4; // the guard text
void UpdateFloatText(FloatText* t);
}
extern f32 gTFHViewMtx[3][4];
extern f32 gTFHProjMtx[4][4];
extern int gTFHProjection;
extern CCreature* gLocalPlayer;

// The float text colours.
extern "C" {
extern const u32 lbl_3_rodata_367C8 = 0x20FF20CC;
extern const u32 lbl_3_rodata_367CC = 0xFF20FFCC;
extern const u32 lbl_3_rodata_367D0 = 0xCC4020CC; // damage
extern const u32 lbl_3_rodata_367D4 = 0xCCCC64CC;
extern const u32 lbl_3_rodata_367D8 = 0xCC4020CC;
extern const u32 gFloatTextColor = 0xCCCCCCCC;
extern const u32 lbl_3_rodata_367E0 = 0x4040FFCC;
}

struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

extern "C" void* fn_3_73700(void* t) {
    ((FloatText*)t)->Clear();
    return t;
}

void FloatText::Clear() {
    for (int i = 0; i < 3; i++) {
        mLines[i].mText[0] = 0;
        mLines[i].mTime = 0;
    }
    unk90 = 0;
    mRise = 0;
}

// A frame: the delays count down and the lines fade.
extern "C" void UpdateFloatText(FloatText* t) {
    if (t->unk90) {
        t->unk90--;
    }
    if (t->mRise != 0) {
        t->mRise -= 2;
        if (t->mRise < 0) {
            t->mRise = 0;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (t->mLines[i].mTime) {
            if (t->mLines[i].mDelay) {
                t->mLines[i].mDelay--;
            }
            if (--t->mLines[i].mTime) {
                f32 time = t->mLines[i].mTime; // the fade, converted up front
                u8 a = 0xCC;
                if (t->mLines[i].mTime < 100) {
                    a = 204.0f * time / 100.0f;
                }
                t->mLines[i].mColor[3] = a;
            } else {
                t->mLines[i].mText[0] = 0;
                t->mLines[i].mColor[3] = 0;
            }
        }
    }
}

// Shows each line of a text.
void FloatText::ShowParam(const char* text, const u32* color) {
    if (!text) {
        while (true) {
        }
    }
    int start = 0;
    for (int i = 0;; i++) {
        if (text[i] == '\n' || !text[i]) {
            int n = i - start;
            int length = n < 0x1E ? n : 0x1E;
            char line[0x20];
            strncpy(line, text + start, length);
            line[length] = 0;
            u32 c = *color;
            Show(line, &c);
            start = i + 1;
        }
        if (!text[i]) {
            break;
        }
    }
}

// Adds a line (the others move up).
void FloatText::Show(const char* text, const u32* color) {
    if (!text[0]) {
        return;
    }
    for (int i = 2; i > 0; i--) {
        strcpy(mLines[i].mText, mLines[i - 1].mText);
        mLines[i].mTime = mLines[i - 1].mTime;
        mLines[i].mColor[0] = mLines[i - 1].mColor[0];
        mLines[i].mColor[1] = mLines[i - 1].mColor[1];
        mLines[i].mColor[2] = mLines[i - 1].mColor[2];
        mLines[i].mColor[3] = mLines[i - 1].mColor[3];
        mLines[i].mDelay = mLines[i - 1].mDelay;
    }
    strncpy(mLines[0].mText, text, 0x1E);
    mLines[0].mText[0x1E] = 0;
    mLines[0].mTime = 0x78;
    mLines[0].mColor[0] = ((const u8*)color)[0];
    mLines[0].mColor[1] = ((const u8*)color)[1];
    mLines[0].mColor[2] = ((const u8*)color)[2];
    mLines[0].mColor[3] = ((const u8*)color)[3];
    mLines[0].mDelay = unk90;
    int shown = 0;
    for (int i = 0; i < 3; i++) {
        if (mLines[i].mText[0]) {
            shown++;
        }
    }
    if (shown > 0) {
        mRise = 0x12;
    }
}

// A number (-1: a miss, -2: guarded).
// Shows a line in a colour read through a reference (so loaded, not folded).
static inline void ShowIn(FloatText* t, const char* text, const u32& color) {
    u32 c = color;
    t->Show(text, &c);
}

void FloatText::ShowNumber(int value, int kind) {
    if (value == -1) {
        unk90 = 8;
        ShowIn(this, lbl_3_rodata_268D0, lbl_3_rodata_367D0);
        return;
    }
    if (value == -2) {
        ShowDefault(lbl_3_rodata_268D4);
        return;
    }
    unk90 = 8;
    char number[0xC];
    FormatFullWidthNumber(value, number);
    char text[0x40];
    sprintf(text, lbl_3_rodata_268C8, number);
    ShowIn(this, text, lbl_3_rodata_367D0);
}

// Draws a creature's lines over it.
extern "C" void DrawFloatText(FloatText* t) {
    // Unused, as in the original: its {0, 0, 0, 0} template is the unreferenced
    // zero word before the box colour in .rodata.
    RGBA unused0 = {0, 0, 0, 0};
    Vec3 up;
    PSVECScale(sUp, &up, 0.0f);
    f32 sx;
    f32 sy;
    f32 sz;
    GXProject(t->mPos[0] + up.x, t->mPos[1] + up.y, t->mPos[2] + up.z, gTFHViewMtx, sProjection,
              sViewport, &sx, &sy, &sz);
    sx += -72.0f;
    sy += -12.0f;
    for (int i = 2; i >= 0; i--) {
        FloatText::Line* l = &t->mLines[i];
        if (!l->mTime) {
            continue;
        }
        if (l->mDelay) {
            RGBA box = {0xC0, 0xC0, 0x80, l->mColor[3]}; // the box: light khaki (its alpha the line's)
            s16 grow = (s16)(l->mDelay < 5 ? l->mDelay : 7) - 2;
            u16 size = grow * 2 + 0x12;
            u32 half = (size * strlen(l->mText)) >> 1;
            lbl_804D7CDC = (s16)size << 4;
            int x = sx - (f32)(grow * 4);
            int y = (sy - (f32)(i * 0x12)) - (f32)(grow * 2);
            lbl_804D7CE6 = 2;
            SetScreenProjection();
            Setup2DColoredDepth();
            Setup2DTexturedTinted();
            GXSetTevOp(0, 0);
            GXSetAlphaCompare(6, 0x80, 0, 7, 0);
            DrawTexturedRectColored(x - size, y - size, 0, half + size * 2, size + size * 2, box, 10);
            fn_8002FFD4();
            GXSetTevOp(0, 0);
            GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
            GXSetTevColorOp(0, 0, 0, 1, 1, 0);
            GXSetBlendMode(1, 4, 5, 0);
            GXSetChanMatColor(4, *(RGBA*)l->mColor);
            fn_8002E214(x, y, 0, l->mText);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
        } else {
            RGBA c = *(RGBA*)l->mColor;
            s16 rise = 0;
            if (i != 0) {
                rise = t->mRise;
            }
            lbl_804D7CDC = 0x120;
            lbl_804D7CE6 = 2;
            GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
            GXSetTevColorOp(0, 0, 0, 1, 1, 0);
            GXSetChanMatColor(4, c);
            fn_8002E214((int)sx, (int)(sy + (f32)(i * 0x12) - (f32)rise), 0, l->mText);
        }
    }
}

// Every creature's text, a frame on.
extern "C" void UpdateAllFloatText() {
    for (ObjectRange r = ObjectRange(&gCamera); r.mCur < r.mEnd;) {
        CCreature* c = *r.mCur;
        r.Next();
        UpdateFloatText(&c->mFloatText);
    }
}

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

#define CAM(T, off) (*(T*)((u8*)&gCamera + CAM_OFS(off)))

struct FloatTextEntry {
    f32 mDistance;
    FloatText* mText;
};

// Draws the text of the creatures within 50 of the player (or the free
// camera's target).
extern "C" void DrawNearbyFloatText() {
    f32 x;
    f32 z;
    u32 count = 0;
    if (lbl_3_bss_5B748 || GetInputMode__19CControllablePlayerCFv(gLocalPlayer) == 7) {
        x = CAM(f32, 0x134);
        z = CAM(f32, 0x13C);
    } else {
        x = gLocalPlayer->mPos.x;
        z = gLocalPlayer->mPos.y;
    }
    FloatTextEntry entries[64];
    for (ObjectRange r = ObjectRange(&gCamera); r.mCur < r.mEnd;) {
        CCreature* c = *r.mCur;
        r.Next();
        FloatTextEntry* e = &entries[count];
        if (!c->FieldCheckB()) {
            continue;
        }
        if (!c->FieldCheckA()) {
            continue;
        }
        f32 dx = x - c->mPos.x;
        f32 dz = z - c->mPos.y;
        dx = __fabs(dx);
        dz = __fabs(dz);
        e->mText = &c->mFloatText;
        e->mDistance = SqrtF(dx * dx + dz * dz);
        if (!(e->mDistance > 50.0f)) {
            count++;
        }
    }
    if (count) {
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
        fn_8002FFD4();
        GXSetTevOp(0, 0);
        GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
        GXSetTevColorOp(0, 0, 0, 1, 1, 0);
        GXSetBlendMode(1, 4, 5, 0);
        for (u32 i = 0; i < count; i++) {
            DrawFloatText(entries[i].mText);
        }
    }
}
