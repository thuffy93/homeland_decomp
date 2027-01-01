// Icons of their own for a mod's characters on the maps the host sees as the god.
//
// The original has a texture and a set of colors for every creature kind (sGodIcons), and
// all of its texture slots are taken. tools/godview.py compiles this, adds it to server.rel,
// gives the new kinds texture numbers from FIRST_ICON on, and has GodDrawCreature call
// GodIconBind where it chose the texture.
#include "types.h"

#define FIRST_ICON 0x1000
#define ICON_WIDTH 24
#define ICON_HEIGHT 32
#define ICON_SIZE (ICON_WIDTH * ICON_HEIGHT * 2) // RGB5A3

struct GXTexObj {
    u32 mData[8];
};

extern "C" {
extern u8 gGodIconPictures[];
void BindTexture2DPalette(int texture, int palette);
void DCStoreRange(void* start, u32 size);
void GXInitTexObj(GXTexObj* object, void* picture, u16 width, u16 height, int format, int wrapS, int wrapT, u8 mipmap);
void GXInitTexObjLOD(GXTexObj* object, int minFilter, int magFilter, f32 minLod, f32 maxLod, f32 bias, u8 clamp,
                     u8 edge, int aniso);
void GXLoadTexObj(GXTexObj* object, int map);
}

extern "C" void GodIconBind(int texture, int palette) {
    if (texture < FIRST_ICON) {
        BindTexture2DPalette(texture, palette);
        return;
    }
    u8* picture = gGodIconPictures + (texture - FIRST_ICON) * ICON_SIZE;
    DCStoreRange(picture, ICON_SIZE); // the graphics chip reads past the cache
    GXTexObj object;
    GXInitTexObj(&object, picture, ICON_WIDTH, ICON_HEIGHT, 5, 0, 0, 0); // RGB5A3, clamped
    GXInitTexObjLOD(&object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0); // the nearest pixel
    GXLoadTexObj(&object, 0);
}
