// The zone name banner (client): on entering a new map, its name picture
// (texture 15) fades in over 15 frames, stays 60 and fades out over 30.
// Placeholder names.
#ifdef MODULE_ALONE
#ifdef MODULE_ALONE
#define lbl_3_bss_5B790 lbl_2_bss_4937C // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "alone/ZoneBanner.h"
#endif
#include "types.h"
#include "game/Zone.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
u8 IsTexture2DLoaded(int texture);    // whether the texture is loaded (main.dol)
void* Texture2DObj(int texture); // its GX object
u16 GXGetTexObjWidth(void* obj);
u16 GXGetTexObjHeight(void* obj);
void SetScreenProjection();
void Setup2DTexturedWhite();
void GXSetChanMatColor(int chan, TextColor color);
void DrawTexturePartScaled(f32 x, f32 y, f32 z, f32 sx, f32 sy, int texture, const void* rect); // a scaled texture piece
extern int lbl_3_bss_5B790; // the map last entered (EventCommands.cpp)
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

extern "C" void InitZoneBanner() {
    sState = 0;
    sTimer = 0;
    sAlpha = 0.0f;
}

extern "C" void UpdateZoneBanner() {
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

extern "C" void DrawZoneBanner() {
    if (IsTexture2DLoaded(15) && sState) {
        void* tex = Texture2DObj(15);
        f32 w = GXGetTexObjWidth(tex);
        f32 h = GXGetTexObjHeight(tex);
        SetScreenProjection();
        Setup2DTexturedWhite();
        static const TextColor sWhite = {0xFF, 0xFF, 0xFF, 0};
        TextColor color = sWhite;
        color.a = 255.0f * sAlpha;
        GXSetChanMatColor(4, color);
        TexPieceRect rect;
        rect.x0 = 0;
        rect.y0 = 0;
        rect.x1 = w;
        rect.y1 = h;
        DrawTexturePartScaled(320.0f - w, 120.0f - h, 900.0f, 2.0f, 2.0f, 15, &rect);
    }
}

extern "C" void StartZoneBannerIfNewMap() {
    Zone* zone = (Zone*)&gCamera;
    if (zone->mMap != lbl_3_bss_5B790) {
        sState = 1;
        sTimer = 0;
        sAlpha = 0.0f;
    }
}

extern "C" void HideZoneBanner() {
    sState = 0;
}
