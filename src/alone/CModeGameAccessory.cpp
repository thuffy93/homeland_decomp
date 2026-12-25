// The accessory screen (alone, mode 14): the figure picked on the shelf
// (gPickedFigure) turns in a 3D view while accessories are put on it. Four
// tabs (one per body part) each show a 5x3 grid of the owned accessories;
// picking one wears it on that part (picking it again or the clear spot
// takes it off), "remove all" asks first, and leaving saves the parts
// worn to gWornAccessories. L and R turn the figure.
// NONMATCHING: UpdateView (99.98): one pair of loads. The original compares
// mShown[i] != mWorn[i] and loads mShown first; written that way, the row
// pointers and this change registers (98.9). mvit/homeland gets 100% with both
// arrays int and mShown[i] = *(u32*)&mWorn[i], a cast that does nothing, so it
// is not used here. Getters for either array score 99.7 or less; so do the
// comparison or the comparison and store in an inline, and every pairing of
// int, s32, u32 and unsigned int for the two arrays.
// Nor do named locals or references for either value, an enum item type, or the arrays
// in a struct with or without operator[]. mvit/homeland still has the cast at 7f53389.
// A const int* to mWorn read for both gives 99.93; a worn local 98.9, with or without
// opt_dead_assignments, opt_propagation or opt_common_subs off.
// Nor the store through an inline (by reference or value) or a local with a destructor.
// Rect's constructor converts y before x, both ahead of its stores.
#include "types.h"

static const u32 sGodUnk[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};
// The label window's style.
static const u32 sWindowStyle[2] = {0xEBEBEBE6, 0x10101010};

#include "game/common.h"
#include "game/Mode.h"
#include "game/CModeGameInit.h"
#include "game/TaskManager.h"
#include "game/PackDiscLoader.h"
#include "game/Angle.h"
#include "game/Effect.h"
#include "game/main/Menu.h"
#include "game/main/Pad.h"
#include "game/main/TFHSubstNode.h"

extern "C" {
double __frsqrte(double);
void StartLayerFadeBlack(int a, int b, int c); // start a fade
void EndSpecialFade(void);
void SetLayerBlack(int a);
void SetScreenProjection();
void Setup2DColoredDepth();
void Setup2DTexturedWhite();
void SetupScreenFont();
void DrawWindowBackScaled(int a, const void* style, int b, const void* rect, f32 t); // a window
int TextPixelWidth(const char* text); // text width
void DrawFilledRect(s16 x, s16 y, s16 z, u16 width, u16 height, const void* color); // a filled box
void DrawWholeTexture(int texture, f32 x, f32 y, f32 z);                            // a whole texture
void DrawTexturePart(int texture, const void* uv, f32 x, f32 y, f32 z);             // a texture piece
void DrawTexturePartScaled(int texture, const void* uv, f32 x, f32 y, f32 z, f32 sx, f32 sy); // a scaled texture piece
void SetTexture2DPalette(int texture, void* data); // set up a loaded texture
void FreeTexture2D(int texture);             // free a texture
void GXBegin(int prim, int fmt, u16 count);
void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
void PSMTXMultVec(const f32 m[3][4], const Vec3* src, Vec3* dst);
u8 IsAccessoryOwned(int accessory); // the accessory is owned
void SetPadMode(int a, PlayerPad* pad);
EffectModel* CreateModuleInstance(u32 id, int a, int b, int heap); // create a model
void AddToDrawList(EffectModel* model);
void DestroyInstance(EffectModel* model); // free a model
EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int heap); // create a model group
void StartAnimGroup(EffectModelGroup* group);
void DestroyAnimGroup(EffectModelGroup* group); // free a model group
void ModelGroupBind(EffectModelGroup* group, EffectModel* model); // animate the model
void UnloadModulesInHeap(int heap);
void ResolveSubstanceRefs(EffectModel* model, EffectModel* parent, u32 flags); // attach to a skeleton
void SetSubstanceLayerImage(EffectModel* model, int anim);
void* OpenMenuCount(MenuStack* menus); // the menu open on top, if any
MenuStack* MenuStackForPlayer(int player);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
extern int gScreenLayers; // the system state
extern u32 gPickedFigure; // the figure picked on the shelf
extern int gWornAccessories[4]; // the accessory worn on each part, 0xFF for none
extern void* gTFHCamera;
}
void SetNextMode(Mode* mode);
extern Mode* gCurrentMode;
f32 GetDirAngle(s8 dir);
void LoadDone(); // CModeGameFigure.cpp

