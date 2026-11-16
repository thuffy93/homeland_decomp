// Reads the current incoming client message. Shared by alone and
// client; each src/<module>/CManualMsgRecver.cpp includes this file.
#include "game/CManualMsgRecver.h"

#include "game/NetMessage.h"

extern "C" {
#if defined(MODULE_ALONE)
extern NetMessage* lbl_2_bss_47CCC; // CSocketPS.cpp
#define gCurrentMsg lbl_2_bss_47CCC
#elif defined(MODULE_CLIENT)
extern NetMessage* lbl_3_bss_58044; // CSocketPS.cpp
#define gCurrentMsg lbl_3_bss_58044
#endif
}


void CManualMsgRecver::ReadU16(u16* out) {
    gCurrentMsg->ReadU16(out);
}

void CManualMsgRecver::ReadU32(u32* out) {
    gCurrentMsg->ReadU32(out);
}

void CManualMsgRecver::ReadData(u8* data, u32 size) {
    u8* p;
    u32 n;
    n = size;
    p = data;
    while (n--) {
        gCurrentMsg->ReadU8(p);
        p++;
    }
}
