// Client-side ManualMsgSender: sends through the NetMsg API.
// Shared by alone and client; each src/<module>/CManualMsgSender.cpp includes
// this file.
#include "game/CManualMsgSender.h"
#include "game/NetMsg.h"

CManualMsgSender::~CManualMsgSender() {}

CManualMsgSender::CManualMsgSender() : ManualMsgSender(0x100, 0x101, 0x102) {}

u8 CManualMsgSender::BeginMsg(u16 id) {
    return NetMsgBegin(id);
}

void CManualMsgSender::EndMsg() {
    NetMsgEnd();
}

void CManualMsgSender::WriteU16(u16 value) {
    NetMsgWriteU16(value);
}

void CManualMsgSender::WriteU32(u32 value) {
    NetMsgWriteU32(value);
}

void CManualMsgSender::WriteData(void* data, u32 size) {
    NetMsgWriteData(data, size);
}