struct PlayerMotionInfo {
    /* 0x0 */ u32 mModel;
    /* 0x4 */ u8 mAnim;
};
struct PlayerMotionPose {
    /* 0x00 */ f32 mValues[7];
};
const PlayerMotionInfo* GetPlayerMotion(int i);
const PlayerMotionPose* GetPlayerMotionPose(int i, int kind);

// An accessory's shop data (16 bytes).
struct AccessoryInfo {
    /* 0x0 */ const char* mName;
    /* 0x4 */ const char* mDesc;
    /* 0x8 */ u8 _8[4];
    /* 0xC */ int mPrice;
};
extern "C" const AccessoryInfo gAccessoryInfo[60];

static inline const AccessoryInfo& Accessory(u32 id) {
    if (id >= 60) {
        while (true) {
        }
    }
    return gAccessoryInfo[id];
}

// A light node of a scene model.
struct SceneLight {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ Color mColor;
    /* 0x10 */ u8 mKind;
};

// The camera node of a scene model.
struct SceneCamera {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ f32 mDistance;
    /* 0x1C */ f32 mFov;
    /* 0x20 */ EffectScale mTarget;
    /* 0x2C */ u8 mAimed;
};

struct Pos3 {
    f32 x, y, z;
};

struct RGBA {
    u8 r, g, b, a;
};

struct Rect {
    Rect() {}
    Rect(f32 x, f32 y, f32 w, f32 h) {
        f32 b[4];
        b[0] = x;
        b[1] = y;
        b[2] = w;
        b[3] = h;
        int x0;
        int y0;
        y0 = (int)b[1];
        x0 = (int)b[0];
        mX0 = x0;
        mY0 = y0;
        mX1 = x0 + (int)b[2];
        mY1 = y0 + (int)b[3];
    }
    int mX0;
    int mY0;
    int mX1;
    int mY1;
};

struct ScreenRect {
    ScreenRect(int x0, int y0, int x1, int y1) : mX0(x0), mY0(y0), mX1(x1), mY1(y1) {}
    int mX0;
    int mY0;
    int mX1;
    int mY1;
};

// A piece of the screen texture and where it goes.
struct Sprite {
    /* 0x0 */ s16 x, y; // on the screen
    /* 0x4 */ s16 u, v; // in the texture
    /* 0x8 */ s16 w, h;
};

struct FigureModel {
    u32 mModel;
    u32 mAnim;
    f32 mScale;
};

class CModeGameAccessory : public Mode {
public:
    CModeGameAccessory();
    virtual ~CModeGameAccessory() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    void DrawScreen();
    void Step();
    void Setup();
    void Teardown();
    void Input();
    void Leave();
    void UpdateView(u8 a);
    void LoadFigure();
    static int OnClear(void* user, int choice);

    // 0 loading, 1 fading in, 2 choosing, 3 leaving
    /* 0x410 */ int mState;
    /* 0x414 */ PackDiscLoader mLoader;
    /* 0x420 */ PlayerPad mPad;
    /* 0x428 */ EffectModel* mCamera;
    /* 0x42C */ EffectModel* mLights[4];
    /* 0x43C */ EffectModel* mFigure;
    /* 0x440 */ EffectModelGroup* mFigureAnim;
    /* 0x444 */ EffectModel* mParts[4]; // the accessories worn
    /* 0x454 */ MenuStack* mMenus;
    /* 0x458 */ Pos3 mCamTarget;
    /* 0x464 */ f32 mCamDistance;
    /* 0x468 */ f32 mCamFov;
    /* 0x46C */ f32 mCamPitch;
    /* 0x470 */ f32 mCamYaw;
    // 0-3 the tabs, 4-18 the grid, 19 clear, 20 remove all, 21 done
    /* 0x474 */ int mCursor;
    /* 0x478 */ int mPage; // the body part
    /* 0x47C */ f32 mBlink;
    /* 0x480 */ f32 mTurn; // a turn asked for with L/R
    /* 0x484 */ u32 mLabelSlot;
    /* 0x488 */ f32 mLabelFade;
    /* 0x48C */ int mLabelItem;
    /* 0x490 */ s16 mLabelDelay;
    /* 0x494 */ f32 mSlotScale[15];
    /* 0x4D0 */ f32 mTabFade[4];
    /* 0x4E0 */ int mWorn[4];
    /* 0x4F0 */ s32 mShown[4]; // what mParts shows
};

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

