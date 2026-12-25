// The god view's map screen (server GodMapScreen): the zone map scaled to
// the screen and scrolled, the creatures on it (each an icon from its kind,
// a team badge, and a glow while picked), the cursor, the acting list and
// the screen effects (GodScreenEffects) drawn over it, and the textures it loads.
// Names other than the fn_ ones called by address are placeholders.
// NONMATCHING: GodDrawMarker (99.88): in the level's digits the original computes the
// indent (level < 10 ? 6 : 0) before it loads pos->x, so three volatile registers differ.
// 2026-12-25: exact as written with expression propagation off for the function (what
// mvit/homeland at 7f53389 does); not kept, as a new optimizer pragma. No better without
// it, about 600 forms: the indent as a const, s16, u8 or u32 local, in an if, in a getter or
// declared outside the loop; x's terms in other orders, in steps or from an inline; the digit
// drawn by an inline. digits[4], or h declared before w, is worse.
#include "types.h"
#include "game/common.h"

void DrawGodPoints(); // GodPointsMeter

#define HANG() while (true) {}

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sGodUnk[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

struct GXColor {
    u8 r, g, b, a;
};

struct TexRect {
    f32 u0, v0, u1, v1;
};

struct ScreenPos {
    s16 x, y;
};

// A creature kind's map icon: its texture and frame.
struct GodIcon {
    int mTexture;
    u16 mFrame;
};

static const GodIcon sGodIcons[621] = {
    {0x14, 0}, {0x15, 0}, {0x16, 0}, {0x17, 0}, {0x18, 0}, {0x19, 0}, {0x1A, 0}, {0x1B, 0},
    {0x1C, 0}, {0x1D, 0}, {0x1E, 0}, {0x1F, 0}, {0x20, 0}, {0x21, 0}, {0x22, 0}, {0x14, 0},
    {0x14, 0}, {0x23, 0}, {0x23, 0}, {0x20, 0}, {0x1F, 0}, {0x15, 0}, {0x16, 2}, {0x1D, 2},
    {0x1B, 6}, {0x1B, 7}, {0x1B, 8}, {0x1B, 4}, {0x31, 2}, {0x18, 2}, {0x20, 3}, {0x20, 8},
    {0x20, 8}, {0x33, 0}, {0x33, 3}, {0x33, 6}, {0x33, 1}, {0x33, 2}, {0x33, 8}, {0x14, 0},
    {0x14, 0}, {0x2B, 0}, {0x2B, 3}, {0x2B, 1}, {0x2B, 2}, {0x2B, 2}, {0x2B, 0}, {0x2B, 0},
    {0x2B, 4}, {0x2B, 0}, {0x2B, 0}, {0x24, 0}, {0x24, 0}, {0x24, 0}, {0x24, 0}, {0x24, 1},
    {0x24, 1}, {0x24, 1}, {0x24, 1}, {0x24, 1}, {0x24, 2}, {0x24, 2}, {0x24, 2}, {0x24, 7},
    {0x24, 7}, {0x24, 8}, {0x24, 3}, {0x24, 3}, {0x24, 4}, {0x24, 5}, {0x24, 5}, {0x24, 6},
    {0x24, 6}, {0x2E, 0}, {0x2E, 1}, {0x2E, 1}, {0x2E, 2}, {0x2E, 2}, {0x2E, 3}, {0x2E, 3},
    {0x2E, 7}, {0x2E, 3}, {0x2E, 3}, {0x2E, 4}, {0x2E, 4}, {0x2E, 5}, {0x2E, 5}, {0x2E, 5},
    {0x30, 0}, {0x30, 0}, {0x30, 2}, {0x30, 4}, {0x30, 4}, {0x30, 1}, {0x30, 3}, {0x30, 5},
    {0x30, 6}, {0x30, 6}, {0x30, 6}, {0x30, 6}, {0x30, 7}, {0x30, 7}, {0x30, 7}, {0x36, 0},
    {0x36, 1}, {0x36, 2}, {0x36, 0}, {0x25, 0}, {0x25, 1}, {0x25, 1}, {0x25, 2}, {0x25, 2},
    {0x25, 3}, {0x25, 4}, {0x25, 4}, {0x25, 6}, {0x25, 6}, {0x25, 5}, {0x25, 5}, {0x2A, 0},
    {0x2A, 0}, {0x2A, 1}, {0x2A, 2}, {0x2A, 6}, {0x2A, 3}, {0x2A, 3}, {0x2A, 3}, {0x2A, 4},
    {0x2A, 4}, {0x2A, 4}, {0x27, 0}, {0x27, 0}, {0x27, 0}, {0x27, 0}, {0x27, 1}, {0x27, 0},
    {0x27, 4}, {0x27, 0}, {0x27, 0}, {0x27, 0}, {0x27, 0}, {0x27, 0}, {0x27, 0}, {0x27, 3},
    {0x27, 2}, {0x27, 2}, {0x14, 0}, {0x33, 0}, {0x33, 0}, {0x33, 0}, {0x33, 7}, {0x33, 7},
    {0x33, 3}, {0x33, 3}, {0x33, 6}, {0x33, 6}, {0x33, 1}, {0x33, 1}, {0x33, 1}, {0x33, 2},
    {0x33, 8}, {0x33, 8}, {0x33, 8}, {0x33, 4}, {0x33, 4}, {0x33, 4}, {0x33, 4}, {0x33, 4},
    {0x33, 5}, {0x33, 5}, {0x33, 1}, {0x33, 0}, {0x33, 7}, {0x33, 3}, {0x33, 6}, {0x33, 1},
    {0x33, 2}, {0x33, 7}, {0x33, 3}, {0x33, 6}, {0x33, 1}, {0x33, 2}, {0x33, 8}, {0x33, 0},
    {0x2C, 0}, {0x2C, 1}, {0x2C, 2}, {0x2C, 4}, {0x2C, 3}, {0x2C, 2}, {0x2C, 5}, {0x2C, 5},
    {0x2C, 5}, {0x2C, 5}, {0x29, 0}, {0x29, 3}, {0x29, 2}, {0x29, 2}, {0x29, 2}, {0x29, 2},
    {0x29, 1}, {0x29, 4}, {0x29, 4}, {0x29, 4}, {0x29, 4}, {0x29, 5}, {0x29, 4}, {0x31, 0},
    {0x31, 0}, {0x31, 0}, {0x31, 5}, {0x31, 5}, {0x31, 5}, {0x31, 5}, {0x31, 6}, {0x31, 7},
    {0x31, 8}, {0x26, 0}, {0x26, 1}, {0x26, 1}, {0x26, 5}, {0x26, 2}, {0x26, 2}, {0x26, 3},
    {0x26, 4}, {0x26, 4}, {0x26, 4}, {0x2D, 0}, {0x2D, 1}, {0x2D, 1}, {0x2D, 2}, {0x2D, 3},
    {0x2D, 4}, {0x2D, 4}, {0x2D, 4}, {0x34, 0}, {0x34, 6}, {0x34, 1}, {0x34, 2}, {0x34, 3},
    {0x34, 3}, {0x34, 4}, {0x34, 4}, {0x2F, 0}, {0x2F, 0}, {0x2F, 1}, {0x2F, 2}, {0x2F, 4},
    {0x2F, 3}, {0x2F, 1}, {0x2F, 1}, {0x2F, 0}, {0x2F, 4}, {0x2F, 0}, {0x2F, 0}, {0x2F, 1},
    {0x2F, 1}, {0x2F, 1}, {0x2F, 2}, {0x2F, 2}, {0x2F, 2}, {0x2F, 4}, {0x28, 0}, {0x28, 1},
    {0x28, 2}, {0x28, 2}, {0x28, 3}, {0x28, 4}, {0x28, 4}, {0x28, 4}, {0x35, 0}, {0x35, 0},
    {0x35, 0}, {0x38, 0}, {0x38, 0}, {0x38, 0}, {0x38, 0}, {0x3A, 0}, {0x3A, 1}, {0x3A, 2},
    {0x3A, 0}, {0x3A, 2}, {0x32, 0}, {0x32, 0}, {0x32, 1}, {0x32, 2}, {0x32, 3}, {0x32, 3},
    {0x32, 3}, {0x32, 4}, {0x32, 4}, {0x32, 4}, {0x32, 9}, {0x32, 9}, {0x32, 5}, {0x32, 6},
    {0x32, 8}, {0x32, 8}, {0x32, 7}, {0x32, 7}, {0x32, 7}, {0x37, 0}, {0x37, 0}, {0x37, 1},
    {0x37, 1}, {0x37, 2}, {0x37, 2}, {0x37, 4}, {0x37, 4}, {0x37, 5}, {0x37, 5}, {0x39, 0},
    {0x39, 1}, {0x39, 4}, {0x39, 2}, {0x39, 3}, {0x39, 3}, {0x22, 5}, {0x22, 2}, {0x42, 2},
    {0x42, 2}, {0x42, 1}, {0x42, 1}, {0x42, 1}, {0x20, 2}, {0x20, 1}, {0x20, 1}, {0x1E, 3},
    {0x15, 0}, {0x15, 1}, {0x15, 1}, {0x15, 2}, {0x15, 2}, {0x15, 3}, {0x15, 3}, {0x15, 4},
    {0x15, 4}, {0x15, 4}, {0x15, 5}, {0x15, 5}, {0x15, 5}, {0x15, 6}, {0x15, 6}, {0x15, 7},
    {0x15, 7}, {0x15, 8}, {0x15, 8}, {0x15, 9}, {0x15, 9}, {0x15, 10}, {0x15, 10}, {0x15, 1},
    {0x15, 11}, {0x15, 11}, {0x16, 0}, {0x16, 1}, {0x16, 2}, {0x16, 3}, {0x16, 4}, {0x16, 5},
    {0x16, 6}, {0x16, 7}, {0x16, 8}, {0x17, 0}, {0x17, 1}, {0x17, 2}, {0x17, 3}, {0x17, 6},
    {0x17, 0}, {0x17, 4}, {0x17, 0}, {0x17, 5}, {0x17, 4}, {0x17, 0}, {0x17, 3}, {0x17, 4},
    {0x18, 0}, {0x18, 1}, {0x18, 2}, {0x18, 3}, {0x18, 4}, {0x18, 5}, {0x18, 6}, {0x18, 9},
    {0x18, 7}, {0x18, 7}, {0x18, 8}, {0x18, 2}, {0x19, 0}, {0x19, 1}, {0x19, 10}, {0x41, 5},
    {0x41, 1}, {0x19, 2}, {0x19, 10}, {0x19, 5}, {0x19, 5}, {0x19, 5}, {0x19, 5}, {0x41, 0},
    {0x41, 6}, {0x41, 2}, {0x41, 9}, {0x41, 0}, {0x41, 1}, {0x41, 2}, {0x41, 3}, {0x41, 4},
    {0x41, 5}, {0x41, 5}, {0x41, 5}, {0x41, 6}, {0x41, 6}, {0x41, 7}, {0x1A, 0}, {0x1A, 1},
    {0x1A, 4}, {0x1A, 2}, {0x1A, 3}, {0x1A, 4}, {0x1A, 5}, {0x1A, 6}, {0x1A, 7}, {0x1A, 8},
    {0x1B, 0}, {0x1B, 1}, {0x1B, 2}, {0x1B, 2}, {0x1B, 4}, {0x1B, 5}, {0x1B, 4}, {0x1B, 6},
    {0x1B, 6}, {0x1B, 7}, {0x1B, 7}, {0x1B, 8}, {0x1B, 8}, {0x1B, 9}, {0x1B, 9}, {0x1B, 10},
    {0x1B, 10}, {0x1B, 10}, {0x1B, 0}, {0x1B, 11}, {0x1B, 8}, {0x1C, 0}, {0x1C, 1}, {0x1C, 2},
    {0x1C, 3}, {0x1C, 1}, {0x1C, 4}, {0x1C, 5}, {0x1C, 6}, {0x1C, 6}, {0x1C, 7}, {0x1C, 8},
    {0x1C, 9}, {0x1C, 10}, {0x1C, 12}, {0x1C, 12}, {0x1C, 11}, {0x1C, 15}, {0x1C, 13}, {0x1C, 14},
    {0x1C, 15}, {0x1C, 15}, {0x1D, 0}, {0x1D, 1}, {0x1D, 1}, {0x1D, 1}, {0x1D, 2}, {0x1D, 2},
    {0x1D, 2}, {0x1D, 3}, {0x1D, 2}, {0x1D, 5}, {0x1D, 5}, {0x1D, 5}, {0x1D, 6}, {0x1D, 7},
    {0x1D, 8}, {0x1D, 8}, {0x1D, 8}, {0x1E, 0}, {0x1E, 1}, {0x1E, 2}, {0x1E, 3}, {0x1E, 4},
    {0x1E, 5}, {0x1E, 3}, {0x1E, 6}, {0x1E, 7}, {0x1E, 8}, {0x1E, 6}, {0x1E, 9}, {0x1E, 10},
    {0x1E, 5}, {0x1E, 4}, {0x1E, 3}, {0x3B, 0}, {0x3B, 0}, {0x3B, 1}, {0x3B, 2}, {0x1F, 0},
    {0x1F, 1}, {0x1F, 2}, {0x1F, 3}, {0x1F, 4}, {0x1F, 5}, {0x1F, 6}, {0x1F, 7}, {0x1F, 8},
    {0x1F, 9}, {0x1F, 0}, {0x20, 0}, {0x20, 1}, {0x20, 2}, {0x20, 3}, {0x20, 4}, {0x20, 5},
    {0x20, 6}, {0x20, 6}, {0x20, 7}, {0x20, 7}, {0x20, 8}, {0x20, 9}, {0x20, 10}, {0x20, 10},
    {0x20, 8}, {0x20, 8}, {0x20, 11}, {0x20, 12}, {0x20, 14}, {0x20, 13}, {0x20, 3}, {0x20, 10},
    {0x20, 9}, {0x20, 5}, {0x20, 4}, {0x20, 9}, {0x21, 0}, {0x21, 1}, {0x21, 2}, {0x21, 3},
    {0x21, 1}, {0x21, 2}, {0x21, 10}, {0x21, 5}, {0x21, 6}, {0x21, 7}, {0x21, 6}, {0x21, 8},
    {0x21, 9}, {0x21, 10}, {0x22, 0}, {0x22, 1}, {0x22, 3}, {0x22, 2}, {0x22, 3}, {0x22, 4},
    {0x22, 6}, {0x22, 5}, {0x23, 0}, {0x23, 1}, {0x23, 2}, {0x19, 11}, {0x42, 0}, {0x19, 12},
    {0x36, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0}, {0x14, 0},
    {0x14, 0}, {0x14, 0}, {0x40, 0}, {0x33, 9}, {0x33, 0}, {0x33, 0}, {0x33, 0}, {0x31, 2},
    {0x33, 9}, {0x43, 0}, {0x14, 0}, {0x14, 0}, {0x44, 0}, {0x44, 0}, {0x44, 0}, {0x44, 1},
    {0x44, 1}, {0x3C, 0}, {0x3C, 1}, {0x3C, 2}, {0x3C, 3}, {0x3C, 4}, {0x3C, 0}, {0x3E, 1},
    {0x3E, 1}, {0x3E, 2}, {0x3F, 0}, {0x3F, 1}, {0x3F, 1}, {0x3F, 1}, {0x3F, 1}, {0x3F, 1},
    {0x3F, 1}, {0x3C, 0}, {0x3F, 1}, {0x3E, 0}, {0x3E, 0}, {0x3E, 0}, {0x3E, 0}, {0x3E, 0},
    {0x3E, 0}, {0x3E, 0}, {0x3E, 0}, {0x3E, 0}, {0x0, 0},};

// The god view's map: its scale, the zone's bounds and size, and the map.
struct GodView {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ s16 mMinX;
    /* 0x0A */ s16 mMinY;
    /* 0x0C */ s16 mMaxX;
    /* 0x0E */ s16 mMaxY;
    /* 0x10 */ f32 mWidth;
    /* 0x14 */ f32 mHeight;
    /* 0x18 */ int mMap;
};

int lbl_4_bss_6957C;      // 0: hidden, 1: the cursor only, 2: the map
int lbl_4_bss_69580;      // the glow's colour
u32 lbl_4_bss_69584;      // the cursor's frame counter
GodView lbl_4_bss_69588;  // (GodStateDetailView reads it)
ScreenPos lbl_4_bss_695A4; // the scroll

class CCreature {
public:
    bool IsUndead();
};

// The acting list's transport (slot 0x28: its state).
class GodTransport {
public:
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual int State();
};
struct ActingList {
    GodTransport* mTransport;
};
extern ActingList gActingList;

extern const TexRect lbl_800F4508; // the whole texture
extern const TexRect lbl_800F4728, lbl_800F4738, lbl_800F4748, lbl_800F4758, lbl_800F4768, lbl_800F4778;
extern const TexRect lbl_800F4848[]; // the digits
extern const TexRect lbl_800F4A88, lbl_800F4A98, lbl_800F4AA8, lbl_800F4AB8, lbl_800F4AC8, lbl_800F4AD8,
    lbl_800F4AE8, lbl_800F4AF8, lbl_800F4B08, lbl_800F4B18;
extern const TexRect lbl_800F4BF8, lbl_800F4C08, lbl_800F4C18, lbl_800F4C28, lbl_800F4DA0;
extern u8 lbl_804D6DFA; // god options

extern "C" {
double exp(double x);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetTevOp(int stage, int mode);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetNumTevStages(int n);
void GXSetAlphaCompare(int comp0, int ref0, int op, int comp1, int ref1);
void GXSetZMode(int enable, int func, int update);
void GXSetChanMatColor(int chan, GXColor color);
void GXBegin(int type, int fmt, int n);
void LoadTexture2D(int slot, int id, int a); // loads a texture
void FreeTexture2D(int slot);                // frees a texture
void BindTexture2DPalette(int texture, int frame);
void Setup2DTexturedTinted(void);
void Setup2DColoredDepth(void);
void SetScreenProjection(void);
void BeginTexQuadsPremultiplied(int n, int texture);
void BeginTexQuadsColored(int n, int texture, GXColor color);
void BeginTexQuadsAlphaBlend(int n, int texture, GXColor color);
void EndPrims2D(void);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
int DecimalDigits(u32 value, s8* digits); // a number's digits (their count)
#define fn_4_95B54 Draw__15GodStateHandlerFv
#define fn_4_95F24 GetCursor__15GodStateHandlerFP9ScreenPos
void fn_4_95B54(ActingList* list);                 // draws the acting list
void fn_4_95F24(ActingList* list, ScreenPos* pos); // the cursor's map position
void LoadGodMapTextures(void);
void FreeGodMapTextures(void);
void DrawGodScreen(void);
void GodMapToScreen(const Vec2* pos, ScreenPos* out);
}
void EffectStopAll();
void EffectDraw(int layer);

void GodDrawMode0();
void GodDrawMap();
void GodDrawMode1();
void GodDrawCursor(ScreenPos pos);
void GodDrawFullscreen(int texture);
void GodCursorScreenPos(ScreenPos* out);

// Loads the textures.
void LoadGodMapTextures(void) {
    lbl_4_bss_6957C = 0;
    LoadTexture2D(0xD, 0x3B4E, 2);
    LoadTexture2D(0xE, 0x3B48, 2);
    LoadTexture2D(0xF, 0x3B4D, 2);
    LoadTexture2D(0x10, 0x3B49, 2);
    LoadTexture2D(0x11, 0x3B4A, 2);
    LoadTexture2D(0x13, 0x3B4B, 2);
    LoadTexture2D(0x12, 0x3B4C, 2);
    int ids[49] = {
        0x3B63, 0x3B82, 0x3B68, 0x3B69, 0x3B85, 0x3B6D, 0x3B65, 0x3B83, 0x3B5C, 0x3B70, 0x3B79, 0x3B5A, 0x3B84,
        0x3B5D, 0x3B55, 0x3B62, 0x3B56, 0x3B61, 0x3B72, 0x3B67, 0x3B78, 0x3B6F, 0x3B66, 0x3B54, 0x3B6B, 0x3B74,
        0x3B59, 0x3B77, 0x3B5B, 0x3B71, 0x3B7F, 0x3B6A, 0x3B76, 0x3B7C, 0x3B60, 0x3B80, 0x3B7D, 0x3B86, 0x3B7E,
        0x3B57, 0x3B5E, 0x3B5F, 0x3B7A, 0x3B58, 0x3B64, 0x3B6E, 0x3B6C, 0x3B73, 0x3B81,
    };
    int i = 0;
    for (int slot = 0x14; slot <= 0x44; slot++) {
        LoadTexture2D(slot, ids[i], 2);
        i++;
    }
    lbl_4_bss_69580 = 0;
    lbl_4_bss_69584 = 0;
    EffectStopAll();
}

// Frees the textures.
void FreeGodMapTextures(void) {
    for (int slot = 0x14; slot <= 0x44; slot++) {
        FreeTexture2D(slot);
    }
    FreeTexture2D(0xD);
    FreeTexture2D(0xE);
    FreeTexture2D(0xF);
    FreeTexture2D(0x10);
    FreeTexture2D(0x11);
    FreeTexture2D(0x13);
    FreeTexture2D(0x12);
}

void DrawGodScreen(void) {
    switch (lbl_4_bss_6957C) {
    case 0:
        GodDrawMode0();
        break;
    case 2:
        GodDrawMap();
        break;
    case 1:
        GodDrawMode1();
        break;
    }
    DrawGodPoints();
}

// MSL's expf (an inline over exp).
static inline f32 expf(f32 x) {
    return (f32)exp(x);
}

// A marker (kind 0: big, 1: small, else medium): fading by its level when
// fade, glowing when picked, with the level's digits.
#pragma push
#pragma opt_propagation off
void GodDrawMarker(int kind, ScreenPos* pos, u32 level, u8 picked, u8 fade) {
    if (level > 0x23) {
        HANG();
    }
    GXColor color = {0x00, 0x00, 0x20, 0xFF};
    if (fade) {
        f32 t = (f32)level / 3.3f;
        color.r = expf(t) > 198.0f ? 198.0f : 32.0f + expf(t);
        f32 e = expf(0.1f * (f32)level);
        color.g = 230.0f - 6.0f * e;
    } else {
        color.b = 0xA0;
        color.g = 0xA0;
        color.r = 0xA0;
    }
    int w, h, h2;
    TexRect icon, glow, back;
    switch (kind) {
    case 0:
        w = 0x18;
        h = 0x14;
        h2 = 0x18;
        icon = lbl_800F4A98;
        glow = lbl_800F4AB8;
        back = lbl_800F4AA8;
        break;
    case 1:
        h2 = 0x10;
        h = 0x10;
        w = 0x10;
        icon = lbl_800F4AF8;
        glow = lbl_800F4B08;
        back = lbl_800F4B18;
        break;
    case 2:
    default:
        h2 = 0x10;
        h = 0x10;
        w = 0x10;
        icon = lbl_800F4AC8;
        glow = lbl_800F4AD8;
        back = lbl_800F4AE8;
        break;
    }
    Setup2DTexturedTinted();
    SetScreenProjection();
    GXSetTevOp(0, 0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    if (!picked) {
        BeginTexQuadsColored(2, 0xF, color);
        EmitTexQuadS16(&back, pos->x - w, pos->y - h, pos->x + w, pos->y + h2, 900);
    } else {
        GXColor glows[6] = {
            {0xE6, 0xE6, 0xE6, 0xFF}, {0xE6, 0x20, 0x20, 0xFF}, {0xE6, 0xE6, 0x20, 0xFF},
            {0x20, 0xE6, 0x20, 0xFF}, {0x20, 0xE6, 0xE6, 0xFF}, {0x20, 0x20, 0xE6, 0xFF},
        };
        GXSetTevOp(0, 0);
        GXSetAlphaCompare(6, 0x80, 0, 7, 0);
        BeginTexQuadsColored(1, 0xF, glows[lbl_4_bss_69580]);
        int y = pos->y - h;
        EmitTexQuadS16(&glow, pos->x - w - 1, y - 2, pos->x + w - 1, y + h2 * 2 - 2, 900);
        EndPrims2D();
        BeginTexQuadsColored(1, 0xF, color);
        lbl_4_bss_69580 = (lbl_4_bss_69580 + 1) % 6;
    }
    EmitTexQuadS16(&icon, pos->x - w, pos->y - h, pos->x + w, pos->y + h, 900);
    EndPrims2D();
    if (level != 0) {
        s8 digits[2];
        int n = DecimalDigits(level, digits);
        SetScreenProjection();
        Setup2DTexturedTinted();
        GXSetTevOp(0, 3);
        BeginTexQuadsPremultiplied(n, 3);
        for (int i = 0; i < n; i++) {
            int indent = level < 10 ? 6 : 0;
            int x = pos->x + ((2 - n + i) * 12 - 14 - indent);
            EmitTexQuadS16(&lbl_800F4848[digits[i]], x, pos->y - 12, x + 15, pos->y + 8, 0);
        }
        EndPrims2D();
    }
}
#pragma pop

// The map's creature at pos (its icon, team badge and undead mark). Only
// these SCreature fields (SCreature.h is not included here).
struct SCreature {
    u8 unk0[2];
    /* 0x002 */ u16 mKind;
    /* 0x004 */ u16 mFlags;
    u8 unk6[8];
    /* 0x00E */ s16 mHp;
    u8 unk10[0x3C];
    /* 0x04C */ s8 mTeam;
    u8 unk4D[0x169 - 0x4D];
    /* 0x169 */ u8 mHitTimer;
    u8 unk16A[5];
    /* 0x16F */ u8 m16F;
    u8 unk170[0x492 - 0x170];
    /* 0x492 */ u8 m492;
};

void GodDrawCreature(SCreature* c, ScreenPos* at) {
    f32 kx = 2.0f * lbl_4_bss_69588.mScaleX;
    f32 ky = 2.0f * lbl_4_bss_69588.mScaleY;
    s16 x = kx * (f32)(at->x - lbl_4_bss_695A4.x) / lbl_4_bss_69588.mWidth;
    int kind = c->mKind;
    s16 y = ky * (f32)(at->y - lbl_4_bss_695A4.y) / lbl_4_bss_69588.mHeight;
    GXColor color;
    if (c->mHp <= 0) {
        c->mHitTimer = 0;
        color.b = 0x80;
        color.g = 0x80;
        color.r = 0x80;
        color.a = 0xFF;
    } else if (c->m16F == 5) {
        color.r = 0x80;
        color.g = 0x70;
        color.b = 0x80;
        color.a = 0x60;
    } else if (c->mHitTimer != 0) {
        c->mHitTimer = c->mHitTimer - 1;
        color.r = 0xFF;
        color.b = 0x40;
        color.g = 0x40;
        color.a = 0xFF;
    } else {
        color.b = 0xFF;
        color.g = 0xFF;
        color.r = 0xFF;
        color.a = 0xFF;
    }
    s16 w; s16 h; s16 dy; int tex; int frame;
    w = 0x18;
    tex = sGodIcons[kind].mTexture;
    frame = sGodIcons[kind].mFrame;
    h = 0x24;
    dy = 0;
    if (tex == 0x35) {
        w = 0x60;
        h = 0x90;
        dy = 0x38;
    }
    if ((c->mFlags & 0x81) == 0x81 && c->m492 == 0) {
        tex = 0x3D;
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 3);
    GXSetZMode(0, 3, 0);
    GXSetChanMatColor(4, color);
    GXSetBlendMode(1, 1, 5, 0);
    GXSetTevOp(0, 0);
    BindTexture2DPalette(tex, frame);
    GXBegin(0x80, 0, 4);
    int top, x1, x0;
    top = y;
    x0 = x - w / 2;
    top -= h;
    int bottom = top + 0x10;
    x1 = x + w / 2;
    EmitTexQuadS16(&lbl_800F4508, x0, dy + bottom, x1, y + 0x10 + dy, 900);
    EndPrims2D();
    TexRect badge;
    u8 shown = 1;
    switch (c->mTeam) {
    case 0:
        badge = lbl_800F4738;
        break;
    case 1:
        badge = lbl_800F4768;
        break;
    case 2:
        badge = lbl_800F4758;
        break;
    case 3:
        badge = lbl_800F4748;
        break;
    case 4:
        badge = lbl_800F4728;
        break;
    case -2:
        badge = lbl_800F4778;
        break;
    default:
        shown = 0;
        break;
    }
    if (shown) {
        BeginTexQuadsPremultiplied(1, 3);
        EmitTexQuadS16(&badge, x0, top + 0xC, x1, top + 0x24, 900);
        EndPrims2D();
    }
    if (((CCreature*)c)->IsUndead()) {
        BeginTexQuadsPremultiplied(1, 0xF);
        EmitTexQuadS16(&lbl_800F4DA0, x0, bottom, x1, top + 0x28, 900);
        EndPrims2D();
    }
}

void GodShowCursor() {
    lbl_4_bss_6957C = 1;
}

void GodMapBounds(int map, ScreenPos* min, ScreenPos* max, ScreenPos* size); // GodMapRecords

// Shows the map of a zone.
void GodShowMap(int map) {
    GodView* v = &lbl_4_bss_69588;
    ScreenPos size;
    GodMapBounds(map, (ScreenPos*)&v->mMinX, (ScreenPos*)&v->mMaxX, &size);
    v->mMap = map;
    v->mScaleX = size.x;
    v->mScaleY = size.y;
    v->mWidth = v->mMaxX - v->mMinX;
    v->mHeight = v->mMaxY - v->mMinY;
    lbl_4_bss_6957C = 2;
    lbl_4_bss_695A4.x = -160.0f * (v->mWidth / v->mScaleX);
    lbl_4_bss_695A4.y = -120.0f * (v->mHeight / v->mScaleY);
}

void GodHide() {
    lbl_4_bss_6957C = 0;
}

void GodDrawMode0() {
    GodDrawFullscreen(0xD);
    fn_4_95B54(&gActingList);
    ScreenPos p;
    fn_4_95F24(&gActingList, &p);
    GodDrawCursor(p);
}

// The map, its overlays, the effects, the acting list and the cursor.
void GodDrawMap() {
    ScreenPos cur;
    fn_4_95F24(&gActingList, &cur);
    TexRect uv;
    uv.u0 = (f32)(lbl_4_bss_695A4.x - lbl_4_bss_69588.mMinX) / lbl_4_bss_69588.mWidth;
    uv.u1 = uv.u0 + 320.0f / lbl_4_bss_69588.mScaleX;
    uv.v0 = (f32)(lbl_4_bss_695A4.y - lbl_4_bss_69588.mMinY) / lbl_4_bss_69588.mHeight;
    uv.v1 = uv.v0 + 240.0f / lbl_4_bss_69588.mScaleY;
    SetScreenProjection();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 3);
    GXSetZMode(0, 3, 0);
    if (gActingList.mTransport->State() != 3) {
        HANG();
    }
    if (*((s8*)gActingList.mTransport + 0xC5)) {
        GXColor grey = {0x80, 0x80, 0x80, 0xFF};
        BeginTexQuadsColored(1, 0x45, grey);
    } else {
        BeginTexQuadsPremultiplied(1, 0x45);
    }
    EmitTexQuadS16(&uv, 0, 0, 0x280, 0x1E0, 900);
    EndPrims2D();
    u8 overlay = 0;
    f32 ox, oy;
    int tex;
    s16 w, h;
    if (lbl_4_bss_69588.mMap == 0x97 && (lbl_804D6DFA & 1)) {
        ox = 374.0f;
        tex = 0x13;
        oy = 128.0f;
        overlay = 1;
        w = 0xFB;
        h = 0x77;
    } else if (lbl_4_bss_69588.mMap == 0x75 && (lbl_804D6DFA & 2)) {
        ox = 315.0f;
        overlay = 1;
        oy = 359.0f;
        tex = 0x12;
        w = 0x57;
        h = 0x3F;
    }
    if (overlay) {
        GXColor black = {0x00, 0x00, 0x00, 0xFF};
        s16 x = (2.0f * (lbl_4_bss_69588.mScaleX * (((f32)lbl_4_bss_69588.mMinX + lbl_4_bss_69588.mWidth * (ox / lbl_4_bss_69588.mScaleX)) - (f32)lbl_4_bss_695A4.x)) / lbl_4_bss_69588.mWidth);
        s16 y = (2.0f * (lbl_4_bss_69588.mScaleY * (((f32)lbl_4_bss_69588.mMinY + lbl_4_bss_69588.mHeight * (oy / lbl_4_bss_69588.mScaleY)) - (f32)lbl_4_bss_695A4.y)) / lbl_4_bss_69588.mHeight);
        GXSetChanMatColor(4, black);
        Setup2DTexturedTinted();
        SetScreenProjection();
        GXSetNumTevStages(2);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOrder(1, 0, 0, 6);
        GXSetTevOp(0, 0);
        GXSetTevOp(1, 1);
        BeginTexQuadsPremultiplied(1, tex);
        EmitTexQuadS16(&lbl_800F4508, x, y, x + w * 2, y + h * 2, 900);
        EndPrims2D();
    }
    EffectDraw(0);
    fn_4_95B54(&gActingList);
    EffectDraw(1);
    GXColor black2 = {0x00, 0x00, 0x00, 0xFF};
    GXSetChanMatColor(4, black2);
    Setup2DTexturedTinted();
    SetScreenProjection();
    GXSetNumTevStages(2);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 0, 0, 6);
    GXSetTevOp(0, 0);
    GXSetTevOp(1, 1);
    BeginTexQuadsPremultiplied(4, 0x11);
    EmitTexQuadS16(&lbl_800F4BF8, 0, 0, 0x180, 0xAB, 900);
    EmitTexQuadS16(&lbl_800F4C08, 0, 0x138, 0x180, 0x1E0, 900);
    EmitTexQuadS16(&lbl_800F4C18, 0x100, 0, 0x280, 0xA8, 900);
    EmitTexQuadS16(&lbl_800F4C28, 0x100, 0x108, 0x280, 0x1E0, 900);
    EndPrims2D();
    ScreenPos p;
    GodCursorScreenPos(&p);
    GodDrawCursor(p);
}

