// Owns the current top-level Mode: switches between modes, runs the
// per-frame update/draw, and provides the two-slot allocator behind
// Mode::operator new. Shared by all four RELs; each
// src/<module>/ModeManager.cpp includes this file with MODULE_<NAME> defined.
#include "game/Mode.h"
#include "game/ModeReset.h"
#if defined(MODULE_ALONE) || defined(MODULE_CLIENT)
#include "game/CModeGameInit.h"
#endif

#define MODE_ID_RESET 9

// Size of each of the two mode slots; the largest Mode in the module fits.
#if defined(MODULE_START)
#define MODE_BUF_SIZE 0x4DC
#elif defined(MODULE_ALONE)
#define MODE_BUF_SIZE 0x504
#elif defined(MODULE_CLIENT)
#define MODE_BUF_SIZE 0x420
#elif defined(MODULE_SERVER)
#define MODE_BUF_SIZE 0x4B4
#endif

// First modes, created in StartFirstMode (only their constructors are needed).
#if defined(MODULE_START)
class ModeStartSelectPlayData : public Mode {
public:
    ModeStartSelectPlayData() : Mode(2) {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0xC4];
};

class MModeMovie : public Mode {
public:
    MModeMovie(int);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0x14];
};
#elif defined(MODULE_SERVER)
class SModeGameInit : public Mode {
public:
    SModeGameInit();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0x4];
};
#endif

struct UnkD6FB8Inner {
    u8 unk0[0x14];
    virtual void Unk08();
    virtual void Unk0C();
};

extern "C" {
extern int gScene;           // the current scene number
extern UnkD6FB8Inner* gSystemMessageFrame;
extern u32 gRetraceCount;
extern s8 gResetPressedInDiscWait;
extern int gMemoryCardOp;
void DeleteClosedMenus(void);
void UpdateFrames(void);
void DeleteClosedFrames(void);
void UpdateMessageBox(void);
void fn_800154E4(void);
void UpdatePads(void);
u8 UpdateDiscReads(void);
u8 IsDiscDriveFatal(void);
void UpdateMemoryCardOp(void);
void PlayTune(int, int, int);
void PrepareFrameDraw(void);
int OSGetResetButtonState(void);
#if defined(MODULE_ALONE)
void UpdateLevelUpLog(void);
void FadeOutMusic(int);
void PlaySituationTune__Fv(void); // MusicManager.cpp
void UpdateMusicPause(void);
void UpdateZoneLoader__Fv(void); // SerLoaderLinear.cpp
void UpdateSaveWrite__Fv(void); // SaveWrite14B41C.cpp
#elif defined(MODULE_SERVER)
void UpdateZoneLoader__Fv(void); // SerLoaderLinear.cpp
void UpdateSaveWrite__Fv(void); // SaveWrite14B41C.cpp
#endif
}
#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
int FramesSince(int from, int to); // the main loop (alone AloneMainLoop, server ServerMainLoop)
#endif

#define HANG() while (true) {}

static u8 sModeBuf[2][MODE_BUF_SIZE] __attribute__((aligned(32)));
static u8 sModeBufUsed;
Mode* gCurrentMode;
static Mode* sNextMode;
static int sFrameCount;
static s16 sUnkTimer;
u8 gModeUpdateType;

void StartFirstMode();
void SetModeUpdateType(u8 type);
void SetNextMode(Mode* mode);
void ApplyNextMode();
void UpdateUnkTimer();

void InitModeManager() {
    sModeBufUsed = 0;
    gCurrentMode = NULL;
    sNextMode = NULL;
    sFrameCount = 0;
    sUnkTimer = -1;
    gModeUpdateType = 0;
    StartFirstMode();
}

void ShutdownModeManager() {
    if (gCurrentMode != NULL) {
        gCurrentMode->Exit();
        delete gCurrentMode;
    }
}

void* AllocModeBuffer(u32 size) {
    if (size > MODE_BUF_SIZE) {
        HANG();
    }
    if ((sModeBufUsed & 3) == 3) {
        HANG();
    }
    if ((sModeBufUsed & 1) == 1) {
        sModeBufUsed |= 2;
        return sModeBuf[1];
    }
    sModeBufUsed |= 1;
    return sModeBuf[0];
}

void FreeModeBuffer(void* p) {
    if (p == sModeBuf[0]) {
        sModeBufUsed &= ~1;
    } else if (p == sModeBuf[1]) {
        sModeBufUsed &= ~2;
    } else {
        HANG();
    }
}

