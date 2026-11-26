// The large-message sender (alone ManualMsgSender.cpp; client unk_003610,
// server unk_003558).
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

// NONMATCHING (~96%): the begin/size temporaries land in r4/r3 instead of
// r3/r4, and one vtable load is scheduled differently.
void ManualMsgSender::Send() {
    u32 len;
    u32 chunk;
    u8* data;
    u32 size;
    mWriter.Finish();
    data = mWriter.Begin();
    len = mWriter.Size();
    if (len == 0) {
        return;
    }
    size = len;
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
    WriteU16(mMsgId);
    EndMsg();
    while (size != 0) {
        chunk = MAX_CHUNK;
        if (size + 4 < MAX_MSG_SIZE) {
            chunk = size;
        }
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
