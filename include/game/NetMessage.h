#ifndef GAME_NETMESSAGE_H
#define GAME_NETMESSAGE_H

#include "types.h"

// A network message: a byte buffer with a read/write cursor. Values are stored
// in native (big-endian) order. In client it is implemented in
// mpsClientCipherManager.cpp; in alone the same calls forward to main.dol's
// mpsStream on local loopback queues (unk_01A960.cpp). Placeholder name.
class NetMessage {
public:
    u8 WriteS8(s8 value);
    u8 WriteU8(u8 value);
    u8 WriteS16(s16 value);
    u8 WriteU16(u16 value);
    u8 WriteS32(s32 value);
    u8 WriteU32(u32 value);
    u8 WriteFloat(f32 value);
    u8 WriteData(void* data, u16 size);

    void ReadU8(u8* out);
    void ReadU16(u16* out);
    void ReadU32(u32* out);
};

// Session API of the message-passing ("mps") layer. Sessions are 1-based
// handles; mpsBeginSend returns the session's outgoing message buffer and
// mpsEndSend queues it for sending.
NetMessage* mpsBeginSend(u32 session);
u8 mpsEndSend(u32 session);

#endif
