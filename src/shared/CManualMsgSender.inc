// Client-side ManualMsgSender: sends through the client socket functions.
// Shared by alone and client; each src/<module>/CManualMsgSender.cpp includes
// this file.
#include "game/ManualMsgSender.h"

extern "C" {
#if defined(MODULE_ALONE)
u8 fn_2_9B438(u16 id); // SocketBase_2.cpp
void fn_2_9B4D0(void);
void fn_2_9B5A4(u16 value);
void fn_2_9B604(u32 value);
void fn_2_9B6DC(void* data, u32 size);
#define SocketBeginMsg fn_2_9B438
#define SocketEndMsg fn_2_9B4D0
#define SocketWriteU16 fn_2_9B5A4
#define SocketWriteU32 fn_2_9B604
#define SocketWriteData fn_2_9B6DC
#elif defined(MODULE_CLIENT)
u8 fn_3_7DCE8(u16 id); // SocketBase_2.cpp
void fn_3_7DD80(void);
void fn_3_7DE54(u16 value);
void fn_3_7DEB4(u32 value);
void fn_3_7DF8C(void* data, u32 size);
#define SocketBeginMsg fn_3_7DCE8
#define SocketEndMsg fn_3_7DD80
#define SocketWriteU16 fn_3_7DE54
#define SocketWriteU32 fn_3_7DEB4
#define SocketWriteData fn_3_7DF8C
#endif
}

class CManualMsgSender : public ManualMsgSender {
public:
    ~CManualMsgSender();
    CManualMsgSender();
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};

CManualMsgSender::~CManualMsgSender() {}

CManualMsgSender::CManualMsgSender() : ManualMsgSender(0x100, 0x101, 0x102) {}

u8 CManualMsgSender::BeginMsg(u16 id) {
    return SocketBeginMsg(id);
}

void CManualMsgSender::EndMsg() {
    SocketEndMsg();
}

void CManualMsgSender::WriteU16(u16 value) {
    SocketWriteU16(value);
}

void CManualMsgSender::WriteU32(u32 value) {
    SocketWriteU32(value);
}

void CManualMsgSender::WriteData(void* data, u32 size) {
    SocketWriteData(data, size);
}