// The system state is a fade or reset (main.dol's checks, inlined, as in
// CModeGameFigure.cpp).
static inline bool Fading45(int s) {
    bool r = true;
    if (!((u32)(s - 4) <= 1)) {
        r = false;
    }
    return r;
}
static inline bool Fading6(int s) {
    bool r = true;
    if (!Fading45(s) && s != 6) {
        r = false;
    }
    return r;
}
static inline bool Fading7(int s) {
    bool r = true;
    if (!Fading6(s) && s != 7) {
        r = false;
    }
    return r;
}
static inline bool Fading() {
    int s = gScreenLayers;
    bool r = true;
    if (!Fading7(s) && s != 8) {
        r = false;
    }
    return r;
}

static inline int FigureKind(int i) {
    if ((u8)i >= 15) {
        while (true) {
        }
    }
    return i == 14 ? 499 : i + 1;
}

static inline int& WornPart(int i) {
    if (i >= 4) {
        while (true) {
        }
    }
    return gWornAccessories[i];
}

static inline void SetWornPart(int i, int item) {
    if (i >= 4) {
        while (true) {
        }
    }
    gWornAccessories[i] = item;
}

static const int sTextures[3] = {0x10, 0x12, 0x11};
static const FigureModel sFigureModels[14] = {
    {0xA18, 0xA1A, 0.88f},
    {0xA09, 0xA0B, 0.71f},
    {0xA0C, 0xA0E, 0.99f},
    {0xA21, 0xA23, 0.86f},
    {0xA0F, 0xA11, 0.87f},
    {0xA06, 0xA08, 0.9f},
    {0xA1B, 0xA1D, 0.85f},
    {0xA00, 0xA02, 0.9f},
    {0xA12, 0xA14, 0.8f},
    {0xA15, 0xA17, 0.94f},
    {0x9FD, 0x9FF, 0.67f},
    {0xA1E, 0xA20, 0.75f},
    {0xA03, 0xA05, 0.88f},
    {0x9F6, 0x9F8, 0.95f},
};
static const Pos3 sCamTarget = {0.0f, 6.5f, 0.0f};
static const Sprite sCursorSpots[22] = {
    {136, 32, 0, 176, 88, 40},
    {136, 74, 0, 176, 88, 40},
    {136, 116, 0, 176, 88, 40},
    {136, 158, 0, 176, 88, 40},
    {229, 33, 104, 0, 56, 56},
    {280, 33, 104, 0, 56, 56},
    {331, 33, 104, 0, 56, 56},
    {382, 33, 104, 0, 56, 56},
    {433, 33, 104, 0, 56, 56},
    {229, 84, 104, 0, 56, 56},
    {280, 84, 104, 0, 56, 56},
    {331, 84, 104, 0, 56, 56},
    {382, 84, 104, 0, 56, 56},
    {433, 84, 104, 0, 56, 56},
    {229, 135, 104, 0, 56, 56},
    {280, 135, 104, 0, 56, 56},
    {331, 135, 104, 0, 56, 56},
    {382, 135, 104, 0, 56, 56},
    {433, 135, 104, 0, 56, 56},
    {494, 41, 0, 56, 96, 40},
    {491, 94, 0, 96, 136, 40},
    {505, 145, 0, 136, 96, 40},
};

static void LoadTexture(int file, u32 i, void* data);

struct PackLoad {
    void* mFn;
    u32 mCount;
};
static PackLoad sPackLoads[2] = {{(void*)LoadDone, 4}, {(void*)LoadTexture, 5}};
static PackInfo sPack = {0x8EC, 2, (PackInfo::Param*)sPackLoads};
// A menu point built in place.
struct AtPoint : MenuPoint {
    AtPoint(u16 px, u16 py) {
        x = px;
        y = py;
    }
};


CModeGameAccessory::CModeGameAccessory() : Mode(14), mLoader(NULL) {}

void CModeGameAccessory::Enter() {
    mMenus = MenuStackForPlayer(0);
    mState = 0;
    mPad.mPort = 0;
    *(int*)&mPad.unk1[3] = 0;
    mLoader.mPack = &sPack;
    mLoader.Start();
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    gTaskDrawManager.SetState(3, 1);
    gTaskDrawManager.SetState(11, 1);
    gTaskDrawManager.SetState(0, 1);
    gTaskProcessManager.SetState(12, 1);
    gTaskProcessManager.SetState(14, 1);
    gTaskDrawManager.SetState(4, 1);
    gTaskProcessManager.SetState(18, 1);
    mCursor = 0;
    mPage = 0;
    mBlink = 1.0f;
    mTurn = 0.0f;
    for (u32 i = 0; i < 4; i++) {
        mWorn[i] = WornPart(i);
        mTabFade[i] = 0.0f;
    }
    mTabFade[mPage] = 1.0f;
    for (int i = 0; i < 15; i++) {
        mSlotScale[i] = 1.0f;
    }
    mLabelFade = 0.0f;
    mLabelItem = 0xFF;
    mLabelSlot = 0;
    mLabelDelay = 0;
}

