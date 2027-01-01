// The field loader (client SerLoaderLinear.cpp, alone FieldDiscLoader; the original's
// debug string calls it CZoneDiscLoader): the current field's files are
// read from the disc in seven steps (each step's files are read through
// main.dol's table of seven file ranges per map), and when the last is in
// the field is set up. Step 1 is the field header (its name, colours, fog,
// camera and appearance ids), step 2 the models, step 4 the model pack, step
// 5 the map files (read through CameraField's loaders) and the textures,
// steps 3 and 6 other data. Names are placeholders.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/FieldDiscLoader.h"
#endif
#include "game/common.h"
#include "game/Camera.h"
#include "game/main/SerLoader.h"

#define HANG() while (true) {}

// Reads from a block of memory.
class SerLoaderLinear : public SerLoaderBuffered {
public:
    static void* operator new(u32 size);

    SerLoaderLinear(void* data, u32 size) : SerLoaderBuffered(size, 0) {
        mData = (u8*)data;
        mBuffer = (u8*)data;
    }
    virtual ~SerLoaderLinear() {}
    virtual u32 Tell() {
        return mPos;
    }

    /* 0x14 */ u8* mData;
};

typedef void (*DiscCallback)(int file, int b, void* data);

// A map's files of one step in main.dol's table (seven per map).
struct FileRange {
    u16 mFirst;
    u16 mCount;
};

// The field header (only the fields read here).
struct FieldHeader {
    /* 0x00 */ u8 mName[0xC];
    /* 0x0C */ Color mColor;
    /* 0x10 */ u8 mColors[0x10];
    /* 0x20 */ u8 mFog[4];
    /* 0x24 */ u16 mFogNear;
    /* 0x26 */ u16 mFogFar;
    /* 0x28 */ u8 mFogType;
    /* 0x29 */ u8 mCameraMode;
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ Vec3 mCameraView;
    /* 0x38 */ u8 unk38[4];
    /* 0x3C */ u8 mParticleSettings[0x24];
    /* 0x60 */ u8 mSpotShadeAlpha;
    /* 0x64 */ u32 mModelId;
    /* 0x68 */ u32 mAnimId;
};

extern "C" {
void* GameHeapAlloc(int heap, u32 size);
void BeginDiscReads(void);
u8 AreDiscReadsDone(void);                                         // the disc is free
void QueueDiscRead(int file, int a, DiscCallback done, int b); // reads a file
u32 DiscFileSizeAligned(int file);                                    // its size
u32 DiscFileSize(int file); // the file's size
void AddLoadingProgress(int n);
void SetTexture2DPalette(int texture, void* data);
void LoadModuleFile(int file, int b, void* data, int heap, int a);
void* LoadModule(u32 key, void* loader, void* buffer, int size, int align, int flag);
void SetRenderFogType(int mode); // hangs unless mode is 0 or 2-7
void SetCurrentZoneMap(int map);
void RecheckParticleMesh(const char* name);
void InitParticleSystem(void);
void SetParticleSettings(void* data);
void SetParticleMesh(void* data);
void SetParticleMeshSize(u32 size);
void LoadFollowCamera(CameraFollow* f);
void SetScriptedView(CameraFollow* f, u8 mode, const Vec3* view);
extern FileRange gZoneFileRanges[];
extern s32 gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
extern s8 gDiscReadsUnthrottled;  // set while nothing is loading
extern u32 gFinishedDiscReads;
extern u8 gHeapAllocFromTail; // allocate from the tail of the heap
extern u8 gFogColor[4];
extern f32 gFogStart;
extern f32 gFogEnd;
extern int gZoneFogType;
extern u8 gSpotShadeAlpha;
extern u32 gAppearanceModelId;
extern u32 gAppearanceAnimId;
}
void FieldLoadSky(CameraField* f);
void LoadModelPack(void* pack, u32 size, int mode);

inline void* SerLoaderLinear::operator new(u32 size) {
    gHeapAllocFromTail = 1;
    void* p = GameHeapAlloc(4, size);
    gHeapAllocFromTail = 0;
    return p;
}

#define CAMERA ((u8*)&gCamera)
// alone's Camera is 0x44 bytes shorter before the field (0x4D4 vs 0x518).
#ifdef MODULE_ALONE
#define FIELD ((CameraField*)(CAMERA + 0xC4))
#define CAMERA_NAME 0x23D
#else
#define FIELD ((CameraField*)(CAMERA + 0x108))
#define CAMERA_NAME 0x281
#endif

// Unreferenced file statics (as in the server's SerLoaderLinear).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

void OnHeader(int file, int b, void* data);
void OnPackFile(int file, int b, void* data);
void OnModels(int file, int b, void* data);
void OnData3(int file, int b, void* data);
void OnFile(int file, u32 b, void* data);
void OnData6(int file, int b, void* data);

static DiscCallback sSteps[7] = {0, OnHeader, OnModels, OnData3, OnPackFile, (DiscCallback)OnFile, OnData6};

