// alone: server-side ManualMsgSender writing straight into the main.dol
// stream object owned by HostMsg0A3084.cpp.
#include "game/ManualMsgSender.h"

class mpsStream { // main.dol
public:
    void WriteS16(s16 value);
    void WriteU32(u32 value);
    void WriteData(void* data, u32 size);
};

extern "C" {
extern mpsStream* lbl_2_bss_4ACB8; // HostMsg0A3084.cpp
u8 BeginHostMessage(u16 id);             // HostMsg0A3084.cpp
void EndHostMessage(void);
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
    lbl_2_bss_4ACB8->WriteS16(value);
}

void SManualMsgSender::WriteU32(u32 value) {
    lbl_2_bss_4ACB8->WriteU32(value);
}

void SManualMsgSender::WriteData(void* data, u32 size) {
    lbl_2_bss_4ACB8->WriteData(data, size);
}
