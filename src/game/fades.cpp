// main.dol 0x800308CC-0x800317CC: full-screen overlays (fades). Four layers,
// each drawn in one of three passes (its group), show a plain color, a fade
// to or from black or white, a fade between two colors, an iris wipe through
// a texture, or the black "special" fade of layer 0. Names are guesses; the
// functions other code calls keep their fn_ names.

typedef f32 Mtx[3][4];

// A plain color (copied by words where aligned).
struct RGBA {
    u8 r, g, b, a;
};

// The layers' colors, copied member by member like Color (whose implicit
// copy members would defer every function using them to the end of the
// TU).
struct LayerColor {
    LayerColor() {}
    LayerColor(const LayerColor& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
    LayerColor& operator=(const LayerColor& o) {
        r = o.r;
        g = o.g;
        b = o.b;
        a = o.a;
        return *this;
    }

    u8 r, g, b, a;
};

#define AS_RGBA(c) (*(const RGBA*)&(c))
#define AS_LAYER(c) (*(const LayerColor*)&(c))

extern "C" {
double pow(double x, double y);

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void GXLoadTexMtxImm(const Mtx m, u32 id, u32 type);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 ptMtx);
void GXSetTevOp(int stage, int mode);
void GXSetZCompLoc(u8 beforeTex);
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetBlendMode(int type, int src, int dst, int op);

// Colour interpolation (color.cpp).
LayerColor BlendColors(LayerColor a, LayerColor b, f32 t);
// 2D drawing (draw_2d.cpp).
void Setup2DTexturedTinted();
void Setup2DColoredDepth();
void DrawFilledRect(int a, int x0, int y0, int x1, int y1, const RGBA* color);
void DrawTexturedRectColored(int a, int x0, int y0, int x1, int y1, const RGBA* color, int texture);
void SetScreenProjection();

extern u8 lbl_804D75A0; // clear the EFB on copy (video.cpp)

void ClearScreenLayer(int i);
void SetLayerBlack(int i);
void SetLayerWhite(int i);
void DrawScreenLayer(int i);
void FillScreenBlack(int i);
void SetLayerColorMode(int i, int mode);
void SetLayerColor(int i, LayerColor color);
void StartLayerFadeBlack(int i, s8 reverse, s16 duration);
void StartLayerFadeWhite(int i, s8 reverse, s16 duration);
void EndSpecialFade();

void DrawColorLayer(int i);
void UpdateLayerFadeBlack(int i);
void UpdateLayerFadeWhite(int i);
void UpdateLayerFadeColor(int i);
void DrawSpecialFade(int i);
void UpdateIrisWipe(int i);
void DrawIrisWipe(int i);
}

enum {
    LAYER_NONE,
    LAYER_BLACK,
    LAYER_WHITE,
    LAYER_COLOR,
    LAYER_FADE_BLACK, // to black (from black if reversed)
    LAYER_FADE_WHITE,
    LAYER_FADE_COLOR, // from mFrom to mTo
    LAYER_IRIS,
    LAYER_SPECIAL,
};

struct ScreenSize {
    ScreenSize& operator=(const ScreenSize& o) {
        mWidth = o.mWidth;
        mHeight = o.mHeight;
        return *this;
    }
    u16 mWidth;
    u16 mHeight;
};

// 0x2C bytes.
struct ScreenLayer {
    ScreenLayer() {}

    /* 0x00 */ int mType;
    /* 0x04 */ int mGroup; // the pass it is drawn in
    /* 0x08 */ int mTexture;
    /* 0x0C */ int mMode; // 1: additive
    /* 0x10 */ LayerColor mColor;
    /* 0x14 */ LayerColor mFrom;
    /* 0x18 */ LayerColor mTo;
    /* 0x1C */ ScreenSize mSize;
    /* 0x20 */ f32 mScale;
    /* 0x24 */ s16 mDuration;
    /* 0x26 */ s16 mFrame;
    /* 0x28 */ s8 mReverse;
};

