// server.rel's main loop (the same shape as the client's, ClientMainLoop.cpp):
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
void StartHostGame();       // (server)
void EndHostGame();       // (server)
void SuspendHostGame();       // (server)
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

void ServerInit();
void ServerLoop();
void ServerShutdown();
void ServerShutdownToScene();

int gServerFrame; // frames since start (wraps to 0)

void ServerMain() {
    ServerInit();
    ServerLoop();
    for (int i = 0; i < 30; i++) {
        EndFrame();
        OSYieldThread();
    }
    if (gSceneFlag) {
        ServerShutdownToScene();
    } else {
        ServerShutdown();
    }
}

void ServerInit() {
    gServerFrame = 0;
    SetMasterMute(0);
    StartHostGame();
    InitModeManager();
}

void ServerLoop() {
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
        if (++gServerFrame < 0) {
            gServerFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void ServerShutdown() {
    SetMasterMute(1);
    ShutdownModeManager();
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

void ServerShutdownToScene() {
    CancelDiscReads();
    ShutdownModeManager();
    SuspendHostGame();
    DeleteAllMenus();
    DeleteUserFrames();
}