void CModeGameAccessory::Exit() {
    EndSpecialFade();
    SetLayerBlack(0);
}

void CModeGameAccessory::Update() {
    Step();
    TaskManager* tasks = &gTaskProcessManager;
    tasks->Execute();
}

void CModeGameAccessory::Draw() {
    TaskManager* tasks = &gTaskDrawManager;
    tasks->Execute();
}

#define GX_FIFO_S16 (*(volatile s16*)0xCC008000)
#define GX_FIFO_U32 (*(volatile u32*)0xCC008000)

// The backdrop: a full-screen blue fade (a draw task).
extern "C" void DrawAccessoryBackdrop() {
    SetScreenProjection();
    Setup2DColoredDepth();
    static ScreenRect sScreen(0, 0, 640, 480);
    GXBegin(0x80, 0, 4);
    GX_FIFO_S16 = 0;
    GX_FIFO_S16 = 0;
    GX_FIFO_S16 = 900;
    GX_FIFO_U32 = 0x4696FFFF;
    GX_FIFO_S16 = 640;
    GX_FIFO_S16 = 0;
    GX_FIFO_S16 = 900;
    GX_FIFO_U32 = 0x4696FFFF;
    GX_FIFO_S16 = 640;
    GX_FIFO_S16 = 480;
    GX_FIFO_S16 = 900;
    GX_FIFO_U32 = 0xB4FFFFFF;
    GX_FIFO_S16 = 0;
    GX_FIFO_S16 = 480;
    GX_FIFO_S16 = 900;
    GX_FIFO_U32 = 0xB4FFFFFF;
}

// The screen (a draw task).
extern "C" void DrawAccessoryScreenTask() {
    Mode* m = gCurrentMode;
    m = m->mId == 14 ? m : NULL;
    if (!m) {
        while (true) {
        }
    }
    ((CModeGameAccessory*)m)->DrawScreen();
}

static const RGBA sWornColor = {0xFF, 0xBE, 0xD2, 0xFF};
static const Sprite sTabOn[4] = {
    {131, 29, 160, 0, 96, 56},
    {131, 62, 160, 56, 96, 64},
    {131, 104, 160, 120, 96, 64},
    {131, 145, 160, 184, 96, 56},
};
static const Sprite sTabs[4] = {
    {28, 80, 0, 0, 104, 56},
    {28, 104, 0, 0, 104, 56},
    {28, 128, 0, 0, 104, 56},
    {28, 151, 0, 0, 104, 56},
};

struct UV {
    int u0, v0, u1, v1;
};

// The sprite's texture rectangle from its corner and size.
static inline void SetUV(UV* uv, int u, int v, int w, int h) {
    uv->u0 = u;
    uv->v0 = v;
    uv->u1 = u + w;
    uv->v1 = v + h;
}

static inline void DrawSprite(UV* uv, const Sprite* s) {
    SetUV(uv, s->u, s->v, s->w, s->h);
    DrawTexturePart(0x11, uv, s->x, s->y, 900.0f);
}

