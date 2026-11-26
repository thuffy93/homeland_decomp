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
    u8 WriteString(const char* str);

    // Each read copies one value at the cursor and returns its argument.
    f32* ReadF32(f32* out);
    u8* ReadU8(u8* out);
    u16* ReadU16(u16* out);
    u32* ReadU32(u32* out);
    s8* ReadS8(s8* out);
    s16* ReadS16(s16* out);
    s32* ReadS32(s32* out);
    u8 ReadString(char* out); // up to the NUL or the end of the message
    u8 ReadData(void* out, u16 size);

    // (client; alone's methods use its link streams instead)
    /* 0x0 */ u8* mBegin;
    /* 0x4 */ u8* mCur;
    /* 0x8 */ u16 mSize;
};

// Session API of the message-passing ("mps") layer. Sessions are 1-based
// handles; mpsBeginSend returns the session's outgoing message buffer and
// mpsEndSend queues it for sending.
NetMessage* mpsBeginSend(u32 session);
u8 mpsEndSend(u32 session);

// Library-level messages (mtStreamOutputBuffer.cpp). 0x7000 carries two
// length-prefixed blobs and is sent before some master-server requests; 0x40
// is a ping that the client answers. Placeholder names.
struct MpsAuth {
    u16 len1;
    void* data1;
    u16 len2;
    void* data2;
};
struct MpsPing {
    u16 value;
};
u8 mpsSendAuth(u32 session, MpsAuth* auth);
u8 mpsReadPing(NetMessage* msg, MpsPing* out);
u8 mpsSendPing(u32 session, MpsPing ping);

#endif
