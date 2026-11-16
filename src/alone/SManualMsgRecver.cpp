// alone: the server side runs locally, so fields are read straight from the
// incoming main.dol stream.
#include "game/ManualMsgRecver.h"

class mpsStream { // main.dol
public:
    void ReadU8(u8* out);
    void ReadU16(u16* out);
    void ReadU32(u32* out);
};

extern "C" {
extern mpsStream* lbl_2_bss_49C0C; // GameObject.cpp
}

class SManualMsgRecver : public ManualMsgRecver {
public:
    virtual void ReadU16(u16* out);
    virtual void ReadU32(u32* out);
    virtual void ReadData(u8* out, u32 size);
};

void SManualMsgRecver::ReadU16(u16* out) {
    lbl_2_bss_49C0C->ReadU16(out);
}

void SManualMsgRecver::ReadU32(u32* out) {
    lbl_2_bss_49C0C->ReadU32(out);
}

void SManualMsgRecver::ReadData(u8* data, u32 size) {
    u8* p;
    u32 n;
    n = size;
    p = data;
    while (n--) {
        lbl_2_bss_49C0C->ReadU8(p);
        p++;
    }
}
