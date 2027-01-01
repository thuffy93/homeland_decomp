// Mode that tears the game down and resets the console.
// Shared by all four RELs; each src/<module>/ModeReset.cpp includes this file
// with MODULE_<NAME> defined.
#include "game/ModeReset.h"
#include "game/TaskManager.h"

extern "C" {
void OSResetSystem(int reset, u32 resetCode, int forceMenu);
void FadeOutAllTunes(int);
void StopAllSounds(void);
void ShutdownSoundSystem(void);
void BlankVideo(void);
void StartSpecialFade(int);
void EndSpecialFade(void);
extern int gScreenLayers;
#if defined(MODULE_START)
void ShutdownMoviePlayer(void);
u8 IsMovieShutdownDone(void);
#elif defined(MODULE_CLIENT)
void ClientNetTerm(void); // CNetStartupTask.cpp
#elif defined(MODULE_SERVER)
void ServerNetShutdown(void); // SNetStartupTask.cpp
#endif
}

#if defined(MODULE_SERVER)
// Empty inline function from a shared header whose single kept copy lands at
// the start of this TU in server.rel (referenced by unrelated vtables).
extern "C" void Idle__22mpsCommunicationModuleFv(void) {}
#endif

ModeReset::ModeReset(bool hotReset) : Mode(9) {
    mHotReset = hotReset;
}

void ModeReset::Enter() {
    mStep = 1;
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupResetTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupResetTasks();
#if defined(MODULE_START)
    ShutdownMoviePlayer();
#endif
    FadeOutAllTunes(5);
    StopAllSounds();
}

void ModeReset::Exit() {
#if defined(MODULE_CLIENT)
    ClientNetTerm();
#elif defined(MODULE_SERVER)
    ServerNetShutdown();
#endif
    ShutdownSoundSystem();
    BlankVideo();
    if (mHotReset) {
        OSResetSystem(1, 0, 1);
    }
    OSResetSystem(0, 0, 0);
}

void ModeReset::Update() {
    switch (mStep) {
    case 1:
        if (gScreenLayers != 1 && gScreenLayers != 8) {
            StartSpecialFade(5);
        }
        mStep = 2;
    case 2:
        if (gScreenLayers == 8) {
            break;
        }
        EndSpecialFade();
#if defined(MODULE_START)
        if (IsMovieShutdownDone()) {
            mStep = 3;
        }
#else
        mStep = 3;
#endif
    case 3:
        Exit();
        break;
    }
    TaskManager* process = &gTaskProcessManager;
    process->Execute();
}

void ModeReset::Draw() {
    TaskManager* draw = &gTaskDrawManager;
    draw->Execute();
}
