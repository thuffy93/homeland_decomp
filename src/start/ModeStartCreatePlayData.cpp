// Creating a play data (start.rel, mode 3): a 3D scene with the boy and the
// girl on their stands; left/right slides the camera between them, A picks
// one and dims the lights, then the name is typed on the software keyboard.
// The name is checked against each save file on the card, confirmed, and
// the new save file is written before the game starts (main.dol scene 11).
// Names are placeholders.
#include "types.h"
#include "game/R3Text.h"

static const u32 sGodUnk[8] = {0x6000, 0x6000, 0xC000, 0x4000, 0x10000, 0x4000, 0x14000, 0xC000};
// The window style.
static const u32 sWindowStyle[2] = {0xEBEBEBE6, 0x10101010};
static const f32 sCamTarget[3] = {0.0f, 2.7f, 0.0f};
static const char sAskGender[] =
    R3_TEXT("おとこのこと おんなのこ。どちらではじめますか？",
            "Are you a boy or a girl?\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0");
static const char sAskName[] = R3_TEXT("なまえを つけてください。", "Please name your character.");
static const char sNameUsed[] =
    R3_TEXT("メモリーカードに すでにある おなじなまえは つけられません。 ",
            "You cannot use the same name which exists on this memory card.");
static const char sConfirmName[] =
    R3_TEXT("このなまえで ぼうけんを はじめます。", "Adventure will start with this name.");
static const char sStored[] =
    R3_TEXT("メモリーカードに あたらしい ぼうけんのきろくを つくります。",
            "New adventure data has been stored on this memory card.\0\0\0\0");

#include "game/common.h"
#include "game/ModeStartPlayData.h"
#include "game/TaskManager.h"
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/main/MemoryCard.h"


#define HANG() while (true) {}

class DataStream;

// main.dol's serial loaders (game/main/SerLoader.h) as this unit sees them:
// declaring Read here keeps their vtables and RTTI from being emitted.
struct SerMemSegment {
    /* 0x0 */ u8* mStart;
    /* 0x4 */ u32 mSize;
};

class SerLoader {
public:
    SerLoader(u32 arg) : m0(arg) {}

    /* 0x0 */ u32 m0;
    /* 0x4 */ // vtable

    virtual ~SerLoader() {}
    virtual void Read(void* dst, u32 size);
};

class SerLoaderMem : public SerLoader {
public:
    SerLoaderMem(SerMemSegment* segments) : SerLoader(0) {
        mSegments = segments;
        mSegment = segments;
        mCur = segments->mStart;
        mPos = 0;
    }
    virtual ~SerLoaderMem() {}
    virtual void Read(void* dst, u32 size);

    /* 0x08 */ SerMemSegment* mSegments;
    /* 0x0C */ SerMemSegment* mSegment;
    /* 0x10 */ u8* mCur;
    /* 0x14 */ u32 mPos;
};
class mpsStream;

struct Pos3 {
    f32 x, y, z;
};

// A scene model's part (main.dol).
struct SceneInst {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ Color mColor; // a light's colour
    /* 0x10 */ u8 mKind;     // a light's kind
    /* 0x11 */ u8 unk11[0xF];
    /* 0x20 */ Pos3 mPos;
    /* 0x2C */ Pos3 mRot;
};

// The camera part of a scene model.
struct SceneCamera {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ f32 mDistance;
    /* 0x1C */ f32 mFov;
    /* 0x20 */ Vec3 mTarget;
    /* 0x2C */ u8 mAimed;
};

struct SceneModel {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ SceneInst** mInstance;
    /* 0x0C */ u32 mCount;
    /* 0x10 */ u8 unk10[6];
    /* 0x16 */ u8 mShow;
    /* 0x18 */ int mShadowJoint;
    /* 0x1C */ f32 mScale;
    /* 0x20 */ f32 mShadowAlpha;

    void SetShow(u8 show) { mShow = show; }
    SceneInst* Instance() { return mInstance ? *mInstance : 0; }
    SceneInst* Part(u32 i) {
        if (i >= mCount) {
            HANG();
        }
        return mInstance[i];
    }
};

struct SceneAnim {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 mLoop;
};

