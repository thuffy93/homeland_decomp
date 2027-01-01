// The large-message sender (alone ManualMsgSender.cpp; client LargeMsgSender,
// server LargeMsgSender).
#include "game/ManualMsgSender.h"

#define MAX_MSG_SIZE 0x1EC
#define MAX_CHUNK (MAX_MSG_SIZE - 4)

ManualMsgSender::ManualMsgSender(u16 headId, u16 chunkId, u16 tailId) : mWriter(mBuffer, sizeof(mBuffer)) {
    mHeadId = headId;
    mChunkId = chunkId;
    mTailId = tailId;
    mMsgId = 0xFFFF;
    mWriter.Reset();
}

MsgWriter* ManualMsgSender::Begin(u16 msgId) {
    mMsgId = msgId;
    mWriter.Reset();
    return &mWriter;
}

void ManualMsgSender::Send() {
    mWriter.Finish();
    if (mWriter.Size() == 0) {
        return;
    }
    u8* data = mWriter.Begin();
    u32 size = mWriter.Size();
    if (size + 4 <= MAX_MSG_SIZE) {
        if (BeginMsg(mMsgId)) {
            WriteU32(mWriter.Size());
            WriteData(mWriter.Begin(), mWriter.Size());
            EndMsg();
        }
        return;
    }
    if (!BeginMsg(mHeadId)) {
        return;
    }
    const u16 id = mMsgId;
    WriteU16(id);
    EndMsg();
    while (size != 0) {
        u32 chunk = size + 4 < MAX_MSG_SIZE ? size : MAX_CHUNK;
        if (!BeginMsg(mChunkId)) {
            return;
        }
        WriteU32(chunk);
        WriteData(data, chunk);
        EndMsg();
        data += chunk;
        size -= chunk;
    }
    if (BeginMsg(mTailId)) {
        EndMsg();
    }
}
