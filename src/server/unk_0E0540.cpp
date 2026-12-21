// server.rel's main loop (the same shape as the client's, unk_0849E8.cpp):
// start the mode manager, run frames until a mode change is requested, then
// shut down (into a scene, or back to the title). Also a frame-count
// difference that allows for the counter wrapping. Names are placeholders.
#include "types.h"

extern "C" {
void fn_80029E70(int a); // (main.dol)
void fn_80028B98();      // reads the pads (main.dol)
void DeleteAllMenus();      // (main.dol)
void DeleteUserFrames();      // (main.dol)
void CancelDiscReads();      // (main.dol)
void fn_4_66240();       // (server)
void fn_4_66314();       // (server)
void fn_4_663D8();       // (server)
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
    fn_80029E70(0);
    fn_4_66240();
    InitModeManager();
}

void ServerLoop() {
    do {
        fn_80028B98();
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
    fn_80029E70(1);
    ShutdownModeManager();
    fn_4_66314();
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
    fn_4_663D8();
    DeleteAllMenus();
    DeleteUserFrames();
}
