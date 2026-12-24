// The client's listener for the server's pings (mpsPing.cpp): the port is set
// first, and the listener opened later. Placeholder names.
#include "types.h"
#include "game/mtStream.h"

typedef mpsPingManager MpsListener;

static u8 sPortSet;
static u16 sPortValue;
static MpsListener* sListener;

extern "C" void fn_3_A1B8C(int port) {
    MpsHeapReserve(0x30);
    mpsPingManager::Reserve(port);
    sPortValue = port;
    sPortSet = 1;
}

extern "C" u8 fn_3_A1B04() {
    if (!sPortSet) {
        return 0;
    }
    MpsListener* l = new mpsPingManager;
    sListener = l;
    if (!l) {
        return 0;
    }
    return l->Create(sPortValue) != 0;
}

extern "C" void fn_3_A1AA0() {
    if (sListener) {
        delete sListener;
        sListener = 0;
    }
    sPortValue = 0;
    sPortSet = 0;
}
