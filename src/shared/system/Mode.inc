// Base class of the top-level game modes. Shared by all four RELs; each
// src/<module>/Mode.cpp includes this file with MODULE_<NAME> defined.
#include "game/Mode.h"
#include "game/ModeState.h"

// Two-slot allocator in ModeManager.cpp.
void* AllocModeBuffer(u32 size);
void FreeModeBuffer(void* p);

Mode::Mode(int id) {
    mId = id;
    mOwner = this;
    mState = NULL;
}

// The virtual call to mState->Exit() makes mwcc instantiate the (empty)
// TState2<Mode>::Exit here, so its kept copy sits right after ~Mode. start.rel
// never references it from a vtable, so the linker strips it there.
Mode::~Mode() {
    if (mState != NULL) {
        mState->Exit();
    }
    mState = NULL;
}

void* Mode::operator new(u32 size) {
    return AllocModeBuffer(size);
}

void Mode::operator delete(void* p) {
    FreeModeBuffer(p);
}