void CModeGameAccessory::DrawScreen() {
    SetScreenProjection();
    Setup2DColoredDepth();
    DrawFilledRect(231, 35, 900, 256, 154, &COLOR_WHITE);
    int worn = mWorn[mPage];
    if (worn != 0xFF) {
        u32 slot = worn - mPage * 15;
        DrawFilledRect(231.0f + 51.0f * (slot % 5), 35.0f + 51.0f * (slot / 5), 900, 52, 52, &sWornColor);
    }
    Setup2DTexturedWhite();
    DrawWholeTexture(0x10, 0.0f, 0.0f, 900.0f);
    UV uv;
    // The open tab: the table indexed at each read (the original keeps
    // mPage * 12 and re-adds the table base).
    SetUV(&uv, sTabOn[mPage].u, sTabOn[mPage].v, sTabOn[mPage].w, sTabOn[mPage].h);
    DrawTexturePart(0x11, &uv, sTabOn[mPage].x, sTabOn[mPage].y, 900.0f);
    for (int i = 3; i >= 0; i--) {
        RGBA c = {0xFF, 0xFF, 0xFF, 0x00};
        c.a = 255.0f * mTabFade[i];
        GXSetChanMatColor(4, *(TextColor*)&c);
        DrawSprite(&uv, &sTabs[i]);
        GXSetChanMatColor(4, *(const TextColor*)&COLOR_WHITE);
    }
    const Sprite* spot = &sCursorSpots[mCursor];
    RGBA c = {0xFF, 0xFF, 0xFF, 0x00};
    c.a = 255.0f * (f32)__fabs(mBlink);
    SetUV(&uv, spot->u, spot->v, spot->w, spot->h);
    GXSetChanMatColor(4, *(TextColor*)&c);
    DrawTexturePart(0x11, &uv, spot->x, spot->y, 900.0f);
    GXSetChanMatColor(4, *(const TextColor*)&COLOR_WHITE);
    mBlink -= 0.03;
    if (mBlink <= -1.0f) {
        mBlink = 1.0f;
    }
    for (u32 i = 0; i < 15; i++) {
        u32 item = i + mPage * 15;
        if (IsAccessoryOwned(item)) {
            f32 s = mSlotScale[i];
            f32 off = 24.0f * (1.0f - s);
            uv.u0 = (item % 10) * 48;
            uv.v0 = (item / 10) * 48;
            uv.u1 = (item % 10) * 48 + 48;
            uv.v1 = (item / 10) * 48 + 48;
            DrawTexturePartScaled(0x12, (ScreenRect*)&uv, 233.0f + off + 51.0f * (i % 5), 37.0f + off + 51.0f * (i / 5), 900.0f, s, s);
        }
    }
    if (mLabelFade > 0.0f) {
        if (mLabelItem == 0xFF) {
            while (true) {
            }
        }
        u32 slot = mLabelSlot;
        Pos3 p = {0.0f, 0.0f, 0.0f};
        Pos3* at = &p; // the original stores through a pointer: it reads mLabelItem again below
        at->x = 257.0f + 51.0f * (slot % 5);
        at->y = 61.0f + 51.0f * (slot / 5);
        if (slot < 10) {
            at->y += 50.0f;
        } else {
            at->y -= 50.0f;
        }
        const char* name = Accessory(mLabelItem).mName;
        gFontGlyphSize = 320;
        gFontLineSpacing = 2;
        f32 w = TextPixelWidth(name) + 16;
        Rect box(p.x - 0.5f * w, p.y - 18.0f, w, 36.0f);
        DrawWindowBackScaled(0, sWindowStyle, 0, &box, mLabelFade);
        if (1.0f == mLabelFade) {
            SetupScreenFont();
            GXSetChanMatColor(4, gTextColorBlack);
            gFontGlyphSize = 320;
            gFontLineSpacing = 2;
            PrintfFontText(box.mX0 + 8, box.mY0 + 8, 0, name);
        }
    }
}

static void LoadTexture(int file, u32 i, void* data) {
    if (i >= 3) {
        while (true) {
        }
    }
    SetTexture2DPalette(sTextures[i], data);
}

void CModeGameAccessory::Step() {
    switch (mState) {
    case 0:
        if (!mLoader.IsDone()) {
            mLoader.Update();
        } else if (!Fading()) {
            Setup();
            mState = 1;
            StartLayerFadeBlack(0, 1, 30);
        }
        break;
    case 1:
        UpdateView(1);
        if (!Fading()) {
            mState = 2;
        }
        break;
    case 2:
        Input();
        UpdateView(1);
        break;
    case 3:
        UpdateView(1);
        if (!Fading()) {
            Teardown();
            SetNextMode(new CModeGameInit(1));
        }
        break;
    }
}

