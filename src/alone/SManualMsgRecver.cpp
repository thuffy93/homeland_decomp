// alone: the server side runs locally, so received bytes go straight to the
// main.dol cipher object.
#include "game/ManualMsgRecver.h"

class mpsCipher { // main.dol
public:
    void Feed(u8* p);
    void Begin(u32 arg);
    void End(u32 arg);
};

extern "C" {
extern mpsCipher* lbl_2_bss_49C0C; // GameObject.cpp
}

class SManualMsgRecver : public ManualMsgRecver {
public:
    virtual void Begin(u32 arg);
    virtual void End(u32 arg);
    virtual void Receive(u8* data, u32 size);
};

void SManualMsgRecver::Begin(u32 arg) {
    lbl_2_bss_49C0C->Begin(arg);
}

void SManualMsgRecver::End(u32 arg) {
    lbl_2_bss_49C0C->End(arg);
}

void SManualMsgRecver::Receive(u8* data, u32 size) {
    u8* p;
    u32 n;
    n = size;
    p = data;
    while (n--) {
        lbl_2_bss_49C0C->Feed(p);
        p++;
    }
}
