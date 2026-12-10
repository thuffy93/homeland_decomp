// The zone name banner (client): on entering a new map, its name picture
// (texture 15) fades in over 15 frames, stays 60 and fades out over 30.
// Placeholder names.
#ifdef MODULE_ALONE
#ifdef MODULE_ALONE
#define lbl_3_bss_5B790 lbl_2_bss_4937C // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "alone/unk_05A508.h"
#endif
#include "types.h"
#include "game/Zone.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
u8 fn_8002E97C(int texture);    // whether the texture is loaded (main.dol)
void* fn_8002ED08(int texture); // its GX object
u16 GXGetTexObjWidth(void* obj);
u16 GXGetTexObjHeight(void* obj);
void fn_8002FF78();
void fn_8002F230();
void GXSetChanMatColor(int chan, TextColor color);
void fn_8003040C(f32 x, f32 y, f32 z, f32 sx, f32 sy, int texture, const void* rect); // a scaled texture piece
extern int lbl_3_bss_5B790; // the map last entered (unk_07FD90.cpp)
}

struct TexPieceRect {
    int x0;
    int y0;
    int x1;
    int y1;
};

static int sState; // 0 off, 1 fading in, 2 shown, 3 fading out
static f32 sAlpha;
static s16 sTimer;

extern "C" void fn_3_5A508() {
    sState = 0;
    sTimer = 0;
    sAlpha = 0.0f;
}

extern "C" void fn_3_5A52C() {
    switch (sState) {
    case 0:
        break;
    case 1:
        sTimer++;
        sAlpha = (f32)sTimer / 15.0f;
        if (sTimer >= 15) {
            sState = 2;
            sTimer = 0;
        }
        break;
    case 2:
        ++sTimer;
        sAlpha = 1.0f;
        if (sTimer >= 60) {
            sState = 3;
            sTimer = 0;
        }
        break;
    case 3:
        ++sTimer;
        sAlpha = (f32)(30 - sTimer) / 30.0f;
        if (sTimer >= 30) {
            sState = 0;
        }
        break;
    }
    f32 a = sAlpha;
    a = a < 1.0f ? a : 1.0f;
    a = a > 0.0f ? a : 0.0f;
    sAlpha = a;
}

extern "C" void fn_3_5A678() {
    if (fn_8002E97C(15) && sState) {
        void* tex = fn_8002ED08(15);
        f32 w = GXGetTexObjWidth(tex);
        f32 h = GXGetTexObjHeight(tex);
        fn_8002FF78();
        fn_8002F230();
        static const TextColor sWhite = {0xFF, 0xFF, 0xFF, 0};
        TextColor color = sWhite;
        color.a = 255.0f * sAlpha;
        GXSetChanMatColor(4, color);
        TexPieceRect rect;
        rect.x0 = 0;
        rect.y0 = 0;
        rect.x1 = w;
        rect.y1 = h;
        fn_8003040C(320.0f - w, 120.0f - h, 900.0f, 2.0f, 2.0f, 15, &rect);
    }
}

extern "C" void fn_3_5A7D4() {
    Zone* zone = (Zone*)&gCamera;
    if (zone->mMap != lbl_3_bss_5B790) {
        sState = 1;
        sTimer = 0;
        sAlpha = 0.0f;
    }
}

extern "C" void fn_3_5A818() {
    sState = 0;
}
