// The client's main loop: start the mode manager, run frames until a mode
// change is requested, then shut down (into a scene, or back to the
// title). Names are placeholders.
#include "types.h"

extern "C" {
void fn_80029E70(int a);  // (main.dol)
void fn_80028B98();       // reads the pads (main.dol)
void fn_80009644();       // (main.dol)
void fn_8000A0E4();       // (main.dol)
void fn_80023D1C();       // (main.dol)
void fn_3_5CA5C();        // (unk_05CA5C)
void fn_3_5CB18();        // (unk_05CA5C)
void fn_3_5CC68();        // (unk_05CA5C)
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
    fn_80029E70(0);
    fn_3_5CA5C();
    InitModeManager();
}

void ClientLoop() {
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
        if (++gClientFrame < 0) {
            gClientFrame = 0;
        }
    } while (gNextMode == 0xFFFFFFFF);
}

void ClientShutdown() {
    fn_80029E70(1);
    ShutdownModeManager();
    fn_3_5CB18();
    fn_80009644();
    fn_8000A0E4();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
    EndFrame();
    OSYieldThread();
}

void ClientShutdownToScene() {
    fn_80023D1C();
    ShutdownModeManager();
    fn_3_5CC68();
    fn_80009644();
    fn_8000A0E4();
}
