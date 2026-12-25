// alone.rel's main loop (the same shape as the client's, ClientMainLoop.cpp):
// start the mode manager, run frames until a mode change is requested, then
// shut down (into a scene, or back to the title). Also a frame-count
// difference that allows for the counter wrapping. Names are placeholders.
#include "types.h"

extern "C" {
void SetMasterMute(int a); // (main.dol)
void UpdateSoundSystem();      // a frame of the sound system (main.dol)
void DeleteAllMenus();      // (main.dol)
void DeleteUserFrames();      // (main.dol)
void CancelDiscReads();      // (main.dol)
void StartHostGame();      // (alone)
void InitPlaySystems();       // (alone)
void TermPlaySystems();       // (alone)
void EndHostGame();      // (alone)
void SuspendPlaySystems();       // (alone)
void SuspendHostGame();      // (alone)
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

// Frames from `from` to `to`; the counter wraps from 0x7FFFFFFF to 0.
int FramesSince(int from, int to) {
    int d = (0x7FFFFFFF - from) + to;
    if (to >= from) {
        d = to - from;
    }
    return d;
}

void AloneInit();
void AloneLoop();
void AloneShutdown();
void AloneShutdownToScene();

int gAloneFrame; // frames since start (wraps to 0)

void AloneMain() {
    AloneInit();
    AloneLoop();
    for (int i = 0; i < 30; i++) {
        EndFrame();
        OSYieldThread();
    }
    if (gSceneFlag) {
        AloneShutdownToScene();
    } else {
        AloneShutdown();
    }
}

void AloneInit() {
    gAloneFrame = 0;
    SetMasterMute(0);
    StartHostGame();
    InitPlaySystems();
    InitModeManager();
}

void AloneLoop() {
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
        if (++gAloneFrame < 0) {
            gAloneFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void AloneShutdown() {
    SetMasterMute(1);
    ShutdownModeManager();
    TermPlaySystems();
    EndHostGame();
    DeleteAllMenus();
    DeleteUserFrames();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
}

void AloneShutdownToScene() {
    CancelDiscReads();
    ShutdownModeManager();
    SuspendPlaySystems();
    SuspendHostGame();
    DeleteAllMenus();
    DeleteUserFrames();
}
