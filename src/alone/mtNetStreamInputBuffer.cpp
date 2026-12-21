// The local link's message (alone; game/LocalLink.h): an id and up to
// 0x300 bytes, with a write stream and a read stream over them.
// Placeholder names.
#include "game/LocalLink.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

extern "C" void* memcpy(void* dst, const void* src, u32 n);

LocalMessage::LocalMessage() : mOut(mData, -1), mIn(mData, -1) {
    mSize = 0;
}

LocalMessage::LocalMessage(MemReader* reader, u32 size) : mOut(mData, -1), mIn(mData, -1) {
    ((mpsStream*)reader)->ReadU16(&mId);
    mClient = 0;
    mSize = size - 2;
    memcpy(mData, reader->mCursor, mSize);
}

// The message's read stream (alone GameObject.cpp), from the start.
extern "C" mpsStream* LocalMessageReader(LocalMessage* msg) {
    msg->mOut.mWriter.mCur = msg->mOut.mWriter.mBegin;
    return (mpsStream*)&msg->mIn;
}

extern "C" mpsStream* LocalMessageWriter(LocalMessage* msg) {
    msg->mIn.mCursor = msg->mIn.mBase;
    return (mpsStream*)&msg->mOut;
}

// The size of what was written.
extern "C" void FinishLocalMessage(LocalMessage* msg) {
    msg->mSize = msg->mOut.mWriter.mCur - msg->mOut.mWriter.mBegin;
}

extern "C" void RewindLocalMessage(LocalMessage* msg) {
    msg->mIn.mCursor = msg->mIn.mBase;
    msg->mOut.mWriter.mCur = msg->mOut.mWriter.mBegin;
}
