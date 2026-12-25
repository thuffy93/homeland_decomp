// start.rel's main loop (the same shape as the client's, ClientMainLoop.cpp):
// start the mode manager, run frames until a mode change is requested, then
// shut down (into a scene, or back to the title). Names are placeholders.
#include "types.h"

extern "C" {
void SetMasterMute(int a); // (main.dol)
void UpdateSoundSystem();      // a frame of the sound system (main.dol)
void DeleteAllMenus();      // (main.dol)
void DeleteUserFrames();      // (main.dol)
void CancelDiscReads();      // (main.dol)
void InitStartSystems();        // (StartSystems)
void ShutdownStartSystems();        // (StartSystems)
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

void StartInit();
void StartLoop();
void StartShutdown();
void StartShutdownToScene();

int gStartFrame; // frames since start (wraps to 0)

void StartMain() {
    StartInit();
    StartLoop();
    for (int i = 0; i < 30; i++) {
        EndFrame();
        OSYieldThread();
    }
    if (gSceneFlag) {
        StartShutdownToScene();
    } else {
        StartShutdown();
    }
}

void StartInit() {
    gStartFrame = 0;
    SetMasterMute(0);
    InitStartSystems();
    InitModeManager();
}

void StartLoop() {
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
        if (++gStartFrame < 0) {
            gStartFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void StartShutdown() {
    SetMasterMute(1);
    ShutdownModeManager();
    ShutdownStartSystems();
    DeleteAllMenus();
    DeleteUserFrames();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
}

void StartShutdownToScene() {
    CancelDiscReads();
    ShutdownModeManager();
    ShutdownStartSystems();
    DeleteAllMenus();
    DeleteUserFrames();
}