struct SceneModelGroup {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ SceneAnim* mAnim;
};

// A creature kind's info (PlayDataKindInfo.cpp).
struct KindInfo {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ f32 mScale;
    /* 0x10 */ u8 unk10[8];
};

extern "C" long labs(long x);

struct UvRect {
    UvRect(int x0, int y0, int x1, int y1) {
        mX0 = x0;
        mY0 = y0;
        mX1 = x1;
        mY1 = y1;
    }
    int Width() const { return labs(mX1 - mX0); }
    int Height() const { return labs(mY1 - mY0); }
    int mX0;
    int mY0;
    int mX1;
    int mY1;
};

struct RGBA {
    u8 r, g, b, a;
};

extern "C" {
void* memset(void* dst, int c, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
unsigned long strlen(const char* s);
int strcmp(const char* a, const char* b);
int sprintf(char* s, const char* format, ...);
long labs(long x);
s64 OSGetTime();
double sin(double);
double cos(double);
MenuStack* MenuStackForPlayer(int player);
void LoadModulePack(int file, int b, void* pack, int heap, u8 must);
void LoadModuleFile(int file, int b, void* data, int heap, u8 must);
void* LoadModule(u32 id, DataStream* stream, void* buffer, u32 size, int heap, u8 must);
SceneModel* CreateModuleInstance(u32 id, int a, int b, int heap); // creates a model
void AddToDrawList(SceneModel* model);
void DestroyInstance(SceneModel* model); // frees a model
SceneModelGroup* CreateAnimGroup(u32 id, int a, int b, int heap);
void StartAnimGroup(SceneModelGroup* group);
void DestroyAnimGroup(SceneModelGroup* group);
void ModelGroupBind(SceneModelGroup* group, SceneModel* model);
void UnloadModulesInHeap(int heap);
void SetSubstanceColorMode(SceneModel* model, int a);
void SetSubstanceEnvMap(SceneModel* model, int a);
void TintSubstanceMaterials(SceneModel* model, RGBA* color);
void ProjectToScreen(void* pos); // to the screen
Color BlendColors(const Color& a, const Color& b, f32 t); // colour lerp
void DrawTexturePart(int texture, const void* uv, f32 x, f32 y, f32 z);
void SetScreenProjection();
void Setup2DTexturedWhite();
void SetupScreenFont();
void Setup2DColoredDepth();
void DrawFilledRectFadeBorder(int x, int y, int z, u16 width, int height, int r, RGBA* color);
int PrintfFontText(int x, int y, int color, const char* format, ...);
int TextPixelWidth(const char* text); // text width
void GXSetChanMatColor(int chan, RGBA color);
void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
void PSMTXMultVec(const f32 m[3][4], const Vec3* src, Vec3* dst);
void StartLayerFadeBlack(int a, int b, int frames); // starts a fade
void ClearScreenLayer(int a);
void OpenKtieEditor(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, char* text, int c,
                 int d); // starts text entry
void SetKtiePredictionEnabled(int a);
void CloseKtieEditorForPort(int port); // ends text entry
void CloseKtieEditor();
void ResetKtieHistory();
void SeedKtiePhrases();
const char* GetKtieText(); // the text entered so far
void ClearPadInput(PlayerPad* pad);
void ShowConfirmMessageBox(const char* text, int priority, void* arg, void (*cb)(void* arg));
void SetSavedPlayerName(const char* name); // sets the player's name
void CreateSystemSave(const char* fileName, void (*cb)(int result)); // creates the save file
void SetSaveFileName(const char* name);  // picks the save file
u8 ReadSystemSave(mpsStream* s);        // reads the save data's summary
void ResetSystemSave();
void MemoryCardStartFind(const char* name, void (*cb)(int result, MemoryCardFile* files, int count));
void MemoryCardStartLoad(const char* name, int slot, void (*cb)(int result, mpsStream* s));
u8 IsMemoryCardReady(s32 chan);
extern int gScreenLayers;         // the fade state
extern s8 gMemoryCardEnabled;          // a card is in use
extern s32 gMemoryCardChannel;         // the card channel
extern const char gSaveFilePrefix[0x10]; // "ホームランド" (r3: "HomeLand")
extern u16 gSavedPlayerKind;
extern const char* gMsgNameNotSavedNoCard;
extern char gSavedPlayerName[];      // the player's name in the system save
extern SerMemSegment lbl_8016EF28[];
extern s16 gKtieWindowX;         // text entry window position
extern s16 gKtieWindowY;
extern u8 gKtieWindowPlaced;
extern u8 gKtieWindowMovable;
extern u8 gKtieLearnsText;
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
extern RGBA gTextColorWhite;
extern void* gTFHCamera;
extern const KindInfo gStartModelInfo[];
}

void BGMPlay(int track, u8 volume, int fade);
void BGMFadeOut(int fade);
extern Mode* gCurrentMode;

#define CUR ((ModeStartCreatePlayData*)gCurrentMode)

// One of the two characters.
struct CharSpec {
    /* 0x00 */ u32 mModel;
    /* 0x04 */ u32 mAnim;       // standing
    /* 0x08 */ u32 mPickedAnim; // when picked
    /* 0x0C */ u32 mStand;
    /* 0x10 */ int mKind;
    /* 0x14 */ Pos3 mPos;
    /* 0x20 */ f32 mAngle;
    /* 0x24 */ Pos3 mStandPos;
};

static const int sNameX[2] = {0x19C, 0x5C};
static const int sKeyboardX[2] = {0x1A4, 0x64};
struct PointPOD {
    u16 x, y;
};
static const PointPOD sAskPos[2] = {{0x19C, 0xDC}, {0x5C, 0xDC}};

// Where the yes/no menu opens, built in place.
struct AskPoint : public MenuPoint {
    AskPoint(const PointPOD& p) {
        x = p.x;
        y = p.y;
    }
};

static f32 sYawBoy = -59.65f;
static f32 sYawGirl = 59.65f;

static void LoadPackA(int file, int b, void* pack) {
    LoadModulePack(file, b, pack, 5, 1);
}

static void LoadPackB(int file, int b, void* data) {
    LoadModuleFile(file, b, data, 5, 1);
}

struct PackLoad {
    void (*mDone)(int file, int b, void* data);
    u32 mCount;
};
static PackLoad sPackLoads[2] = {{LoadPackA, 4}, {LoadPackB, 4}};
static const PackInfo sPack = {0x8EA, 2, (PackInfo::Param*)sPackLoads};

static const CharSpec sChars[2] = {
    {0x1123, 0x1133, 0x113A, 0x13D5, 15, {-3.5f, 0.0f, 0.0f}, -1.5707964f, {0.0f, 0.0f, 0.0f}},
    {0x110C, 0x111B, 0x1122, 0x13D6, 16, {3.5f, 0.0f, 0.0f}, 1.5707964f, {0.0f, 0.0f, 0.0f}},
};

static Color sLightGrey(0x80, 0x80, 0x80, 0xFF);
static Color sLightDark(0x20, 0x20, 0x20, 0xFF);
static Color sLightWarm(0xFF, 0xF0, 0xDC, 0xFF);
static UvRect sTextRect(0x20, 0x20, 0x260, 0x44);
static MemoryCardFile sFiles[10];

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

static inline s16 SMin(s16 a, s16 b) {
    return a < b ? a : b;
}

static inline s16 SMax(s16 a, s16 b) {
    return a > b ? a : b;
}

static inline f32 FMin(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 FMax(f32 a, f32 b) {
    return a > b ? a : b;
}

// The system state is a fade or reset (main.dol's checks, inlined).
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

static inline u8 PadBit(PlayerPad* pad, int shift) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mButtons >> shift) & 1 : 0;
}