void StartFirstMode() {
#if defined(MODULE_START)
    int boot = gScene;
    switch (boot) {
    case 1:
        SetNextMode(new ModeStartSelectPlayData());
        break;
    case 2:
        SetNextMode(new ModeStartSelectPlayData());
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        SetNextMode(new MModeMovie(boot - 3));
        break;
    default:
        HANG();
    }
#else
    switch (gScene) {
#if defined(MODULE_ALONE)
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        SetNextMode(new CModeGameInit(0));
        break;
#elif defined(MODULE_CLIENT)
    case 14:
    case 15:
    case 16:
        SetNextMode(new CModeGameInit(0));
        break;
#elif defined(MODULE_SERVER)
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        SetNextMode(new SModeGameInit());
        break;
#endif
    default:
        HANG();
    }
#endif
    ApplyNextMode();
}

void UpdateModeManager() {
    if (gCurrentMode->mId != MODE_ID_RESET) {
        UpdatePads();
#if defined(MODULE_ALONE)
        u8 r = UpdateDiscReads();
        if (!r && gModeUpdateType == 0) {
            SetModeUpdateType(2);
            FadeOutMusic(0);
        } else if (r && gModeUpdateType == 2) {
            SetModeUpdateType(0);
            PlaySituationTune__Fv();
        }
        UpdateMemoryCardOp();
        UpdateZoneLoader__Fv();
        UpdateSaveWrite__Fv();
#else
        UpdateDiscReads();
        UpdateMemoryCardOp();
#if defined(MODULE_SERVER)
        UpdateZoneLoader__Fv();
        UpdateSaveWrite__Fv();
#endif
#endif
    }

    static u8 sResetRequested = 0;

    if (!IsDiscDriveFatal()) {
        if (gResetPressedInDiscWait) {
            sResetRequested = 1;
            gResetPressedInDiscWait = 0;
        }
        if (OSGetResetButtonState() != 0) {
            sResetRequested = 1;
        } else if (sResetRequested && gMemoryCardOp == 0) {
            sResetRequested = 0;
#if defined(MODULE_ALONE)
            SetModeUpdateType(0);
#endif
            SetNextMode(new ModeReset(false));
            return;
        }
    }

#if defined(MODULE_ALONE)
    UpdateUnkTimer();
    switch (gModeUpdateType) {
    case 4:
        if (gMemoryCardOp == 0) {
            gSystemMessageFrame->Unk0C();
            UpdateLevelUpLog();
        }
        PrepareFrameDraw();
        UpdateMessageBox();
        UpdateMusicPause();
        break;
    case 1:
    case 2:
    case 3:
    case 5:
        if (gMemoryCardOp == 0) {
            fn_800154E4();
            UpdateFrames();
            UpdateLevelUpLog();
        }
        PrepareFrameDraw();
        UpdateMessageBox();
        UpdateMusicPause();
        break;
    default:
        HANG();
    case 0:
    case 6:
        gCurrentMode->Update();
        sFrameCount++;
        break;
    }
#else
    gCurrentMode->Update();
    sFrameCount++;
#endif
}

#if defined(MODULE_ALONE)
void SetModeUpdateType(u8 type) {
    gModeUpdateType = type;
}
#endif

void DrawModeManager() {
    gCurrentMode->Draw();
}

void SetNextMode(Mode* mode) {
    if (sNextMode != NULL) {
        HANG();
    }
    if (mode->mId == MODE_ID_RESET && gCurrentMode != NULL &&
        gCurrentMode->mId == MODE_ID_RESET) {
        return;
    }
    sNextMode = mode;
}

void ApplyNextMode() {
    if (sNextMode != NULL) {
        if (gCurrentMode != NULL) {
            if (sNextMode->mId != MODE_ID_RESET) {
                gCurrentMode->Exit();
            }
            delete gCurrentMode;
            DeleteClosedMenus();
            DeleteClosedFrames();
        }
        gCurrentMode = sNextMode;
        gCurrentMode->Enter();
        sNextMode = NULL;
    }
}

#if defined(MODULE_ALONE)
int GetModeFrameCount() {
    return sFrameCount;
}

void UnkModeFrameFunc(int x) {
    FramesSince(x, GetModeFrameCount());
}

void StartUnkTimer() {
    FadeOutMusic(500);
    PlayTune(0x40, 100, 1);
    sUnkTimer = 90;
}

void UpdateUnkTimer() {
    if (sUnkTimer >= 0) {
        if (sUnkTimer == 90) {
            SetModeUpdateType(5);
        }
        if (--sUnkTimer == 0) {
            SetModeUpdateType(0);
        }
    }
}
#elif defined(MODULE_SERVER)
// Server time in frames: the main-loop tick count is at 60 Hz, game logic at 30.
int GetModeFrameCount() {
    return gRetraceCount * 30 / 60;
}

void UnkModeFrameFunc(int x) {
    FramesSince(x, GetModeFrameCount());
}
#endif