typedef void (*LayerFunc)(int i);

static const int sIrisTextures[] = {6, 7, 8, 9};
static LayerFunc sDrawFuncs[] = {
    DrawColorLayer, DrawColorLayer, DrawColorLayer, DrawColorLayer, DrawColorLayer,
    DrawColorLayer, DrawColorLayer, DrawIrisWipe, DrawSpecialFade,
};
static LayerFunc sUpdateFuncs[] = {
    0, 0, 0, 0, UpdateLayerFadeBlack, UpdateLayerFadeWhite, UpdateLayerFadeColor, UpdateIrisWipe, 0,
};

// The REL code reads these by their addresses' names.
ScreenLayer lbl_804605AC[4];
s8 lbl_804D7D60; // layer 0's special fade was drawn this frame

extern "C" void InitScreenLayers() {
    for (u32 i = 0; i < 4; i++) {
        lbl_804605AC[i].mGroup = 0;
        ClearScreenLayer(i);
    }
    lbl_804D7D60 = 0;
}

extern "C" void fn_80030934() {
}

extern "C" void ClearLayers1And3() {
    ClearScreenLayer(1);
    ClearScreenLayer(3);
}

extern "C" void SetLayerBlack(int i) {
    lbl_804605AC[i].mType = LAYER_BLACK;
    lbl_804605AC[i].mMode = 0;
    lbl_804605AC[i].mColor = AS_LAYER(COLOR_BLACK);
}

extern "C" void SetLayerWhite(int i) {
    lbl_804605AC[i].mType = LAYER_WHITE;
    lbl_804605AC[i].mMode = 0;
    lbl_804605AC[i].mColor = AS_LAYER(COLOR_WHITE);
}

extern "C" void ClearScreenLayer(int i) {
    lbl_804605AC[i].mType = LAYER_NONE;
    lbl_804605AC[i].mMode = 0;
    lbl_804605AC[i].mColor = AS_LAYER(COLOR_CLEAR);
}

// Fades the layer out (back from its color).
extern "C" void FadeLayerOut(int i, s16 duration) {
    int type = lbl_804605AC[i].mType;
    if (type == LAYER_BLACK || type == LAYER_FADE_BLACK) {
        StartLayerFadeBlack(i, 1, duration);
    } else if (type == LAYER_WHITE || type == LAYER_FADE_WHITE) {
        StartLayerFadeWhite(i, 1, duration);
    } else {
        StartLayerFadeBlack(i, 1, duration);
    }
}

extern "C" void UpdateScreenLayers() {
    for (int i = 3; i >= 0; i--) {
        LayerFunc f = sUpdateFuncs[lbl_804605AC[i].mType];
        if (f) {
            f(i);
        }
    }
}

extern "C" void DrawScreenLayersGroup1() {
    for (int i = 3; i >= 0; i--) {
        if (lbl_804605AC[i].mGroup == 1) {
            DrawScreenLayer(i);
        }
    }
}

extern "C" void DrawScreenLayersGroup2() {
    for (int i = 3; i >= 0; i--) {
        if (lbl_804605AC[i].mGroup == 2) {
            DrawScreenLayer(i);
        }
    }
}

extern "C" void DrawScreenLayersGroup0() {
    for (int i = 3; i >= 0; i--) {
        if (lbl_804605AC[i].mGroup == 0 && (!lbl_804D7D60 || lbl_804605AC[i].mType == LAYER_SPECIAL)) {
            DrawScreenLayer(i);
        }
    }
}

extern "C" void DrawScreenLayer(int i) {
    int type = lbl_804605AC[i].mType;
    if (!(type < 9)) {
        while (true) {}
    }
    sDrawFuncs[type](i);
}

extern "C" void FillScreenBlack(int i) {
    SetScreenProjection();
    Setup2DColoredDepth();
    DrawFilledRect(0, 0, 0, 640, 480, &AS_RGBA(COLOR_BLACK));
}

