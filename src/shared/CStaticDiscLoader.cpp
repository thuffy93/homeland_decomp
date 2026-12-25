// The static disc pack (client and alone; CModeStateLoginServer loads it):
// the model packs, maps and textures every field shares, read once. The
// two-player files are skipped in one player's game and the reverse; when
// all are in, main.dol's three built-in resource blocks are registered.
// Release (GameModeSystems, leaving the game) frees them for the next load.
// Matching in alone and client.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CStaticDiscLoader.h"
#endif
#include "game/PackDiscLoader.h"
#include "game/main/SerLoader.h"
#include "game/common.h"

extern "C" {
void AddLoadingProgress(int n); // the progress (main.dol)
void LoadModuleFile(int file, int b, void* data, int heap, int a);
void LoadRequiredModuleFile(int file, int b, void* data);
void* LoadModule(u32 key, SerLoader* loader, void* buffer, int size, int align, int flag);
void UnloadNonFieldModules();
extern int gNotFirstPlay;         // 0: the first-play adventure, 1: every other scene
extern SerMemSegment gWeaponTrailModelKind3[]; // main.dol's built-in resource blocks
extern SerMemSegment gWeaponTrailModelKind2[];
extern SerMemSegment gWeaponTrailModelKind1[];
}
void LoadModelPackFile(int a, int b, void* buffer);

class AppearanceCCreature {
public:
    static void ReleaseHeaps();
};

class CStaticDiscLoader : public PackDiscLoader {
public:
    CStaticDiscLoader();
    virtual ~CStaticDiscLoader() {}
    virtual void Start();
    virtual void OnFinished();
    virtual bool ShouldLoad(int group, int index);
};

static s8 sLoaded;

extern "C" {
void LoadStaticModelPack(int file, int b, void* data);
void LoadStaticModule(int file, int b, void* data);
void LoadStaticModuleOrDrop(int file, int b, void* data);
}

static PackInfo::Param sParams[8] = {
    {(u32)LoadStaticModelPack, 4}, {(u32)LoadStaticModelPack, 4}, {(u32)LoadStaticModelPack, 4}, {(u32)LoadRequiredModuleFile, 4},
    {(u32)LoadRequiredModuleFile, 4}, {(u32)LoadStaticModule, 4}, {(u32)LoadStaticModuleOrDrop, 4}, {(u32)LoadRequiredModuleFile, 4},
};
static PackInfo sPack = {0x8EF, 8, sParams};

CStaticDiscLoader::CStaticDiscLoader() : PackDiscLoader(0) {
    mPack = &sPack;
    if (sLoaded) {
        mDone = 1;
    }
}

void CStaticDiscLoader::Start() {
    if (!sLoaded) {
        PackDiscLoader::Start();
    }
}

// Frees the static pack (leaving the game).
extern "C" void FreeStaticPack() {
    AppearanceCCreature::ReleaseHeaps();
    UnloadNonFieldModules();
    sLoaded = 0;
}

void CStaticDiscLoader::OnFinished() {
    {
        SerLoaderMem loader(gWeaponTrailModelKind3);
        LoadModule(0x70000001, &loader, 0, 0, 2, 1);
    }
    {
        SerLoaderMem loader(gWeaponTrailModelKind2);
        LoadModule(0x70000002, &loader, 0, 0, 2, 1);
    }
    {
        SerLoaderMem loader(gWeaponTrailModelKind1);
        LoadModule(0x70000003, &loader, 0, 0, 2, 1);
    }
    sLoaded = 1;
}

bool CStaticDiscLoader::ShouldLoad(int group, int index) {
    u32 g = group;
    if (gNotFirstPlay == 0) {
        if (g == 0x8F0 || g == 0x8F3) {
            return 0;
        }
    } else if (gNotFirstPlay != 0) {
        if (g == 0x8EF || g == 0x8F2) {
            return 0;
        }
    }
    return 1;
}

extern "C" void LoadStaticModelPack(int file, int b, void* data) {
    LoadModelPackFile(file, b, data);
    AddLoadingProgress(0xF);
}

extern "C" void LoadStaticModule(int file, int b, void* data) {
    LoadModuleFile(file, b, data, 2, 1);
    AddLoadingProgress(5);
}

extern "C" void LoadStaticModuleOrDrop(int file, int b, void* data) {
    if (!gNotFirstPlay) {
        GameHeapFree(data);
    } else {
        LoadModuleFile(file, b, data, 2, 1);
    }
    AddLoadingProgress(5);
}
