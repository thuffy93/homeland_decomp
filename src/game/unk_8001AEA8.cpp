// main.dol 0x8001AEA8-0x8001B364: video setup and the double-buffered frame
// swap: the render mode, GX FIFO and two external frame buffers, and the
// pre-retrace callback that shows a finished frame every sInterval retraces.
// unk_8001AD78 calls fn_8001AEA8(2); the REL's ModeReset calls fn_8001B09C.
// Names are guesses. Draft: RetraceCallback's interval test compiles to blt
// where the original has bge/b (one instruction longer).

// From dolphin/gx and dolphin/vi (the SDK headers need the SDK's libc).
struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
    /* 0x0A */ u16 viXOrigin;
    /* 0x0C */ u16 viYOrigin;
    /* 0x0E */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ u32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
};

struct GXColor {
    u8 r, g, b, a;
};

enum {
    GX_FALSE = 0,
    GX_TRUE = 1,
    GX_PF_RGB8_Z24 = 0,
    GX_PF_RGB565_Z16 = 2,
    GX_ZC_LINEAR = 0,
    GX_GM_1_0 = 0,
    GX_LEQUAL = 3,
};

extern "C" {
extern GXRenderModeObj GXNtsc480IntDf;
void* GXInit(void* base, u32 size);
void GXAdjustForOverscan(const GXRenderModeObj* rmin, GXRenderModeObj* rmout, u16 hor, u16 ver);
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
u32 GXSetDispCopyYScale(f32 vscale);
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetCopyFilter(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]);
void GXSetPixelFmt(int pix_fmt, int z_fmt);
void GXSetDispCopyGamma(int gamma);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXCopyDisp(void* dest, u8 clear);
void GXSetZMode(u8 compare_enable, int func, u8 update_enable);
void GXSetColorUpdate(u8 update_enable);
void GXDrawDone(void);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void VIInit(void);
void VIConfigure(const GXRenderModeObj* rm);
void VIFlush(void);
void VIWaitForRetrace(void);
void VISetNextFrameBuffer(void* fb);
void VISetBlack(int black);
typedef void (*VIRetraceCallback)(u32 retraceCount);
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
void OSYieldThread(void);
void fn_8001AEA8(u32 interval);
void fn_8001B09C(void);
}

#define XFB_SIZE 0x8C000

static GXRenderModeObj sRenderMode;
static u8 sFifo[0x40000] __attribute__((aligned(32)));
static u8 sXfbMemory[XFB_SIZE * 2];
static u32 sInterval = 1; // retraces per frame
static u32 sFrame;
static u32 sRetraceCount;
static u32 sLastSwap;
static u8 sSwapPending;
static u8 sSwapDone;
static void* sXfb[2];
static u8 sClearOnCopy;
static s8 sManualSwap;

static void RetraceCallback(u32 count);
void EndFrame();

extern "C" void fn_8001AEA8(u32 interval) {
    sSwapPending = 0;
    sInterval = interval;
    sFrame = 0;
    sRetraceCount = 0;
    sLastSwap = 0;
    sSwapDone = 0;
    sClearOnCopy = 1;
    sManualSwap = 0;
    VIInit();
    GXAdjustForOverscan(&GXNtsc480IntDf, &sRenderMode, 0, 16);
    VIConfigure(&sRenderMode);
    GXInit(sFifo, sizeof(sFifo));
    u16 xfbHeight = GXSetDispCopyYScale(GXGetYScaleFactor(sRenderMode.efbHeight, sRenderMode.xfbHeight));
    GXSetDispCopySrc(0, 0, sRenderMode.fbWidth, sRenderMode.efbHeight);
    GXSetDispCopyDst(sRenderMode.fbWidth, xfbHeight);
    GXSetCopyFilter(sRenderMode.aa, sRenderMode.sample_pattern, GX_TRUE, sRenderMode.vfilter);
    if (sRenderMode.aa) {
        GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
    } else {
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    }
    GXSetDispCopyGamma(GX_GM_1_0);
    GXSetViewport(0.0f, 0.0f, sRenderMode.fbWidth, sRenderMode.efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, sRenderMode.fbWidth, sRenderMode.efbHeight);
    if ((u32)(((u16)(sRenderMode.fbWidth + 15) & ~15) * sRenderMode.xfbHeight * 2) != XFB_SIZE) {
        while (true) {
        }
    }
    sXfb[0] = sXfbMemory;
    sXfb[1] = sXfbMemory + XFB_SIZE;
    static const GXColor clear = {0, 0, 0, 0};
    GXSetCopyClear(clear, 0xFFFFFF);
    GXCopyDisp(sXfb[0], GX_TRUE);
    VISetPreRetraceCallback(RetraceCallback);
    VISetBlack(0);
}

extern "C" void fn_8001B09C(void) {
    VISetBlack(1);
    static const GXColor clear = {0, 0, 0, 0};
    GXSetCopyClear(clear, 0xFFFFFF);
    GXCopyDisp(sXfb[sFrame & 1], GX_TRUE);
    EndFrame();
    GXDrawDone();
}

// Copies the finished frame out and waits for the retrace callback to show
// it.
void EndFrame() {
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXCopyDisp(sXfb[sFrame & 1], sClearOnCopy);
    GXDrawDone();
    sSwapDone = 0;
    sSwapPending = 1;
    if (sManualSwap) {
        RetraceCallback(0);
        VIWaitForRetrace();
    }
    while (!sSwapDone) {
        OSYieldThread();
    }
}

static inline int SwapDue() {
    if (sRetraceCount - sLastSwap < sInterval) {
        return 0;
    }
    return 1;
}

static void RetraceCallback(u32 count) {
    sRetraceCount++;
    if (sSwapPending && SwapDue()) {
        VISetNextFrameBuffer(sXfb[sFrame & 1]);
        VIFlush();
        sLastSwap = sRetraceCount;
        sFrame++;
        sSwapPending = 0;
        sSwapDone = 1;
    }
}

void InvalidateCaches() {
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

// Swaps right after each frame instead of from the retrace callback.
void SetManualSwap() {
    sManualSwap = 1;
    sInterval = 1;
    VISetPreRetraceCallback(0);
}

// Swaps from the retrace callback every second retrace.
void SetRetraceSwap() {
    sManualSwap = 0;
    sInterval = 2;
    VISetPreRetraceCallback(RetraceCallback);
}
