// The host game's start and end (alone GameInit10E210, server GameInit10E210):
// resets and sets up every host subsystem when a game starts (the save
// state, clients, items, zones, phenomena, teams, sounds; the server also
// its task managers and god system), and shuts them down again. The main
// loops (AloneMainLoop.cpp, ServerMainLoop.cpp) call these by their address names,
// which they keep. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/ScriptBuiltinCallees.h"

#ifdef MODULE_SERVER
#define GameStart StartHostGame
#define GameEnd EndHostGame
#define GameSuspend SuspendHostGame
#else
#define GameStart StartHostGame
#define GameEnd EndHostGame
#define GameSuspend SuspendHostGame
#endif

class Phenomenon {
public:
    void InitPool();
    void ReleasePool();
};

void ResetSave();
void ResetSaveWrite();
void InitClients();
void ShutdownClients();
void Host147250();
void CurrentGridNop();
void FreeCurrentGrid();
void InitItems();
void ShutdownItems();
void ClearTeams();
void Host119B00();
Phenomenon* Host116C18();
void HostA0188();

extern "C" {
void InitDraw2D(void);
void ClearSystemMessages(void* p);
void StopAllTunes(void);
#ifdef MODULE_SERVER
void LoadServerSoundGroups(void);
void SetSoundEffectsVolume(u8 a);
void PopListedSoundGroups(void);
void UnloadServerSoundGroups(void);
int NetSettingsMpsMode(struct NetSettings* settings); // the connection type (1: PPP)
void DrawTextWindowCentered(void* a, void* b, int size);
void InitClientDelayLogs(void);
void ShutdownClientDelayLogs(void);
void ResetWorldEnd(void);
void InitGodSystem(void* list);
void LoadGodMapTextures(void);
void FreeGodMapTextures(void);
u8 ServerNetIsBusy(void);    // whether the network is busy (SNetStartupTask.cpp)
void ServerNetShutdown(void);  // shuts the network down
#else
void AloneHostNetShutdown(void);
#endif
}

void MusicInit(); // Host115628.cpp
extern void* gSystemMessageFrame;
extern int sSoundCount; // ZoneSound115D38.cpp
#define SOUND_COUNT sSoundCount

#ifdef MODULE_SERVER
struct NetSettings;
class STaskProcessManager {
public:
    void Setup();
};
class STaskDrawManager {
public:
    void Setup();
};
extern STaskProcessManager gTaskProcessManager;
extern STaskDrawManager gTaskDrawManager;
extern u8 gActingList[];
extern u8 gGodVolumeSetting;
extern u8 gDiscWaitAllowed;
extern NetSettings gNetSettings; // the network settings (system_save.cpp)
extern void* gMsgDisconnectingNetwork;
extern u32 gTextColorBlack;
void InvalidateCaches();
void EndFrame();
#else
extern u8 gHostReady;
#endif

extern "C" void GameStart(void) {
#ifdef MODULE_SERVER
    LoadServerSoundGroups();
    SetSoundEffectsVolume(gGodVolumeSetting);
#endif
    InitDraw2D();
    SBC_A00F8();
    ResetSave();
    ResetSaveWrite();
    ClearSystemMessages(gSystemMessageFrame);
    SBC_A0E10();
    InitClients();
#ifdef MODULE_SERVER
    InitClientDelayLogs();
#else
    gHostReady = 1;
#endif
    Host147250();
    CurrentGridNop();
    InitItems();
    SBC_1015C0();
    SBC_1088DC();
    SBC_107200();
    SBC_107AB4();
#ifdef MODULE_SERVER
    ResetWorldEnd();
#endif
    ((Phenomenon*)SBC_C8F48())->InitPool();
    SBC_A6254();
    ClearTeams();
    Host119B00();
#ifdef MODULE_SERVER
    MusicInit();
    SOUND_COUNT = 0;
    InitGodSystem(gActingList);
    LoadGodMapTextures();
    gTaskProcessManager.Setup();
    gTaskDrawManager.Setup();
    gDiscWaitAllowed = 0;
#else
    MusicInit();
    SOUND_COUNT = 0;
#endif
}

#ifdef MODULE_SERVER
// Shuts the network down; over PPP a last frame is drawn first.
static inline void CloseNetwork(NetSettings* settings) {
    if (ServerNetIsBusy() && NetSettingsMpsMode(settings) == 1) {
        InvalidateCaches();
        u32 word = gTextColorBlack;
        DrawTextWindowCentered(gMsgDisconnectingNetwork, &word, 0x14);
        EndFrame();
    }
    ServerNetShutdown();
}
#endif

extern "C" void GameEnd(void) {
    StopAllTunes();
    Host116C18()->ReleasePool();
#ifdef MODULE_SERVER
    FreeGodMapTextures();
#endif
    SBC_C8F84();
    SBC_108930();
    SBC_1016C4();
    ShutdownItems();
    ShutdownClients();
#ifdef MODULE_SERVER
    ShutdownClientDelayLogs();
    PopListedSoundGroups();
    UnloadServerSoundGroups();
#endif
    FreeCurrentGrid();
#ifdef MODULE_SERVER
    NetSettings* settings = &gNetSettings;
    CloseNetwork(settings);
    HostA0188();
    gDiscWaitAllowed = 1;
#else
    AloneHostNetShutdown();
    HostA0188();
#endif
}

extern "C" void GameSuspend(void) {
#ifdef MODULE_SERVER
    StopAllTunes();
    PopListedSoundGroups();
    UnloadServerSoundGroups();
    FreeGodMapTextures();
    NetSettings* settings = &gNetSettings;
    CloseNetwork(settings);
#endif
}