static inline u8 PadRepeatBit(PlayerPad* pad, int shift) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mRepeat >> shift) & 1 : 0;
}

ModeStartCreatePlayData::ModeStartCreatePlayData(u8 save) : Mode(3), mLoader(NULL) {
    mSave = save;
}

void ModeStartCreatePlayData::Enter() {
    mStack = MenuStackForPlayer(0);
    mStep = 0;
    mNext = 0;
    mGender = 0;
    mShowName = 0;
    mNameFade = 0.0f;
    mReady = 0;
    mPad.mPort = 0;
    *(int*)&mPad.unk1[3] = 0;
    mLoader.mPack = (PackInfo*)&sPack;
    mLoader.Start();
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    gTaskDrawManager.SetState(4, 1);
    {
        SerLoaderMem loader(lbl_8016EF28);
        LoadModule(0x70000004, (DataStream*)&loader, 0, 0, 5, 1);
    }
    sprintf(mFileName, "%s%010u", gSaveFilePrefix, (u32)(OSGetTime() & 0xFFFFFFFF));
    memset(mName, 0, 0xD);
}

void ModeStartCreatePlayData::Exit() {}

void ModeStartCreatePlayData::Update() {
    Step();
    UpdateScene();
    TaskManager* tasks = &gTaskProcessManager;
    tasks->Execute();
}