extern "C" void SetLayerColorMode(int i, int mode) {
    lbl_804605AC[i].mType = LAYER_COLOR;
    lbl_804605AC[i].mMode = mode;
    lbl_804605AC[i].mColor = AS_LAYER(COLOR_BLACK);
}

// The layer's color (a copy on the stack; the original returns its address).
extern "C" LayerColor* ScreenLayerColor(int i) {
    LayerColor color = lbl_804605AC[i].mColor;
    return &color;
}

extern "C" void SetLayerColor(int i, LayerColor color) {
    lbl_804605AC[i].mColor = color;
}

extern "C" void DrawColorLayer(int i) {
    if (lbl_804605AC[i].mMode != 0 || lbl_804605AC[i].mColor.a != 0) {
        SetScreenProjection();
        Setup2DColoredDepth();
        switch (lbl_804605AC[i].mMode) {
        case 1:
            GXSetBlendMode(1, 1, 1, 0);
            break;
        case 0:
        default:
            break;
        }
        DrawFilledRect(0, 0, 0, 640, 480, (RGBA*)&lbl_804605AC[i].mColor);
    }
}

extern "C" void StartLayerFadeBlack(int i, s8 reverse, s16 duration) {
    lbl_804605AC[i].mType = LAYER_FADE_BLACK;
    lbl_804605AC[i].mReverse = reverse;
    lbl_804605AC[i].mDuration = duration;
    lbl_804605AC[i].mFrame = 0;
    lbl_804605AC[i].mMode = 0;
}

extern "C" void UpdateLayerFadeBlack(int i) {
    ScreenLayer* layer = &lbl_804605AC[i];
    if (layer->mFrame >= layer->mDuration) {
        if (layer->mReverse) {
            ClearScreenLayer(i);
        } else {
            SetLayerBlack(i);
        }
    } else {
        f32 t = (f32)layer->mFrame / (f32)layer->mDuration;
        if (layer->mReverse) {
            t = 1.0f - t;
        }
        layer->mColor = AS_LAYER(COLOR_BLACK);
        layer->mColor.a = 255.0f * t;
    }
    layer->mFrame++;
}

extern "C" void StartLayerFadeWhite(int i, s8 reverse, s16 duration) {
    lbl_804605AC[i].mType = LAYER_FADE_WHITE;
    lbl_804605AC[i].mReverse = reverse;
    lbl_804605AC[i].mDuration = duration;
    lbl_804605AC[i].mFrame = 0;
    lbl_804605AC[i].mMode = 0;
}

extern "C" void UpdateLayerFadeWhite(int i) {
    ScreenLayer* layer = &lbl_804605AC[i];
    if (layer->mFrame >= layer->mDuration) {
        if (layer->mReverse) {
            ClearScreenLayer(i);
        } else {
            SetLayerWhite(i);
        }
    } else {
        f32 t = (f32)layer->mFrame / (f32)layer->mDuration;
        if (layer->mReverse) {
            t = 1.0f - t;
        }
        layer->mColor = AS_LAYER(COLOR_WHITE);
        layer->mColor.a = 255.0f * t;
    }
    layer->mFrame++;
}

extern "C" void StartLayerFadeColor(int i, LayerColor to, s16 duration) {
    lbl_804605AC[i].mType = LAYER_FADE_COLOR;
    lbl_804605AC[i].mDuration = duration;
    lbl_804605AC[i].mFrame = 0;
    lbl_804605AC[i].mFrom = lbl_804605AC[i].mColor;
    lbl_804605AC[i].mTo = to;
    lbl_804605AC[i].mMode = 0;
}

extern "C" void UpdateLayerFadeColor(int i) {
    ScreenLayer* layer = &lbl_804605AC[i];
    if (layer->mFrame >= layer->mDuration) {
        SetLayerColorMode(i, layer->mMode);
        SetLayerColor(i, lbl_804605AC[i].mTo);
    } else {
        layer->mColor = BlendColors(layer->mFrom, layer->mTo, (f32)layer->mFrame / (f32)layer->mDuration);
    }
    layer->mFrame++;
}

