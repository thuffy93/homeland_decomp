// Feeds received bytes to the client cipher manager. Shared by alone and
// client; each src/<module>/CManualMsgRecver.cpp includes this file.
#include "game/ManualMsgRecver.h"

class mpsClientCipherManager {
public:
    void Feed(u8* p);
    void Begin(u32 arg);
    void End(u32 arg);
};

extern "C" {
#if defined(MODULE_ALONE)
extern mpsClientCipherManager* lbl_2_bss_47CCC; // CSocketPS.cpp
#define gCipherManager lbl_2_bss_47CCC
#elif defined(MODULE_CLIENT)
extern mpsClientCipherManager* lbl_3_bss_58044; // CSocketPS.cpp
#define gCipherManager lbl_3_bss_58044
#endif
}

class CManualMsgRecver : public ManualMsgRecver {
public:
    virtual void Begin(u32 arg);
    virtual void End(u32 arg);
    virtual void Receive(u8* data, u32 size);
};

void CManualMsgRecver::Begin(u32 arg) {
    gCipherManager->Begin(arg);
}

void CManualMsgRecver::End(u32 arg) {
    gCipherManager->End(arg);
}

void CManualMsgRecver::Receive(u8* data, u32 size) {
    u8* p;
    u32 n;
    n = size;
    p = data;
    while (n--) {
        gCipherManager->Feed(p);
        p++;
    }
}
