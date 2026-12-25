// server: ManualMsgSender writing into the server stream object owned by
// HostMsg0A3084.cpp.
#include "game/ManualMsgSender.h"

class ServerStream {
public:
    virtual void Unk08();
    virtual void Unk0C();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
};

extern "C" {
extern ServerStream* lbl_4_bss_55854; // HostMsg0A3084.cpp
u8 BeginHostMessage(u16 id);                // HostMsg0A3084.cpp
void EndHostMessage(void);
#ifndef fn_4_EFD3C
#define fn_4_EFD3C Write__20mtStreamOutputBufferFPCviii // mtStreamOutputBuffer::Write(data, size, offset, whence), by its symbol name
#endif
void fn_4_EFD3C(ServerStream* stream, void* data, u32 size, int, int);
}

class SManualMsgSender : public ManualMsgSender {
public:
    ~SManualMsgSender();
    SManualMsgSender();
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};

SManualMsgSender::~SManualMsgSender() {}

SManualMsgSender::SManualMsgSender() : ManualMsgSender(0x16B, 0x16C, 0x16D) {}

u8 SManualMsgSender::BeginMsg(u16 id) {
    return BeginHostMessage(id);
}

void SManualMsgSender::EndMsg() {
    EndHostMessage();
}

void SManualMsgSender::WriteU16(u16 value) {
    lbl_4_bss_55854->WriteU16(value);
}

void SManualMsgSender::WriteU32(u32 value) {
    lbl_4_bss_55854->WriteU32(value);
}

void SManualMsgSender::WriteData(void* data, u32 size) {
    fn_4_EFD3C(lbl_4_bss_55854, data, size, 0, 2);
}
