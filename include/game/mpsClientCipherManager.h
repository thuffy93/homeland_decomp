#ifndef GAME_MPSCLIENTCIPHERMANAGER_H
#define GAME_MPSCLIENTCIPHERMANAGER_H

#include "types.h"

// Client end of the message-passing ("mps") layer: builds outgoing messages
// and feeds received bytes through the cipher (mpsClientCipherManager.cpp;
// not yet decompiled).
class mpsClientCipherManager {
public:
    mpsClientCipherManager* BeginSend();
    u8 EndSend();
    u8 WriteS8(s8 value);
    u8 WriteU8(u8 value);
    u8 WriteS16(s16 value);
    u8 WriteU16(u16 value);
    u8 WriteS32(s32 value);
    u8 WriteU32(u32 value);
    u8 WriteFloat(f32 value);
    u8 WriteData(void* data, u16 size);

    void Feed(u8* p);
    void Begin(u32 arg);
    void End(u32 arg);
};

#endif
