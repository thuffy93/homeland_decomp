#ifndef GAME_MAIN_TFHGX_H
#define GAME_MAIN_TFHGX_H

// The parts of dolphin/gx the TFH code uses. The SDK headers drag in the
// SDK's libc headers, which the game build can't see, so the declarations
// are copied from dolphin/gx/GXEnum.h and GXStruct.h.
typedef enum _GXAttr {
    GX_VA_PNMTXIDX,
    GX_VA_TEX0MTXIDX,
    GX_VA_TEX1MTXIDX,
    GX_VA_TEX2MTXIDX,
    GX_VA_TEX3MTXIDX,
    GX_VA_TEX4MTXIDX,
    GX_VA_TEX5MTXIDX,
    GX_VA_TEX6MTXIDX,
    GX_VA_TEX7MTXIDX,
    GX_VA_POS,
    GX_VA_NRM,
    GX_VA_CLR0,
    GX_VA_CLR1,
    GX_VA_TEX0,
    GX_VA_TEX1,
    GX_VA_TEX2,
    GX_VA_TEX3,
    GX_VA_TEX4,
    GX_VA_TEX5,
    GX_VA_TEX6,
    GX_VA_TEX7,
    GX_POS_MTX_ARRAY,
    GX_NRM_MTX_ARRAY,
    GX_TEX_MTX_ARRAY,
    GX_LIGHT_ARRAY,
    GX_VA_NBT,
    GX_VA_MAX_ATTR,
    GX_VA_NULL = 0xFF
} GXAttr;

typedef enum _GXAttrType {
    GX_NONE,
    GX_DIRECT,
    GX_INDEX8,
    GX_INDEX16
} GXAttrType;

typedef struct _GXVtxDescList {
    GXAttr attr;
    GXAttrType type;
} GXVtxDescList;

// Opaque GX objects (dolphin/gx/GXStruct.h).
typedef struct _GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct _GXTlutObj {
    u32 dummy[3];
} GXTlutObj;

typedef struct _GXLightObj {
    u32 dummy[16];
} GXLightObj;

extern "C" {
void GXInitTexObj(GXTexObj* obj, void* image, u16 width, u16 height, u32 format, u32 wrapS, u32 wrapT, u8 mipmap);
void GXInitTexObjCI(GXTexObj* obj, void* image, u16 width, u16 height, u32 format, u32 wrapS, u32 wrapT, u8 mipmap,
                    u32 tlutName);
void GXInitTexObjLOD(GXTexObj* obj, u32 minFilt, u32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp,
                     u8 doEdgeLod, u32 maxAniso);
void GXInitTexObjTlut(GXTexObj* obj, u32 tlutName);
void GXLoadTexObj(GXTexObj* obj, u32 id);
void GXInitTlutObj(GXTlutObj* obj, void* lut, u32 format, u16 entries);
void GXLoadTlut(GXTlutObj* obj, u32 tlutName);
void GXInitLightAttn(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightSpot(GXLightObj* obj, f32 cutoff, u32 spotFunc);
void GXInitLightDistAttn(GXLightObj* obj, f32 refDistance, f32 refBrightness, u32 distFunc);
void GXInitLightPos(GXLightObj* obj, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj* obj, f32 nx, f32 ny, f32 nz);
void GXInitSpecularDir(GXLightObj* obj, f32 nx, f32 ny, f32 nz);
void GXLoadLightObjImm(GXLightObj* obj, u32 light);
}

#define GXInitLightShininess(lobj, shininess) \
    (GXInitLightAttn(lobj, 0.0F, 0.0F, 1.0F, (shininess) / 2.0F, 0.0F, 1.0F - (shininess) / 2.0F))

#endif
