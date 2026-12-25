// The play mode's set-up and tear-down (client and alone): the system,
// sound and network parts, the creatures, items, models and task managers
// started in order and stopped again. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/GameModeSystems.h"
#endif
#include "game/CCreature.h"
#include "game/TaskManager.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
void InitDraw2D();
void ClearSystemMessages(int a);
void LoadStageSoundGroups();
void SetMusicVolume(u8 a);
void SetSoundEffectsVolume(u8 a);
void InitRenderer(u32 size, int count);
void ClearWornAccessories();
void StopAllTunes();
void PopListedSoundGroups();
void UnloadStageSoundGroups();
void UnloadModuleById(int id);
void ShutdownRenderer();
void UnloadModulesInHeap(int a);
void SetScreenFade(f32 a);
void ClearLayers1And3();
int NetSettingsMpsMode(void* settings);
void DrawTextWindowCentered(int message, TextColor* color, int size);
void ClientNetInit(); // the network start task (CNetStartupTask.cpp)
void ClientNetTerm();
u8 ClientNetIsBusy();
void InitEventState(); // EventCommands.cpp
void AbortEventAndReleaseField();
void ReleaseField();
void ResetZoneScene(); // CZone.cpp
void ResetLobbyTimer(); // LobbyTimer.cpp
void InitMusic(); // MusicManager.cpp
void fn_3_83878();
void CreateItemPool(); // the item manager (CItemManager.cpp)
void DestroyItemPool();
void CreateSpotSystem(); // SpotSystem.cpp
void DestroySpotSystem();
void FinishShrinkingSpots();
void FreeStaticPack(); // CStaticDiscLoader.cpp
void PooledObjectsOnLeave(); // TaskObjectList.cpp
extern int gSystemMessageFrame;
extern u8 gMusicVolumeSetting;
extern u8 gSoundEffectsVolumeSetting;
extern int gScene;
extern u8 gDiscWaitAllowed;
extern u8 gNetSettings[]; // the network settings (main.dol)
extern TextColor gTextColorBlack;
extern int gMsgDisconnectingNetwork;
}
void InitCreatures();
void ReleaseCreatures();
void ClearCreatures(int mode);
void InvalidateCaches();
void EndFrame();
#ifdef MODULE_ALONE
void HostA05E8();
#endif

// A link's state (main.dol). Placeholder names.
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0xF];
    /* 0x10 */ int mWorldId;
    /* 0x14 */ u8 mOwner;
    /* 0x15 */ u8 unk15[0xF];
    /* 0x24 */ int mServer;
    /* 0x28 */ u8 unk28[4];
    /* 0x2C */ s16 mToken;
    /* 0x2E */ u8 mFigure;
    /* 0x2F */ s8 mUnsaved;
};
extern LinkState gJoinedWorld;

static inline void ResetLink() {
    LinkState* s = &gJoinedWorld;
    if (s->mActive && s->mUnsaved) {
        s->mActive = 0;
        s->mWorldId = -1;
        s->mOwner = 0;
        s->mServer = 0;
        s->mToken = 0;
        s->mFigure = 0xFF;
        s->mUnsaved = 0;
    }
}

#ifndef MODULE_ALONE
// Waits out a network error message before going on.
static inline void WaitNetError(void* settings) {
    if (ClientNetIsBusy() && NetSettingsMpsMode(settings) == 1) {
        InvalidateCaches();
        TextColor color = gTextColorBlack;
        DrawTextWindowCentered(gMsgDisconnectingNetwork, &color, 0x14);
        EndFrame();
    }
}
#endif

extern "C" void InitPlaySystems() {
    InitDraw2D();
    ClearSystemMessages(gSystemMessageFrame);
    LoadStageSoundGroups();
    SetMusicVolume(gMusicVolumeSetting);
    SetSoundEffectsVolume(gSoundEffectsVolumeSetting);
    InitRenderer(0xC00000, 10000);
    ClientNetInit();
    InitEventState();
    ResetZoneScene();
#ifndef MODULE_ALONE
    ResetLobbyTimer();
#endif
    InitMusic();
    gDiscWaitAllowed = 0;
    if (gScene == 11) {
        ClearWornAccessories();
    }
    InitCreatures();
    CreateItemPool();
    AppearanceCCreature::InitHeaps();
    CreateSpotSystem();
    gTaskProcessManager.Setup();
    gTaskDrawManager.Setup();
}

extern "C" void TermPlaySystems() {
    ResetLink();
    StopAllTunes();
    PopListedSoundGroups();
    UnloadStageSoundGroups();
    ReleaseCreatures();
    DestroyItemPool();
    DestroySpotSystem();
    FreeStaticPack();
#ifndef MODULE_ALONE
    void* settings = gNetSettings;
    WaitNetError(settings);
#endif
    ClientNetTerm();
    UnloadModuleById(0xF7);
    UnloadModuleById(0xF8);
    ShutdownRenderer();
    gDiscWaitAllowed = 1;
}

extern "C" void ClearPlayZone(int mode) {
#ifdef MODULE_ALONE
    if (mode == 1) {
        HostA05E8();
    }
#endif
    ClearCreatures(mode);
    AppearanceCCreature::Sync();
    AbortEventAndReleaseField();
    UnloadModulesInHeap(5);
    SetScreenFade(0.0f);
    PooledObjectsOnLeave();
    FinishShrinkingSpots();
    ClearLayers1And3();
    fn_3_83878();
}

extern "C" void SuspendPlaySystems() {
    ResetLink();
    ReleaseField();
    StopAllTunes();
    PopListedSoundGroups();
    UnloadStageSoundGroups();
#ifndef MODULE_ALONE
    void* settings = gNetSettings;
    WaitNetError(settings);
#endif
    ClientNetTerm();
    UnloadModuleById(0xF7);
    UnloadModuleById(0xF8);
    ShutdownRenderer();
}