// Starts the special fade (layer 0).
extern "C" void StartSpecialFade(s16 duration) {
    ScreenLayer* layer = &lbl_804605AC[0];
    layer->mType = LAYER_SPECIAL;
    layer->mReverse = 0;
    layer->mDuration = duration;
    layer->mFrame = 0;
    layer->mGroup = 0;
    lbl_804D75A0 = 0;
}

extern "C" void EndSpecialFade() {
    SetLayerBlack(0);
    lbl_804D75A0 = 1;
    lbl_804D7D60 = 0;
}

extern "C" void DrawSpecialFade(int i) {
    ScreenLayer* layer = &lbl_804605AC[i];
    if (i != 0) {
        while (true) {}
    }
    if (layer->mGroup != 0) {
        while (true) {}
    }
    RGBA color = AS_RGBA(COLOR_BLACK);
    f32 t = (f32)layer->mFrame / (f32)layer->mDuration;
    if (t >= 1.0f) {
        FillScreenBlack(i);
    } else if (!(t <= 0.0f)) {
        f32 step = 1.0f / (f32)layer->mDuration;
        color.a = 255.0f * (step / ((1.0f - t) + step));
        SetScreenProjection();
        Setup2DColoredDepth();
        DrawFilledRect(0, 0, 0, 640, 480, &color);
    }
    lbl_804D7D60 = 1;
    layer->mFrame++;
    if (layer->mFrame > layer->mDuration) {
        EndSpecialFade();
    }
}

// Starts an iris wipe through texture (of size size, at scale).
extern "C" void StartIrisWipe(int i, s8 reverse, s16 duration, int texture, ScreenSize size, f32 scale) {
    if (size.mWidth > 640) {
        while (true) {}
    }
    if (size.mHeight > 480) {
        while (true) {}
    }
    lbl_804605AC[i].mType = LAYER_IRIS;
    lbl_804605AC[i].mReverse = reverse;
    lbl_804605AC[i].mDuration = duration;
    lbl_804605AC[i].mTexture = texture;
    lbl_804605AC[i].mScale = scale;
    lbl_804605AC[i].mSize = size;
    lbl_804605AC[i].mFrame = 0;
}

extern "C" void UpdateIrisWipe(int i) {
    ScreenLayer* layer = &lbl_804605AC[i];
    if (layer->mFrame >= layer->mDuration) {
        if (layer->mReverse) {
            ClearScreenLayer(i);
        } else {
            SetLayerBlack(i);
        }
    }
    layer->mFrame++;
}

extern "C" void DrawIrisWipe(int i) {
    ScreenLayer* layer = &lbl_804605AC[i];
    f32 t = (f32)layer->mFrame / (f32)layer->mDuration;
    if (layer->mReverse) {
        t = 1.0f - t;
    }
    if (t >= 1.0f) {
        FillScreenBlack(i);
        return;
    }
    if (t <= 0.0f) {
        return;
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    f32 p = pow(1.0f - t, 2.0);
    f32 size = 0.5f * (layer->mScale * (960.0f * p));
    Mtx scale;
    Mtx m;
    PSMTXTrans(m, -(layer->mSize.mWidth - size) / 640.0f, -(layer->mSize.mHeight - size) / 480.0f, 0.0f);
    f32 k = 32.0f / size;
    PSMTXScale(scale, 10.0f * k, 7.5f * k, 1.0f);
    PSMTXConcat(scale, m, m);
    GXLoadTexMtxImm(m, 30, 1);
    GXSetTexCoordGen2(0, 1, 4, 30, 0, 125);
    GXSetTevOp(0, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x80, 0, 7, 0);
    RGBA color = AS_RGBA(COLOR_BLACK);
    DrawTexturedRectColored(0, 0, 0, 640, 480, &color, sIrisTextures[layer->mTexture]);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
}