void ModeStartCreatePlayData::Draw() {
    TaskManager* tasks = &gTaskDrawManager;
    tasks->Execute();
}

// The "boy"/"girl" label and the name over the picked character (a draw
// task).
extern "C" void DrawPickedCharLabel() {
    static UvRect sBoyUv(200, 96, 224, 120);
    static UvRect sGirlUv(216, 120, 240, 144);
    static RGBA sNameBack = {0x00, 0x00, 0x64, 0xFF};
    ModeStartCreatePlayData* m = (ModeStartCreatePlayData*)gCurrentMode;
    if (m->mId != 3) {
        HANG();
    }
    SetScreenProjection();
    Setup2DTexturedWhite();
    if (m->mStep == 2) {
        if (0.0f == m->mSlide) {
            DrawTexturePart(3, &sGirlUv, 300.0f, 250.0f, 900.0f);
        } else if (1.0f == m->mSlide) {
            DrawTexturePart(3, &sBoyUv, 316.0f, 250.0f, 900.0f);
        }
    }
    if (m->mCamera && m->mNameFade > 0.0f) {
        u8 alpha = 255.0f * m->mNameFade;
        Pos3 pos = m->mChars[m->mGender]->Instance()->mPos;
        ProjectToScreen(&pos);
        pos.y += 40.0f;
        SetScreenProjection();
        gFontGlyphSize = 320;
        gFontLineSpacing = 2;
        int w = TextPixelWidth(gSavedPlayerName);
        sNameBack.a = 0.5019608f * alpha;
        Setup2DColoredDepth();
        int half = w / 2;
        DrawFilledRectFadeBorder(pos.x - half, pos.y - 10.0f, 0, w, 20, 8, &sNameBack);
        SetupScreenFont();
        RGBA c = gTextColorWhite;
        c.a = alpha;
        GXSetChanMatColor(4, c);
        PrintfFontText(pos.x - half, pos.y - 10.0f, 0, gSavedPlayerName);
    }
}

void ModeStartCreatePlayData::Step() {
    switch (mStep) {
    case 0:
        if (!mLoader.IsDone()) {
            mLoader.Update();
        } else if (!Fading()) {
            Setup();
            mStep = 1;
            StartLayerFadeBlack(0, 1, 30);
            BGMPlay(13, 100, 30);
        }
        break;
    case 1:
        if (!Fading()) {
            mStep = 2;
        }
        break;
    case 2:
        Input();
        break;
    case 3:
        if (mDimStep >= 0 && mDim >= 8) {
            mStep = 4;
            mText->SetCode((int)sAskName);
            OpenKtieEditor(6, mPad.mPort, 0, OnKeyboard, 1, 0, -1, 3);
            gKtieWindowX = sKeyboardX[mGender];
            gKtieWindowY = 0xDC;
            gKtieWindowPlaced = 1;
            gKtieWindowMovable = 0;
            gKtieLearnsText = 0;
            SetKtiePredictionEnabled(0);
            mNameText = new FrameText(sNameX[mGender], 0xA0, 0x88, 0x24, GetKtieText());
        } else if (mDim <= 0) {
            mStep = 2;
            mText->SetCode((int)sAskGender);
            for (int i = 0; i < 2; i++) {
                mChars[i]->mShow = 1;
            }
        }
        break;
    case 4:
        mNameText->SetCode((int)GetKtieText());
        break;
    case 5:
        ResetFiles();
        if (IsMemoryCardReady(gMemoryCardChannel)) {
            MemoryCardStartFind(gSaveFilePrefix, OnFind);
            mStep = 6;
        } else {
            Confirm();
        }
        break;
    case 7:
        mFileIndex = 0;
        mStep = 8;
        break;
    case 8:
        MemoryCardStartLoad(sFiles[mFileIndex].mName, 0, OnRead);
        mStep = 9;
        break;
    case 11:
        if (mDone) {
            if (mResult == 0) {
                Leave(0);
            } else {
                ShowConfirmMessageBox(gMsgNameNotSavedNoCard, 2, this, OnErrorClosed);
                mStep = 12;
            }
        }
        break;
    case 13:
        if (!Fading()) {
            Teardown();
            switch (mNext) {
            case 0:
                ClearScreenLayer(0);
                SetSaveFileName(mFileName);
                mStep = 14;
                LoadCardNetConfig(OnLoaded);
                break;
            case 1:
                SetNextMode(new ModeStartSelectPlayData());
                break;
            }
        }
        break;
    }
}

