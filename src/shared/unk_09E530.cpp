// The spot system (client unk_09E530, alone unk_034830; named by its pool's "SpotSystem"): the
// TCellArray<Spot> of the pulsing ground markers (unk_09ECDC), set up,
// released, updated and drawn as screen-space quads over the field.
// Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_09E530.h"
#endif
// The shared headers' leading .rodata blocks (game/HostRodata.h), in the
// client units' order; nothing references them.
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};
#include "game/ZonePools.h"
#include "game/common.h"

extern "C" {
typedef f32 Mtx44[4][4];
typedef f32 Mtx34[3][4];
struct SpotVec {
    f32 x, y, z;
};
void PSMTXMultVec(const Mtx34 m, const SpotVec* src, SpotVec* dst);
void PSMTX44MultVec(const Mtx44 m, const SpotVec* src, SpotVec* dst);
extern Mtx34 gTFHViewMtx;
extern Mtx44 gTFHProjMtx;
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetZCompLoc(u8 before);
void GXSetZMode(u8 test, int func, u8 update);
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetCullMode(int mode);
void GXClearVtxDesc();
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, u8 frac);
void GXSetNumChans(u8 n);
void GXSetNumTevStages(u8 n);
void GXSetNumTexGens(u8 n);
void GXSetTexCoordGen2(int dst, int func, int src, int mtx, u8 normalize, int pt);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTevOp(int stage, int mode);
void GXBegin(int type, int fmt, u16 count);
void SetScreenProjection();
void ClearDepthToFar();
void BindTexture2D(int a);
void Setup2DColoredDepth();
void DrawFilledRect(int x, int y, int z, int w, int h, const Color* color);
extern s8 lbl_3_bss_5B78C;  // spots are drawn
extern u8 lbl_3_bss_5B789;  // the field's shade
extern u8* gLocalPlayer;
// The screen's viewport (placeholder).
struct Viewport {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u16 mWidth;
    /* 0x6 */ u16 mHeight;
    /* 0x8 */ u8 unk8[2];
    /* 0xA */ u16 mX;
    /* 0xC */ u16 mY;
};
extern Viewport lbl_801ACACC;
}

// The GX write-gather pipe (dolphin/gx/GXVert.h pulls in the C library).
union PPCWGPipe {
    f32 f32;
};
volatile PPCWGPipe GXWGFifo : 0xCC008000;

// A colour as plain bytes (initialized from .rodata).
struct SpotColor {
    u8 r, g, b, a;
};

// A marker (unk_09ECDC's).
struct Spot {
    /* 0x00 */ SpotVec mPos;
    /* 0x0C */ f32 mHeight;
    /* 0x10 */ f32 mPhase;
    /* 0x14 */ int mState;
    /* 0x18 */ s8 mDone;
};

TCellArray<Spot> lbl_3_bss_5F728; // the spots
#define sSpots lbl_3_bss_5F728

extern "C" {
void SpotFree(Spot* s);  // frees it (unk_09ECDC)
void UpdateSpot(Spot* s);  // a frame
void FinishSpotIfShrinking(Spot* s);  // stops it

void CreateSpotSystem() {
#ifdef MODULE_ALONE
    sSpots.Create(2, 0x1C, 0x30, (int)"SpotSystem"); // alone: room for 48
#else
    sSpots.Create(2, 0x1C, 0x41, (int)"SpotSystem");
#endif
}

void DestroySpotSystem() {
    if (sSpots.mFlags & CellArray::FLAG_INIT) {
        CellArrayIterator3 it(&sSpots);
        while (!it.IsEnd()) {
            SpotFree((Spot*)it.Get());
            it.Next();
        }
        sSpots.Release();
    }
}

void fn_3_9E5D8() {}

void FinishShrinkingSpots() {
    CellArray::Iterator it(&sSpots);
    while (!it.IsEnd()) {
        Spot* s = (Spot*)it.Get();
        FinishSpotIfShrinking(s);
        if (s->mDone) {
            SpotFree(s);
        }
        it.Next();
    }
}

void UpdateSpots() {
    CellArray::Iterator it(&sSpots);
    while (!it.IsEnd()) {
        Spot* s = (Spot*)it.Get();
        UpdateSpot(s);
        if (s->mDone) {
            SpotFree(s);
        }
        it.Next();
    }
}

// Draws the spots as quads, then shades the field behind them.
void DrawSpots() {
    if (lbl_3_bss_5B78C) {
    u8 menu = 0;
    if (gLocalPlayer[0x72D] && *(u32*)(gLocalPlayer + 0x730) >= 4) {
        menu = 1;
    }
    switch (menu) {
    case 0:
    SetScreenProjection();
    ClearDepthToFar();
    SetScreenProjection();
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(0);
    GXSetBlendMode(0, 4, 5, 0);
    GXSetZCompLoc(0);
    GXSetZMode(1, 7, 1);
    GXSetAlphaCompare(1, 0x80, 0, 7, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevOp(0, 3);
    BindTexture2D(6);
    SpotVec origin = {0.0f, 0.0f, 0.0f};
    Viewport* vp = &lbl_801ACACC;
    origin.x = (f32)(vp->mX - 0x28);
    origin.y = (f32)(int)vp->mY;
    CellArrayIterator3 it(&sSpots);
    while (!it.IsEnd()) {
        Spot* s = (Spot*)it.Get();
        SpotVec pos = s->mPos;
        SpotVec size = {0.0f, 0.0f, 0.0f};
        size.y = s->mHeight;
        if (!(size.y <= 0.0f)) {
            PSMTXMultVec(gTFHViewMtx, &pos, &pos);
            if (!(pos.z >= 0.0f)) {
                size.z = pos.z;
                PSMTX44MultVec(gTFHProjMtx, &pos, &pos);
                PSMTX44MultVec(gTFHProjMtx, &size, &size);
                if (!(pos.x + size.y <= -1.0f) && !(pos.x - size.y >= 1.0f) && !(pos.y + size.y <= -1.0f) &&
                    !(pos.y - size.y >= 1.0f)) {
                    f32 u = 0.5f + pos.x / 2.0f;
                    f32 v = 0.5f + -0.5f * pos.y;
                    size.y = 0.5f * size.y * (f32)vp->mHeight;
                    size.x = size.y / 0.8958333f;
                    pos.x = origin.x + u * (f32)vp->mWidth;
                    pos.y = origin.y + v * (f32)vp->mHeight;
                    GXBegin(0x80, 0, 4);
                    GXWGFifo.f32 = pos.x - size.x;
                    GXWGFifo.f32 = pos.y - size.y;
                    GXWGFifo.f32 = -80.0f;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = pos.x + size.x;
                    GXWGFifo.f32 = pos.y - size.y;
                    GXWGFifo.f32 = -80.0f;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = pos.x + size.x;
                    GXWGFifo.f32 = pos.y + size.y;
                    GXWGFifo.f32 = -80.0f;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = pos.x - size.x;
                    GXWGFifo.f32 = pos.y + size.y;
                    GXWGFifo.f32 = -80.0f;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = 1.0f;
                }
            }
        }
        it.Next();
    }
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    Setup2DColoredDepth();
    GXSetZMode(1, 3, 0);
    SpotColor shade = {0, 0, 0, 0};
    shade.a = lbl_3_bss_5B789;
    DrawFilledRect(0, 0, -0x46, 0x280, 0x1E0, (const Color*)&shade);
    break;
    }
    }
}
}
