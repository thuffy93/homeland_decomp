// Base class of the top-level game modes. Shared by all four RELs; each
// src/<module>/Mode.cpp includes this file with MODULE_<NAME> defined.
#include "game/Mode.h"
#include "game/ModeState.h"

// Module-local heap allocator and deallocator (not yet decompiled).
#if defined(MODULE_START)
#define MODE_ALLOC fn_1_900
#define MODE_FREE fn_1_960
#elif defined(MODULE_ALONE)
#define MODE_ALLOC fn_2_AAC
#define MODE_FREE fn_2_B0C
#elif defined(MODULE_CLIENT)
#define MODE_ALLOC fn_3_AAC
#define MODE_FREE fn_3_B0C
#elif defined(MODULE_SERVER)
#define MODE_ALLOC fn_4_6A4
#define MODE_FREE fn_4_704
#endif

extern "C" {
void* MODE_ALLOC(u32 size);
void MODE_FREE(void* p);
}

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
    return MODE_ALLOC(size);
}

void Mode::operator delete(void* p) {
    MODE_FREE(p);
}