void ModeStartCreatePlayData::OnLoaded(int result) {
    SetNextScene(11, 0);
}

static inline void SetPos(SceneInst* inst, const Pos3& p) {
    inst->mPos.x = p.x;
    inst->mPos.y = p.y;
    inst->mPos.z = p.z;
}

static inline void SetRot(SceneInst* inst, f32 x, f32 y, f32 z) {
    inst->mRot.x = x;
    inst->mRot.y = y;
    inst->mRot.z = z;
}

void ModeStartCreatePlayData::Setup() {
    gTaskProcessManager.SetState(4, 1);
    gTaskProcessManager.SetState(5, 1);
    gTaskDrawManager.SetState(2, 1);
    gTaskDrawManager.SetState(3, 1);
    mCamTarget[0] = sCamTarget[0];
    mCamTarget[1] = sCamTarget[1];
    mCamTarget[2] = sCamTarget[2];
    mCamDistance = 18.27f;
    mCamFov = 40.0f;
    mCamPitch = -16.1f;
    mCamYaw = 0.0f;
    mSlide = 0.0f;
    mCamera = CreateModuleInstance(0x70000007, 0, 0, 5);
    if (!mCamera) {
        HANG();
    }
    AddToDrawList(mCamera);
    gTFHCamera = mCamera->Part(4);
    Pos3 lightPos = {0.0f, 10000.0f, 10000.0f};
    mLights[0] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (!mLights[0]) {
        HANG();
    }
    AddToDrawList(mLights[0]);
    SceneInst* inst = mLights[0]->Instance();
    SetPos(inst, lightPos);
    mLights[1] = CreateModuleInstance(0x70000006, 0, 0, 5);
    if (!mLights[1]) {
        HANG();
    }
    AddToDrawList(mLights[1]);
    mLights[0]->Part(2)->mKind = 1;
    mLights[1]->Part(1)->mKind = 1;
    mLights[0]->Part(2)->mColor = sLightDark;
    mLights[1]->Part(1)->mColor = sLightGrey;
    mLights[2] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (!mLights[2]) {
        HANG();
    }
    AddToDrawList(mLights[2]);
    inst = mLights[2]->Instance();
    SetPos(inst, lightPos);
    mLights[3] = CreateModuleInstance(0x70000006, 0, 0, 5);
    if (!mLights[3]) {
        HANG();
    }
    AddToDrawList(mLights[3]);
    mLights[2]->Part(2)->mKind = 2;
    mLights[3]->Part(1)->mKind = 2;
    mLights[2]->Part(2)->mColor = sLightDark;
    mLights[3]->Part(1)->mColor = sLightGrey;
    mLights[4] = CreateModuleInstance(0x70000005, 0, 0, 5);
    if (!mLights[4]) {
        HANG();
    }
    AddToDrawList(mLights[4]);
    mLights[4]->Part(2)->mKind = 1;
    mStage = CreateModuleInstance(0x13D4, 0, 0, 5);
    if (!mStage) {
        HANG();
    }
    AddToDrawList(mStage);
    inst = mStage->Instance();
    inst->mPos.x = 0.0f;
    inst->mPos.y = 0.0f;
    inst->mPos.z = 0.0f;
    mStage->mShow = 2;
    for (u32 i = 0; i < 2; i++) {
        mChars[i] = CreateModuleInstance(sChars[i].mModel, 0, 0, 5);
        if (!mChars[i]) {
            HANG();
        }
        AddToDrawList(mChars[i]);
        inst = mChars[i]->Instance();
        SetPos(inst, sChars[i].mPos);
        SetRot(inst, 0.0f, sChars[i].mAngle, 0.0f);
        inst->mRot.x = WrapAngle(inst->mRot.x);
        inst->mRot.y = WrapAngle(inst->mRot.y);
        inst->mRot.z = WrapAngle(inst->mRot.z);
        f32 scale = gStartModelInfo[sChars[i].mKind].mScale;
        mChars[i]->mShadowJoint = 1;
        mChars[i]->mScale = scale;
        mChars[i]->mShadowAlpha = 1.0f;
        mAnims[i] = 0;
        mStands[i] = CreateModuleInstance(sChars[i].mStand, 0, 0, 5);
        if (!mStands[i]) {
            HANG();
        }
        AddToDrawList(mStands[i]);
        inst = mStands[i]->Instance();
        SetPos(inst, sChars[i].mStandPos);
        mStands[i]->mShow = 0;
        SetSubstanceColorMode(mStands[i], 0);
        SetSubstanceEnvMap(mStands[i], 1);
    }
    SetAnims();
    mText = new FrameText(sTextRect.mX0, sTextRect.mY0, sTextRect.Width(), sTextRect.Height(), sAskGender);
    mReady = 1;
}

