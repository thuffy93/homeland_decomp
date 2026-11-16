// server: fields are read from the incoming server stream through its
// interface.
#include "game/ManualMsgRecver.h"

class IServerStream {
public:
    virtual ~IServerStream();
    virtual void ReadU8(u8* out);
    virtual void ReadU16(u16* out);
    virtual void ReadU32(u32* out);
};

extern "C" {
extern IServerStream* lbl_4_bss_54784; // SNetStartupTask.cpp
}

class SManualMsgRecver : public ManualMsgRecver {
public:
    virtual void ReadU16(u16* out);
    virtual void ReadU32(u32* out);
    virtual void ReadData(u8* out, u32 size);
};

void SManualMsgRecver::ReadU16(u16* out) {
    lbl_4_bss_54784->ReadU16(out);
}

void SManualMsgRecver::ReadU32(u32* out) {
    lbl_4_bss_54784->ReadU32(out);
}

void SManualMsgRecver::ReadData(u8* data, u32 size) {
    u8* p;
    u32 n;
    n = size;
    p = data;
    while (n--) {
        lbl_4_bss_54784->ReadU8(p);
        p++;
    }
}
