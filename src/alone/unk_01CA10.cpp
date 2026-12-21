// alone.rel's main loop (the same shape as the client's, unk_0849E8.cpp):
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
void fn_2_10E210();      // (alone)
void fn_2_8AF28();       // (alone)
void fn_2_8AFE0();       // (alone)
void fn_2_10E2A0();      // (alone)
void fn_2_8B0EC();       // (alone)
void fn_2_10E2E8();      // (alone)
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
    fn_80029E70(0);
    fn_2_10E210();
    fn_2_8AF28();
    InitModeManager();
}

void AloneLoop() {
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
        if (++gAloneFrame < 0) {
            gAloneFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void AloneShutdown() {
    fn_80029E70(1);
    ShutdownModeManager();
    fn_2_8AFE0();
    fn_2_10E2A0();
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
    fn_2_8B0EC();
    fn_2_10E2E8();
    DeleteAllMenus();
    DeleteUserFrames();
}