static const u8 sFrameHidden[1] = {0x40};

void ModeStartCreatePlayData::Teardown() {
    if (mText) {
        mText->mFlags |= sFrameHidden[0];
        mText = 0;
    }
    if (mCamera) {
        DestroyInstance(mCamera);
        mCamera = 0;
    }
    if (mLights[0]) {
        DestroyInstance(mLights[0]);
        mLights[0] = 0;
    }
    if (mLights[1]) {
        DestroyInstance(mLights[1]);
        mLights[1] = 0;
    }
    if (mLights[2]) {
        DestroyInstance(mLights[2]);
        mLights[2] = 0;
    }
    if (mLights[3]) {
        DestroyInstance(mLights[3]);
        mLights[3] = 0;
    }
    if (mLights[4]) {
        DestroyInstance(mLights[4]);
        mLights[4] = 0;
    }
    if (mStage) {
        DestroyInstance(mStage);
        mStage = 0;
    }
    for (u32 i = 0; i < 2; i++) {
        if (mChars[i]) {
            DestroyInstance(mChars[i]);
            mChars[i] = 0;
        }
        if (mAnims[i]) {
            DestroyAnimGroup(mAnims[i]);
            mAnims[i] = 0;
        }
        if (mStands[i]) {
            DestroyInstance(mStands[i]);
            mStands[i] = 0;
        }
    }
    UnloadModulesInHeap(5);
    gTaskProcessManager.SetState(4, 2);
    gTaskProcessManager.SetState(5, 2);
    gTaskDrawManager.SetState(2, 2);
    gTaskDrawManager.SetState(3, 2);
    mShowName = 0;
    mNameFade = 0.0f;
    mReady = 0;
}

void ModeStartCreatePlayData::Input() {
    if (PadBit(&mPad, 8)) {
        PlaySystemSound(0x10);
        mStep = 3;
        mDim = 0;
        mDimStep = 1;
        return;
    }
    if (PadBit(&mPad, 9)) {
        PlaySystemSound(3);
        Leave(1);
        return;
    }
    if (0.0f == mSlide && PadBit(&mPad, 25)) {
        PlaySystemSound(4);
        mGender = 1;
        SetAnims();
    }
    if (1.0f == mSlide && PadRepeatBit(&mPad, 24)) {
        PlaySystemSound(4);
        mGender = 0;
        SetAnims();
    }
}

