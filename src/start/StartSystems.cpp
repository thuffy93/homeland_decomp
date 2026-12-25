// start.rel's set-up and tear-down (the same shape as the client's
// GameModeSystems.cpp): the model heap, the title texture, the task managers and
// the BGM. Names are placeholders.
#include "types.h"
#include "game/TaskManager.h"

extern "C" {
void InitRenderer(u32 size, int count); // the model heap (main.dol)
void ShutdownRenderer();
void LoadTexture2D(int slot, int id, int a); // loads a texture (main.dol)
void FreeTexture2D(int slot);                // frees it
extern u8 gDiscWaitAllowed;
}
void BGMInit();
void BGMStop();

extern "C" void InitStartSystems() {
    InitRenderer(0xC00000, 10000);
    LoadTexture2D(0xE, 0x3B53, 2);
    gTaskProcessManager.Setup();
    gTaskDrawManager.Setup();
    BGMInit();
    gDiscWaitAllowed = 0;
}

extern "C" void ShutdownStartSystems() {
    BGMStop();
    gDiscWaitAllowed = 1;
    FreeTexture2D(0xE);
    ShutdownRenderer();
}