static void (CameraField::*sFileLoaders[4])(SerLoader*, int) = {
    &CameraField::LoadObjects,
    &CameraField::LoadFile4,
    &CameraField::LoadFile5,
    &CameraField::LoadFile6,
};

static int sMap;
static int sStep;
// The field is loaded: CModeStateLoginServer and CModeGameMoveZone wait on
// it by its label, so it carries that name (one object, as in the original).
#ifdef MODULE_ALONE
#define sDone gFieldLoaded
#else
#define sDone gFieldLoaded
#endif
u8 sDone;

void ReadNextStep();
void FinishFieldLoad();

void SetFieldLoaded() {
    sDone = 1;
}

void StartFieldLoad(int map) {
    gDiscReadsUnthrottled = 0;
    if (!AreDiscReadsDone()) {
        HANG();
    }
    sMap = map;
    sStep = 1;
    sDone = 0;
    for (int i = 0; i < 6; i++) {
    }
    ReadNextStep();
}

void UpdateFieldLoad() {
    if (AreDiscReadsDone()) {
        if (sStep == 7) {
            sDone = 1;
            FinishFieldLoad();
            gDiscReadsUnthrottled = 1;
        } else {
            ReadNextStep();
        }
    }
}

void FinishFieldLoad() {
    SetCurrentZoneMap(sMap);
#ifdef MODULE_ALONE
    *(u32*)(CAMERA + 0x4CC) = 0;
#else
    *(u32*)(CAMERA + 0x510) = 0;
#endif
    RecheckParticleMesh("CZoneDiscLoader::_onDiscLoaded");
}

void ReadNextStep() {
    if (!AreDiscReadsDone()) {
        HANG();
    }
    BeginDiscReads();
    gFinishedDiscReads = 0;
    FileRange* files = &gZoneFileRanges[sMap * 7 + sStep];
    for (int i = 0; i < files->mCount; i++) {
        QueueDiscRead(files->mFirst + i, 0, sSteps[sStep], 4);
    }
    sStep++;
    AddLoadingProgress(1);
}

void OnHeader(int file, int b, void* data) {
    CameraField* f = FIELD;
    FieldHeader* hdr = (FieldHeader*)data;
    FieldLoadSky(f);
    InitParticleSystem();
    for (int i = 0; i < 0xC; i++) {
        CAMERA[CAMERA_NAME + i] = hdr->mName[i];
    }
    u32 w = *(u32*)&hdr->mColor;
    *(Color*)&f->mHead.mF8 = *(Color*)&w;
    int mode = hdr->mFogType;
    gZoneFogType = mode;
    SetRenderFogType(mode);
    gFogColor[0] = hdr->mFog[0];
    gFogColor[1] = hdr->mFog[1];
    gFogColor[2] = hdr->mFog[2];
    gFogColor[3] = hdr->mFog[3];
    gFogStart = hdr->mFogNear;
    gFogEnd = hdr->mFogFar;
    SetParticleSettings(hdr->mParticleSettings);
    CameraFollow* follow = &f->mHead.mFollow;
    LoadFollowCamera(follow);
    SetScriptedView(follow, hdr->mCameraMode, &hdr->mCameraView);
    gSpotShadeAlpha = hdr->mSpotShadeAlpha;
    gAppearanceModelId = hdr->mModelId;
    gAppearanceAnimId = hdr->mAnimId;
    GameHeapFree(data);
}

void OnPackFile(int file, int b, void* data) {
    LoadModelPack(data, DiscFileSizeAligned(file), 1);
    GameHeapFree(data);
}

void OnModels(int file, int b, void* data) {
    SerLoaderLinear loader(data, DiscFileSizeAligned(file));
    u32 key;
    SerLoader& l = loader;
    l.Read(&key, 4);
    loader.Seek(0, 1);
    LoadModule(key, &loader, 0, 0, 5, 1);
    GameHeapFree(data);
}

void OnFile(int file, u32 b, void* data) {
    if (b >= 8) {
        HANG();
    }
    if (b <= 2 || b == 3) {
        SerLoaderLinear* loader = new SerLoaderLinear(data, DiscFileSizeAligned(file));
        (FIELD->*sFileLoaders[b])(loader, 5);
        delete loader;
        GameHeapFree(data);
    } else if (b == 4) {
        SetParticleMesh(data);
        SetParticleMeshSize(DiscFileSize(file));
    } else if (b == 5) {
        if (gNotFirstPlay == 0) {
            SetTexture2DPalette(0xE, data);
        } else {
            GameHeapFree(data);
        }
    } else if (b == 6) {
        if (gNotFirstPlay != 0) {
            SetTexture2DPalette(0xE, data);
        } else {
            GameHeapFree(data);
        }
    }
}

void OnData6(int file, int b, void* data) {
    SetTexture2DPalette(0xF, data);
}

void OnData3(int file, int b, void* data) {
    LoadModuleFile(file, b, data, 5, 0);
}