void ModeStartCreatePlayData::SetAnims() {
    for (u32 i = 0; i < 2; i++) {
        if (mAnims[i]) {
            DestroyAnimGroup(mAnims[i]);
            mAnims[i] = 0;
        }
        mAnims[i] = CreateAnimGroup(i == mGender ? sChars[i].mPickedAnim : sChars[i].mAnim, 0, 0, 5);
        if (!mAnims[i]) {
            HANG();
        }
        StartAnimGroup(mAnims[i]);
        ModelGroupBind(mAnims[i], mChars[i]);
        mAnims[i]->mAnim->mLoop = 1;
    }
}

void ModeStartCreatePlayData::UpdateScene() {
    if (mReady) {
        switch (mStep) {
        case 3:
            mDim = SMax(SMin(mDim + mDimStep, 8), 0);
            mLights[2]->Part(2)->mColor = BlendColors(sLightDark, COLOR_BLACK, mDim / 8.0f);
            mLights[3]->Part(1)->mColor = BlendColors(sLightGrey, COLOR_BLACK, mDim / 8.0f);
            break;
        }
        switch (mGender) {
        case 0: {
            f32 t = mSlide - 0.06666667f;
            mSlide = 0.0f > t ? 0.0f : t;
            break;
        }
        case 1: {
            f32 t = 0.06666667f + mSlide;
            mSlide = 1.0f < t ? 1.0f : t;
            break;
        }
        }
        f32 wave = cos(3.1415927f * mSlide);
        f32 k = 0.5f - 0.5f * wave;
        mCamYaw = sYawBoy + k * (sYawGirl - sYawBoy);
        for (u32 i = 0; i < 2; i++) {
            f32 w = i == 1 ? k : 1.0f - k;
            mChars[i]->SetShow(w > 0.5f ? 1 : 2);
            RGBA c = *(RGBA*)&COLOR_WHITE;
            c.a = 255.0f * FMax(2.0f * w - 1.0f, 0.0f);
            TintSubstanceMaterials(mStands[i], &c);
        }
        f32 ang = (6.2831855f * (-17.5f + mCamYaw)) / 360.0f;
        Pos3 pos = sChars[mGender].mPos;
        f32 s = sin(ang);
        pos.x += 10000.0f * s;
        pos.y += 10000.0f;
        f32 c = cos(ang);
        pos.z += 10000.0f * c;
        SceneInst* inst = mLights[4]->Instance();
        inst->mPos.x = pos.x;
        inst->mPos.y = pos.y;
        inst->mPos.z = pos.z;
        mLights[4]->Part(2)->mColor = BlendColors(COLOR_BLACK, sLightWarm, 2.0f * (f32)__fabs(k - 0.5f));
        Pos3 eye = {0.0f, 0.0f, 0.0f};
        eye.z = mCamDistance;
        SceneCamera* cam = (SceneCamera*)mCamera->Part(4);
        f32 rx[3][4];
        f32 m[3][4];
        f32 ry[3][4];
        PSMTXRotRad(rx, 'x', 0.017453292f * mCamPitch);
        PSMTXRotRad(ry, 'y', 0.017453292f * mCamYaw);
        PSMTXConcat(ry, rx, ry);
        PSMTXTrans(rx, mCamTarget[0], mCamTarget[1], mCamTarget[2]);
        PSMTXConcat(rx, ry, m);
        PSMTXMultVec(m, (Vec3*)&eye, (Vec3*)&eye);
        inst = mCamera->Instance();
        inst->mPos.x = eye.x;
        inst->mPos.y = eye.y;
        inst->mPos.z = eye.z;
        cam->mTarget.x = mCamTarget[0];
        cam->mTarget.y = mCamTarget[1];
        cam->mTarget.z = mCamTarget[2];
        cam->mAimed = 1;
        cam->mDistance = 2.0f * mCamDistance;
        cam->mFov = (6.2831855f * mCamFov) / 360.0f;
        mNameFade = FMax(FMin(mNameFade + (mShowName ? 0.125f : -0.125f), 1.0f), 0.0f);
    }
}

inline void ModeStartCreatePlayData::CloseName() {
    if (mNameText) {
        mNameText->mFlags |= sFrameHidden[0];
        mNameText = 0;
    }
}

