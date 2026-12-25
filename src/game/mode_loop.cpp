// main.dol 0x80005794-0x80005C5C: game initialization and the mode loop.
// Each mode is a REL module (0x3C0F + n) loaded from disc, linked, run
// through its prolog and epilog, and unlinked; SetNextScene picks the next
// mode from a scene number. main.cpp calls InitGame and RunGameMode, the
// REL sources SetNextScene and the scene and flag globals, so those keep
// their address names. Other names are guesses.
#include "game/main/Sheet.h"

struct OSModuleHeader {
    /* 0x00 */ u8 _00[0x20];
    /* 0x20 */ u32 bssSize;
    /* 0x24 */ u8 _24[0x34 - 0x24];
    /* 0x34 */ void (*prolog)();
    /* 0x38 */ void (*epilog)();
};

class AMemManager {
public:
    static void Init();
};

extern "C" {
extern int __float_max[];
int OSLink(OSModuleHeader* module, void* bss);
int OSUnlink(OSModuleHeader* module);
void OSExecv(const char* dolfile, char** argv);
extern f32 lbl_804D6F08;
extern u8 lbl_801ACAA4[];
extern u8 lbl_804D78C2;
void SeedRandomFromTime(void* p);
void InitSystemSave(void);
void InitPads(void);
void InitDiscSystem(void);
void ResetLoadingScreen(void);
void InitMemoryCard(void);
void ResetKtieHistory(void);
void InitRomFont(void);
void InitTextures2D(void);
void InitDraw2D(void);
void InitFrameManager(void);
void InitMenuManager(void);
void InitScreenLayers(void);
void InitMenuStacks(void);
int GetFirstModeFile(void);
int fn_80005C64(void);
void SetLayerBlack(int a);
void InitSoundSystem(void);
void DestroyArenaHeap(int heap, u8 flag);
void fn_80005F84(void);
void fn_80005F90(void);
void ClearChargeSheet(SysMsgSheet* sheet);
void SetMasterMute(int a);
void RelayoutHeaps(int mode);
void BeginDiscReads(void);
OSModuleHeader* QueueDiscReadPartHeap2(int file, int a, int b, int c, int d);
void WaitDiscReads(void);
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
void ShutdownSoundSystem(void);
void BlankVideo(void);

void InitGame(void);
void SetNextScene(int scene, s8 flag);
int RunGameMode(void);
}

int lbl_804D5320 = 1;
static int sMode;
int gNextMode; // also read by the REL code
extern "C" {
int lbl_804D6D48; // the scene
}
static int sPrevScene;
static OSModuleHeader* sModule;
static void* sModuleBss;
extern "C" {
u8 lbl_804D6D58;
u8 lbl_804D6D59;
}
s8 gSceneFlag; // also read by the REL code
static char* sArgv[1];

extern "C" void InitGame(void) {
    lbl_804D6F08 = *(f32*)__float_max;
    SeedRandomFromTime(lbl_801ACAA4);
    AMemManager::Init();
    InitSystemSave();
    InitPads();
    InitDiscSystem();
    ResetLoadingScreen();
    InitMemoryCard();
    ResetKtieHistory();
    InitRomFont();
    InitTextures2D();
    InitDraw2D();
    InitFrameManager();
    InitMenuManager();
    InitScreenLayers();
    InitMenuStacks();
    fn_80005C64();
    SetLayerBlack(0);
    InitSoundSystem();
    lbl_804D5320 = 0;
    sMode = GetFirstModeFile();
    gNextMode = -1;
    sPrevScene = 0;
    lbl_804D6D48 = 3;
    lbl_804D6D58 = 0;
    lbl_804D6D59 = 2;
    gSceneFlag = 0;
    DestroyArenaHeap(4, 0);
    DestroyArenaHeap(3, 0);
    DestroyArenaHeap(2, 0);
}

extern "C" void SetNextScene(int scene, s8 flag) {
    gSceneFlag = flag;
    sPrevScene = lbl_804D6D48;
    lbl_804D6D48 = scene;
    if (scene >= 1 && scene <= 6) {
        gNextMode = 0x3C0F;
    } else if (scene <= 13) {
        gNextMode = 0x3C10;
    } else if (scene <= 16) {
        gNextMode = 0x3C11;
    } else if (scene <= 21) {
        gNextMode = 0x3C12;
    } else {
        while (true) {
        }
    }
    lbl_804D6D58 = 0;
}

void LoadScene() {
    switch (lbl_804D6D48) {
    case 9:
    case 10:
        fn_80005F90();
        break;
    default:
        fn_80005F84();
        break;
    }
}

void SetScene17() {
    SetNextScene(0x11, 0);
    lbl_804D6D58 = 1;
}

void ResetSysMsg() {
    ClearChargeSheet(&gSysMsgSheet);
    gSceneFlag = 0;
    lbl_804D78C2 = 1;
}

extern "C" int RunGameMode(void) {
    SetMasterMute(1);
    ResetSysMsg();
    switch (lbl_804D5320) {
    case 0: {
        LoadScene();
        RelayoutHeaps(sMode);
        BeginDiscReads();
        sModule = QueueDiscReadPartHeap2(sMode, 0, 0, 0, 0);
        WaitDiscReads();
        u32 bssSize = sModule->bssSize;
        if (bssSize == 0) {
            bssSize = 0x20;
        }
        sModuleBss = GameHeapAlloc(2, bssSize);
        if (!OSLink(sModule, sModuleBss)) {
            while (true) {
            }
        }
        sModule->prolog();
        sModule->epilog();
        if (!OSUnlink(sModule)) {
            return 0;
        }
        GameHeapFree(sModuleBss);
        GameHeapFree(sModule);
        DestroyArenaHeap(4, gSceneFlag != 0);
        DestroyArenaHeap(3, gSceneFlag != 0);
        DestroyArenaHeap(2, gSceneFlag != 0);
        sMode = gNextMode;
        gNextMode = -1;
        lbl_804D5320 = 0;
        return 1;
    }
    }
    return 0;
}

int GetModeIndex() {
    switch (sMode) {
    case 0x3C0F:
        return 0;
    case 0x3C10:
        return 1;
    case 0x3C11:
        return 2;
    case 0x3C12:
        return 3;
    case 0x3C14:
        return 4;
    case 0x3C15:
        return 5;
    case 0x3C16:
        return 6;
    default:
        while (true) {
        }
    }
}

void Reboot() {
    ShutdownSoundSystem();
    BlankVideo();
    sArgv[0] = 0;
    OSExecv("netcfg.dol", sArgv);
}