void GodDrawMode1() {
    GodDrawFullscreen(0xE);
    ScreenPos p;
    fn_4_95F24(&gActingList, &p);
    fn_4_95B54(&gActingList);
    GodDrawCursor(p);
}

// The cursor: an animated hand and a pulsing ring.
void GodDrawCursor(ScreenPos pos) {
    u32 tick = lbl_4_bss_69584++;
    u32 frame = (tick >> 1) & 3;
    f32 v = 0.25f * (f32)((tick >> 3) & 1);
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    TexRect uv;
    uv.u0 = 0.25f * (f32)frame;
    uv.v0 = 0.5f + v;
    uv.u1 = 0.25f + uv.u0;
    uv.v1 = 0.25f + uv.v0;
    GXSetChanMatColor(4, white);
    SetScreenProjection();
    Setup2DColoredDepth();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 0);
    GXSetAlphaCompare(7, 0x80, 0, 7, 0);
    BeginTexQuadsPremultiplied(1, 0xF);
    EmitTexQuadS16(&uv, pos.x - 8, pos.y - 8, pos.x + 0x38, pos.y + 0x38, 900);
    EndPrims2D();
    GXColor ring = {0xFF, 0xFF, 0xFF, 0x00};
    u32 t = lbl_4_bss_69584 & 0x3F;
    ring.a = (0x40 - t) * 4;
    BeginTexQuadsAlphaBlend(1, 0xF, ring);
    int r = t / 3;
    int y = pos.y - 2;
    int x = pos.x - 2;
    EmitTexQuadS16(&lbl_800F4A88, x - (s16)r, y - (s16)r, (s16)r + x, (s16)r + y, 900);
    EndPrims2D();
}