void CModeGameAccessory::Setup() {
    mCamTarget = sCamTarget;
    mCamDistance = 80.0f;
    mCamFov = 10.0f;
    mCamPitch = -40.0f;
    mCamYaw = 0.0f;
    mCamera = CreateModuleInstance(0x70000007, 0, 0, 5);
    if (!mCamera) {
        while (true) {
        }
    }
    AddToDrawList(mCamera);
    SceneCamera* cam = (SceneCamera*)mCamera->Part(4);
    gTFHCamera = cam;
    Pos3 eye = {0.0f, 0.0f, 0.0f};
    eye.z = mCamDistance;
    f32 m[3][4];
    f32 t[3][4];
    f32 r[3][4];
    PSMTXRotRad(m, 'x', 0.017453292f * mCamPitch);
    PSMTXRotRad(r, 'y', 0.017453292f * mCamYaw);
    PSMTXConcat(r, m, r);
    PSMTXTrans(m, mCamTarget.x, mCamTarget.y, mCamTarget.z);
    PSMTXConcat(m, r, t);
    PSMTXMultVec(t, (Vec3*)&eye, (Vec3*)&eye);
    EffectModelInstance* inst = mCamera->Instance();
    inst->mPos.x = eye.x;
    inst->mPos.y = eye.y;
    inst->mPos.z = eye.z;
    cam->mTarget.x = mCamTarget.x;
    cam->mTarget.y = mCamTarget.y;
    cam->mTarget.z = mCamTarget.z;
    cam->mAimed = 1;
    cam->mDistance = mCamDistance;
    cam->mFov = 6.2831855f * mCamFov / 360.0f;

    Pos3 light = {-10000.0f, 10000.0f, 10000.0f};
    mLights[0] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (!mLights[0]) {
        while (true) {
        }
    }
    AddToDrawList(mLights[0]);
    inst = mLights[0]->Instance();
    inst->mPos.x = light.x;
    inst->mPos.y = light.y;
    inst->mPos.z = light.z;
    mLights[1] = CreateModuleInstance(0x70000006, 0, 0, 5);
    if (!mLights[1]) {
        while (true) {
        }
    }
    AddToDrawList(mLights[1]);
    ((SceneLight*)mLights[0]->Part(2))->mKind = 1;
    ((SceneLight*)mLights[1]->Part(1))->mKind = 1;
    ((SceneLight*)mLights[0]->Part(2))->mColor = COLOR_WHITE;
    ((SceneLight*)mLights[1]->Part(1))->mColor = COLOR_WHITE;
    mLights[2] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (!mLights[2]) {
        while (true) {
        }
    }
    AddToDrawList(mLights[2]);
    inst = mLights[2]->Instance();
    inst->mPos.x = light.x;
    inst->mPos.y = light.y;
    inst->mPos.z = light.z;
    mLights[3] = CreateModuleInstance(0x70000006, 0, 0, 5);
    if (!mLights[3]) {
        while (true) {
        }
    }
    AddToDrawList(mLights[3]);
    ((SceneLight*)mLights[2]->Part(2))->mKind = 2;
    ((SceneLight*)mLights[3]->Part(1))->mKind = 2;
    ((SceneLight*)mLights[2]->Part(2))->mColor = COLOR_WHITE;
    ((SceneLight*)mLights[3]->Part(1))->mColor = COLOR_WHITE;
    mFigure = NULL;
    mFigureAnim = NULL;
    for (int i = 0; i < 4; i++) {
        mParts[i] = NULL;
    }
    LoadFigure();
}

void CModeGameAccessory::Teardown() {
    if (mCamera) {
        DestroyInstance(mCamera);
        mCamera = NULL;
    }
    if (mLights[0]) {
        DestroyInstance(mLights[0]);
        mLights[0] = NULL;
    }
    if (mLights[1]) {
        DestroyInstance(mLights[1]);
        mLights[1] = NULL;
    }
    if (mLights[2]) {
        DestroyInstance(mLights[2]);
        mLights[2] = NULL;
    }
    if (mLights[3]) {
        DestroyInstance(mLights[3]);
        mLights[3] = NULL;
    }
    for (u32 i = 0; i < 4; i++) {
        if (mParts[i]) {
            DestroyInstance(mParts[i]);
            mParts[i] = NULL;
        }
    }
    if (mFigure) {
        DestroyInstance(mFigure);
        mFigure = NULL;
    }
    if (mFigureAnim) {
        DestroyAnimGroup(mFigureAnim);
        mFigureAnim = NULL;
    }
    UnloadModulesInHeap(5);
    for (u32 i = 0; i < 3; i++) {
        FreeTexture2D(sTextures[i]);
    }
}

static inline Vec2 SpotCenter(const Sprite* s) {
    return Vec2(s->x + s->w / 2, s->y + s->h / 2);
}

// The question before taking off every accessory.
static const char sClearText[] = "\x83\x41\x83\x4e\x83\x5a\x83\x54\x83\x8a\x81\x5b\x82\xf0\x82\xba\x82\xf1\x82\xd4\x82\xcd\x82\xb8\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
static const char* sClearQuestion[1] = {sClearText};

// How far the direction from `from` to `to` is from the stick direction
// dir. An inline in the original: its want, angle and a sit below the yes/no
// menu's point on the stack, the first created lowest.
static inline f32 DirDistance(int dir, const Vec2* from, const Vec2* to) {
    Angle want;
    want.value = GetDirAngle(dir);
    f32 angle;
    fn_800087E0(&angle, from, to);
    Angle a;
    a.value = angle;
    return a.Distance(want);
}

static inline u8 PadHeld(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mButtons >> bit) & 1 : 0;
}

static inline u8 PadRepeat(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mRepeat >> bit) & 1 : 0;
}

static inline u8 PadPressed(PlayerPad* pad, int bit) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mPressed >> bit) & 1 : 0;
}

