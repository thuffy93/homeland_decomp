// server: received bytes go to the server cipher through its interface.
#include "game/ManualMsgRecver.h"

class IServerCipher {
public:
    virtual ~IServerCipher();
    virtual void Feed(u8* p);
    virtual void Begin(u32 arg);
    virtual void End(u32 arg);
};

extern "C" {
extern IServerCipher* lbl_4_bss_54784; // SNetStartupTask.cpp
}

class SManualMsgRecver : public ManualMsgRecver {
public:
    virtual void Begin(u32 arg);
    virtual void End(u32 arg);
    virtual void Receive(u8* data, u32 size);
};

void SManualMsgRecver::Begin(u32 arg) {
    lbl_4_bss_54784->Begin(arg);
}

void SManualMsgRecver::End(u32 arg) {
    lbl_4_bss_54784->End(arg);
}

void SManualMsgRecver::Receive(u8* data, u32 size) {
    u8* p;
    u32 n;
    n = size;
    p = data;
    while (n--) {
        lbl_4_bss_54784->Feed(p);
        p++;
    }
}