void ModeStartCreatePlayData::OnKeyboard(int result) {
    ModeStartCreatePlayData* m = CUR;
    switch (result) {
    case 2: {
        const char* text = GetKtieText();
        memset(m->mName, 0, 0xD);
        memcpy(m->mName, text, strlen(text));
        CloseKtieEditorForPort(m->mPad.mPort);
        m->ResetFiles();
        m->mStep = 5;
        break;
    }
    case 3:
        m->Retry();
        m->CloseName();
        CloseKtieEditorForPort(m->mPad.mPort);
        break;
    }
}

void ModeStartCreatePlayData::Confirm() {
    ModeStartCreatePlayData* m = CUR;
    SetSavedPlayerName(m->mName);
    gSavedPlayerKind = sChars[m->mGender].mKind;
    m->CloseName();
    CloseKtieEditor();
    m->mStep = 10;
    m->mText->SetCode((int)sConfirmName);
    ClearPadInput(&m->mPad);
    new MenuYesNo(AskPoint(sAskPos[m->mGender]), m, m->mStack, OnAnswer, 1, 1);
    m->mShowName = 1;
}

void ModeStartCreatePlayData::OnCreated(int result) {
    ModeStartCreatePlayData* m = CUR;
    m->mDone = 1;
    m->mResult = result;
}

int ModeStartCreatePlayData::OnAnswer(void* user, int choice) {
    ModeStartCreatePlayData* m = CUR;
    switch (choice) {
    case 1:
        if (m->mSave) {
            gSaveFileName[0] = 0;
        }
        SetSavedPlayerName(m->mName);
        ResetKtieHistory();
        SeedKtiePhrases();
        m->mStep = 11;
        m->mDone = 0;
        CreateSystemSave(m->mFileName, OnCreated);
        if (gMemoryCardEnabled) {
            m->mText->SetCode((int)sStored);
        }
        break;
    default:
        m->Retry();
        break;
    }
    return 3;
}

void ModeStartCreatePlayData::ResetFiles() {
    mFileCount = 0;
    mFileIndex = 0;
    m4D8 = -1;
}

void ModeStartCreatePlayData::OnFind(int result, MemoryCardFile* files, int count) {
    ModeStartCreatePlayData* m = CUR;
    m->mFileCount = count;
    if (result == 0) {
        memcpy(sFiles, files, count * sizeof(MemoryCardFile));
        m->mStep = 7;
    } else if (result == -6 || result == -13) {
        m->Confirm();
    } else if (result == -5) {
        m->Confirm();
    } else {
        m->Confirm();
    }
}

void ModeStartCreatePlayData::OnRead(int result, mpsStream* s) {
    ModeStartCreatePlayData* m = CUR;
    if (result != 0) {
        m->Confirm();
        return;
    }
    if (s) {
        ReadSystemSave(s);
        if (strcmp(m->mName, gSavedPlayerName) == 0) {
            ResetSystemSave();
            m->mText->SetCode((int)sNameUsed);
            m->mStep = 4;
            OpenKtieEditor(6, m->mPad.mPort, 0, OnKeyboard, 1, m->mName, -1, 3);
            gKtieWindowX = sKeyboardX[m->mGender];
            gKtieWindowY = 0xDC;
            gKtieWindowPlaced = 1;
            gKtieWindowMovable = 0;
            gKtieLearnsText = 0;
            SetKtiePredictionEnabled(0);
            return;
        }
        ResetSystemSave();
        m->mFileIndex++;
        if (m->mFileIndex < m->mFileCount) {
            m->mStep = 8;
            return;
        }
        m->Confirm();
        return;
    }
    m->Confirm();
}

void ModeStartCreatePlayData::Retry() {
    mStep = 3;
    mDim = 8;
    mDimStep = -1;
    mShowName = 0;
}

void ModeStartCreatePlayData::OnErrorClosed(void* arg) {
    ((ModeStartCreatePlayData*)arg)->Retry();
}

void ModeStartCreatePlayData::Leave(int next) {
    mStep = 13;
    mNext = next;
    StartLayerFadeBlack(0, 0, 30);
    if (next == 0) {
        BGMFadeOut(30);
    }
}