void CModeGameAccessory::Input() {
    if (OpenMenuCount(mMenus)) {
        return;
    }
    SetPadMode(0, &mPad);
    if (PadConfirmHeld(&mPad)) {
        int cursor = mCursor;
        if (cursor >= 4 && cursor <= 18) {
            int item = cursor - 4 + mPage * 15;
            if (IsAccessoryOwned(item)) {
                if (mWorn[mPage] != item) {
                    PlaySystemSound(0x10);
                    mWorn[mPage] = item;
                }
            } else if (mWorn[mPage] != 0xFF) {
                PlaySystemSound(3);
                mWorn[mPage] = 0xFF;
            }
        } else if (cursor == 19) {
            if (mWorn[mPage] != 0xFF) {
                PlaySystemSound(3);
                mWorn[mPage] = 0xFF;
            }
        } else if (cursor == 20) {
            PlaySystemSound(0x10);
            new MenuYesNo(AtPoint(200, 100), this, mMenus, OnClear, 1, sClearQuestion, 1, 0);
        } else if (cursor == 21) {
            Leave();
        }
        return;
    }
    if (PadHeld(&mPad, 12)) {
        mCursor = 21;
        Leave();
    }
    int dir = -1;
    if (PadRepeat(&mPad, 27)) {
        dir = 8;
    } else if (PadRepeat(&mPad, 26)) {
        dir = 0;
    } else if (PadRepeat(&mPad, 24)) {
        dir = 12;
    } else if (PadRepeat(&mPad, 25)) {
        dir = 4;
    }
    if (dir != -1) {
        int best = mCursor;
        f32 bestDist = -1.0f;
        Vec2 from = SpotCenter(&sCursorSpots[best]);
        for (u32 i = 0; i < 22; i++) {
            if (i != mCursor) {
                Vec2 to; // written out: the original builds it x first, unlike from
                to.x = sCursorSpots[i].x + sCursorSpots[i].w / 2;
                to.y = sCursorSpots[i].y + sCursorSpots[i].h / 2;
                if (!(DirDistance(dir, &from, &to) > 0.5235988f)) {
                    f32 d = Vec2Distance(&from, &to);
                    if (bestDist < 0.0f || bestDist > d) {
                        best = i;
                        bestDist = d;
                    }
                }
            }
        }
        if (mCursor != best) {
            PlaySystemSound(4);
            mBlink = 1.0f;
            mLabelDelay = 15;
            if (best >= 0 && best <= 3) {
                if (mCursor < 0 || mCursor > 3) {
                    best = mPage;
                }
                mPage = best;
            }
            mCursor = best;
        }
    }
    if (mFigure) {
        if (PadPressed(&mPad, 20)) {
            mTurn = -0.20943952f;
        }
        if (PadPressed(&mPad, 21)) {
            mTurn = 0.20943952f;
        }
    }
}

void CModeGameAccessory::Leave() {
    PlaySystemSound(0x10);
    mState = 3;
    StartLayerFadeBlack(0, 0, 30);
    for (int i = 0; i < 4; i++) {
        SetWornPart(i, mWorn[i]);
    }
}

int CModeGameAccessory::OnClear(void* user, int choice) {
    CModeGameAccessory* self = (CModeGameAccessory*)user;
    if (choice == 1) {
        for (int i = 0; i < 4; i++) {
            self->mWorn[i] = 0xFF;
        }
    }
    return 3;
}

