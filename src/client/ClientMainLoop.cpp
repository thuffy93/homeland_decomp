// The client's main loop: start the mode manager, run frames until a mode
// change is requested, then shut down (into a scene, or back to the
// title). Names are placeholders.
#include "types.h"

extern "C" {
void SetMasterMute(int a);  // (main.dol)
void UpdateSoundSystem();       // a frame of the sound system (main.dol)
void DeleteAllMenus();       // (main.dol)
void DeleteUserFrames();       // (main.dol)
void CancelDiscReads();       // (main.dol)
void InitPlaySystems();        // (GameModeSystems)
void TermPlaySystems();        // (GameModeSystems)
void SuspendPlaySystems();        // (GameModeSystems)
void OSYieldThread();
}
void EndFrame();
void InvalidateCaches();
void InitModeManager();
void ShutdownModeManager();
void UpdateModeManager();
void DrawModeManager();
void ApplyNextMode();
extern int gNextMode;
extern s8 gSceneFlag;

void ClientInit();
void ClientLoop();
void ClientShutdown();
void ClientShutdownToScene();

int gClientFrame; // frames since start (wraps to 0)

void ClientMain() {
    ClientInit();
    ClientLoop();
    for (int i = 0; i < 30; i++) {
        EndFrame();
        OSYieldThread();
    }
    if (gSceneFlag) {
        ClientShutdownToScene();
    } else {
        ClientShutdown();
    }
}

void ClientInit() {
    gClientFrame = 0;
    SetMasterMute(0);
    InitPlaySystems();
    InitModeManager();
}

void ClientLoop() {
    do {
        UpdateSoundSystem();
        OSYieldThread();
        UpdateModeManager();
        OSYieldThread();
        InvalidateCaches();
        DrawModeManager();
        OSYieldThread();
        EndFrame();
        OSYieldThread();
        ApplyNextMode();
        if (++gClientFrame < 0) {
            gClientFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void ClientShutdown() {
    SetMasterMute(1);
    ShutdownModeManager();
    TermPlaySystems();
    DeleteAllMenus();
    DeleteUserFrames();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
}

void ClientShutdownToScene() {
    CancelDiscReads();
    ShutdownModeManager();
    SuspendPlaySystems();
    DeleteAllMenus();
    DeleteUserFrames();
}
