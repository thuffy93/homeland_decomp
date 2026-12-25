#ifndef GAME_HOSTMSG_H
#define GAME_HOSTMSG_H

#include "types.h"

// The host's outgoing message stream (alone HostMsg0A3084.cpp: main.dol's
// mpsStream; server HostMsg0A3084.cpp: a stream object with virtual writers).
// src/alone and src/server SManualMsgSender.cpp declare these by their
// address names, so the shared sources map to those names here.
#ifdef MODULE_SERVER
class HostStream {
public:
    virtual void Unk08();
    virtual void WriteU8(u8 value);
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteFloat(f32 value);
    virtual void Unk1C();
    virtual void WriteS8(s8 value);
    virtual void WriteS16(s16 value);
    virtual void WriteSize(u32 value); // slot 0x28
};
// Writes a block (SSocketMS.h's mtWriteData; C linkage, by address name).
#ifndef fn_4_EFD3C
#define fn_4_EFD3C Write__20mtStreamOutputBufferFPCviii // mtStreamOutputBuffer::Write(data, size, offset, whence), by its symbol name
#endif
#define HostStreamWriteData fn_4_EFD3C
#define gHostStream lbl_4_bss_55854
#define BeginHostMsg BeginHostMessage
#define EndHostMsg EndHostMessage
#else
#include "game/main/mpsStream.h"
typedef mpsStream HostStream;
#define gHostStream lbl_2_bss_4ACB8
#define BeginHostMsg BeginHostMessage
#define EndHostMsg EndHostMessage
#endif

extern "C" {
#ifdef MODULE_SERVER
int HostStreamWriteData(HostStream* stream, const void* data, int size, int a, int b);
#endif
extern HostStream* gHostStream;
u8 BeginHostMsg(u16 id); // nonzero when the message can be written
void EndHostMsg(void);
}

inline void HostWriteU16(u16 value) {
#ifdef MODULE_SERVER
    gHostStream->WriteU16(value);
#else
    gHostStream->WriteS16(value);
#endif
}

inline void HostWriteS16(s16 value) {
    gHostStream->WriteS16(value);
}

inline void HostWriteSize(u32 value) {
#ifdef MODULE_SERVER
    gHostStream->WriteSize(value);
#else
    gHostStream->WriteU32(value);
#endif
}

inline void HostWriteData(void* data, int size) {
#ifdef MODULE_SERVER
    HostStreamWriteData(gHostStream, data, size, 0, 2);
#else
    gHostStream->WriteData(data, size);
#endif
}

inline void HostWriteS8(s8 value) {
    gHostStream->WriteS8(value);
}

inline void HostWriteFloat(f32 value) {
    gHostStream->WriteFloat(value);
}

inline void HostWriteU32(u32 value) {
    gHostStream->WriteU32(value);
}

inline void HostWriteU8(u8 value) {
    gHostStream->WriteU8(value);
}

#endif