void CModeGameAccessory::UpdateView(u8 a) {
    int slot = -1;
    if (mCursor >= 4 && mCursor <= 18) {
        slot = mCursor - 4;
    }
    for (int i = 0; i < 15; i++) {
        f32 target = i == slot ? 1.3f : 1.0f;
        if (mSlotScale[i] < target) {
            mSlotScale[i] += 0.1f;
            if (mSlotScale[i] > target) {
                mSlotScale[i] = target;
            }
        } else if (mSlotScale[i] > target) {
            mSlotScale[i] -= 0.1f;
            if (mSlotScale[i] < target) {
                mSlotScale[i] = target;
            }
        }
    }
    int item = 0xFF;
    if (slot >= 0) {
        item = slot + mPage * 15;
    }
    if (mLabelItem != 0xFF) {
        if (mLabelDelay == 0) {
            mLabelFade += 0.2f;
            if (mLabelFade > 1.0f) {
                mLabelFade = 1.0f;
            }
        } else {
            mLabelFade -= 0.2f;
            if (mLabelFade <= 0.0f) {
                mLabelFade = 0.0f;
                mLabelItem = 0xFF;
            }
        }
    } else if (mLabelDelay == 0 && item != 0xFF && IsAccessoryOwned(item)) {
        mLabelFade = 0.0f;
        mLabelItem = item;
        mLabelSlot = slot;
    }
    mLabelDelay--;
    if (mLabelDelay < 0) {
        mLabelDelay = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        f32 target = 0.0f;
        if (i == mPage) {
            target = 1.0f;
        }
        if (mTabFade[i] < target) {
            mTabFade[i] += 0.4f;
            if (mTabFade[i] > target) {
                mTabFade[i] = target;
            }
        } else {
            mTabFade[i] -= 0.4f;
            if (mTabFade[i] < target) {
                mTabFade[i] = target;
            }
        }
    }
    if (mFigure) {
        for (u32 i = 0; i < 4; i++) {
            if (mWorn[i] != mShown[i]) {
                mShown[i] = mWorn[i];
                if (mParts[i]) {
                    DestroyInstance(mParts[i]);
                    mParts[i] = NULL;
                }
                if (mShown[i] != 0xFF) {
                    const PlayerMotionInfo* info = GetPlayerMotion(mShown[i]);
                    mParts[i] = CreateModuleInstance(info->mModel, 0, 0, 5);
                    if (!mParts[i]) {
                        while (true) {
                        }
                    }
                    AddToDrawList(mParts[i]);
                    ResolveSubstanceRefs(mParts[i], mFigure, 0x80000003);
                    const PlayerMotionPose* pose = GetPlayerMotionPose(mShown[i], FigureKind(gPickedFigure));
                    EffectModel* model = mParts[i];
                    EffectModelInstance* node = model->Instance()->Child(0);
                    SetSubstanceLayerImage(model, info->mAnim);
                    node->mPos.x = pose->mValues[0];
                    node->mPos.y = pose->mValues[1];
                    node->mPos.z = pose->mValues[2];
                    node->mRot.x = pose->mValues[3];
                    node->mRot.y = pose->mValues[4];
                    node->mRot.z = pose->mValues[5];
                    node->mRot.x = WrapAngle(node->mRot.x);
                    node->mRot.y = WrapAngle(node->mRot.y);
                    node->mRot.z = WrapAngle(node->mRot.z);
                    f32 s = pose->mValues[6];
                    node->mScale.x = s;
                    node->mScale.y = s;
                    node->mScale.z = s;
                }
            }
        }
        f32 turn = 0.034906585f;
        if (0.0f != mTurn) {
            turn = mTurn;
            mTurn = 0.0f;
        }
        EffectScale rot = mFigure->Instance()->mRot;
        rot.y += turn;
        EffectModelInstance* inst = mFigure->Instance();
        inst->mRot = rot;
        inst->mRot.x = WrapAngle(inst->mRot.x);
        inst->mRot.y = WrapAngle(inst->mRot.y);
        inst->mRot.z = WrapAngle(inst->mRot.z);
    }
}

static inline bool HasParts(int i) {
    if ((u8)i >= 15) {
        while (true) {
        }
    }
    return i >= 0 && i <= 13;
}

void CModeGameAccessory::LoadFigure() {
    for (u32 i = 0; i < 4; i++) {
        if (mParts[i]) {
            DestroyInstance(mParts[i]);
            mParts[i] = NULL;
        }
        mShown[i] = 0xFF;
    }
    if (mFigure) {
        DestroyInstance(mFigure);
        mFigure = NULL;
    }
    if (mFigureAnim) {
        DestroyAnimGroup(mFigureAnim);
        mFigureAnim = NULL;
    }
    int kind = gPickedFigure;
    if (HasParts(kind)) {
        mFigure = CreateModuleInstance(sFigureModels[kind].mModel, 0, 0, 5);
        if (!mFigure) {
            while (true) {
            }
        }
        AddToDrawList(mFigure);
        mFigureAnim = CreateAnimGroup(sFigureModels[kind].mAnim, 0, 0, 5);
        if (!mFigureAnim) {
            while (true) {
            }
        }
        StartAnimGroup(mFigureAnim);
        EffectModelInstance* inst = mFigure->Instance();
        inst->mPos.x = 0.0f;
        inst->mPos.y = 0.0f;
        inst->mPos.z = 0.0f;
        inst->mRot.x = 0.0f;
        inst->mRot.y = 0.0f;
        inst->mRot.z = 0.0f;
        inst->mRot.x = WrapAngle(inst->mRot.x);
        inst->mRot.y = WrapAngle(inst->mRot.y);
        inst->mRot.z = WrapAngle(inst->mRot.z);
        f32 s = sFigureModels[kind].mScale;
        inst->mScale.x = s;
        inst->mScale.y = s;
        inst->mScale.z = s;
        ModelGroupBind(mFigureAnim, mFigure);
        mFigureAnim->mAnim->mLoop = true;
    }
}
