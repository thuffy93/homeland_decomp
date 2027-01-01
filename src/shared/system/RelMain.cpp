// The REL's prolog and epilog (every REL: start, alone, client, server): runs the static
// constructors, then the module's main; the epilog runs the destructors.
#include "types.h"
#include "game/common.h"

typedef void (*VoidFunc)();

extern "C" {
extern VoidFunc _ctors[];
extern VoidFunc _dtors[];
}

#if defined(MODULE_ALONE)
void AloneMain();
#define MODULE_MAIN AloneMain
#elif defined(MODULE_SERVER)
void ServerMain();
#define MODULE_MAIN ServerMain
#elif defined(MODULE_START)
void StartMain();
#define MODULE_MAIN StartMain
#else
void ClientMain();
#define MODULE_MAIN ClientMain
#endif

extern "C" void _prolog() {
    for (VoidFunc* ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
    MODULE_MAIN();
}

extern "C" void _epilog() {
    for (VoidFunc* dtor = _dtors; *dtor; dtor++) {
        (*dtor)();
    }
}

extern "C" void _unresolved() {
    while (true) {
    }
}