void GodDrawFullscreen(int texture) {
    SetScreenProjection();
    Setup2DTexturedTinted();
    GXSetTevOp(0, 3);
    GXSetZMode(0, 3, 0);
    BeginTexQuadsPremultiplied(1, texture);
    EmitTexQuadS16(&lbl_800F4508, 0, 0, 0x280, 0x1E0, 900);
    EndPrims2D();
}

// A map point on the screen.
void GodMapToScreen(const Vec2* pos, ScreenPos* out) {
    f32 kx = 2.0f * lbl_4_bss_69588.mScaleX;
    f32 ky = 2.0f * lbl_4_bss_69588.mScaleY;
    out->x = kx * (pos->x - (f32)lbl_4_bss_695A4.x) / lbl_4_bss_69588.mWidth;
    out->y = ky * (pos->y - (f32)lbl_4_bss_695A4.y) / lbl_4_bss_69588.mHeight;
}

// The cursor on the screen, kept inside it.
void GodCursorScreenPos(ScreenPos* out) {
    ScreenPos p;
    fn_4_95F24(&gActingList, &p);
    f32 kx = 2.0f * lbl_4_bss_69588.mScaleX;
    f32 ky = 2.0f * lbl_4_bss_69588.mScaleY;
    s16 x = kx * (f32)(p.x - lbl_4_bss_695A4.x) / lbl_4_bss_69588.mWidth;
    s16 y = ky * (f32)(p.y - lbl_4_bss_695A4.y) / lbl_4_bss_69588.mHeight;
    if ((f32)x < 64.0f) {
        x = 0x40;
    }
    if ((f32)y < 64.0f) {
        y = 0x40;
    }
    if ((f32)x > 576.0f) {
        x = 0x240;
    }
    if ((f32)y > 416.0f) {
        y = 0x1A0;
    }
    out->x = x;
    out->y = y;
}
