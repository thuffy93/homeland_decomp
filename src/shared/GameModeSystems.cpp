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
extern int lbl_804D6FB8;
extern u8 lbl_804D6E00;
extern u8 lbl_804D6E01;
extern int lbl_804D6D48;
extern u8 lbl_804D78C2;
extern u8 lbl_8017C848[]; // the network settings (main.dol)
extern TextColor lbl_804D5C8C;
extern int lbl_804D9664;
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
    /* 0x10 */ int m10;
    /* 0x14 */ u8 m14;
    /* 0x15 */ u8 unk15[0xF];
    /* 0x24 */ int m24;
    /* 0x28 */ u8 unk28[4];
    /* 0x2C */ s16 m2C;
    /* 0x2E */ u8 m2E;
    /* 0x2F */ s8 m2F;
};
extern LinkState lbl_8017C660;

static inline void ResetLink() {
    LinkState* s = &lbl_8017C660;
    if (s->mActive && s->m2F) {
        s->mActive = 0;
        s->m10 = -1;
        s->m14 = 0;
        s->m24 = 0;
        s->m2C = 0;
        s->m2E = 0xFF;
        s->m2F = 0;
    }
}

#ifndef MODULE_ALONE
// Waits out a network error message before going on.
static inline void WaitNetError(void* settings) {
    if (ClientNetIsBusy() && NetSettingsMpsMode(settings) == 1) {
        InvalidateCaches();
        TextColor color = lbl_804D5C8C;
        DrawTextWindowCentered(lbl_804D9664, &color, 0x14);
        EndFrame();
    }
}
#endif

extern "C" void InitPlaySystems() {
    InitDraw2D();
    ClearSystemMessages(lbl_804D6FB8);
    LoadStageSoundGroups();
    SetMusicVolume(lbl_804D6E00);
    SetSoundEffectsVolume(lbl_804D6E01);
    InitRenderer(0xC00000, 10000);
    ClientNetInit();
    InitEventState();
    ResetZoneScene();
#ifndef MODULE_ALONE
    ResetLobbyTimer();
#endif
    InitMusic();
    lbl_804D78C2 = 0;
    if (lbl_804D6D48 == 11) {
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
    void* settings = lbl_8017C848;
    WaitNetError(settings);
#endif
    ClientNetTerm();
    UnloadModuleById(0xF7);
    UnloadModuleById(0xF8);
    ShutdownRenderer();
    lbl_804D78C2 = 1;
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
    void* settings = lbl_8017C848;
    WaitNetError(settings);
#endif
    ClientNetTerm();
    UnloadModuleById(0xF7);
    UnloadModuleById(0xF8);
    ShutdownRenderer();
}
