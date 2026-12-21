// start.rel's main loop (the same shape as the client's, unk_0849E8.cpp):
// start the mode manager, run frames until a mode change is requested, then
// shut down (into a scene, or back to the title). Names are placeholders.
#include "types.h"

extern "C" {
void fn_80029E70(int a); // (main.dol)
void fn_80028B98();      // reads the pads (main.dol)
void DeleteAllMenus();      // (main.dol)
void DeleteUserFrames();      // (main.dol)
void CancelDiscReads();      // (main.dol)
void fn_1_1A50();        // (unk_001A50)
void fn_1_1AB0();        // (unk_001A50)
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
    fn_80029E70(0);
    fn_1_1A50();
    InitModeManager();
}

void StartLoop() {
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
        if (++gStartFrame < 0) {
            gStartFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void StartShutdown() {
    fn_80029E70(1);
    ShutdownModeManager();
    fn_1_1AB0();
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
    fn_1_1AB0();
    DeleteAllMenus();
    DeleteUserFrames();
}
