// The local message queue (alone; see game/MsgQueue.h).
// NONMATCHING: draft.
#include "game/MsgQueue.h"
#include "game/main/mpsStream.h"
#include "game/common.h"

extern "C" {
void* memset(void* dst, int c, u32 n);
void fn_800186B4(MemReader* reader); // hangs past the end
}

#define HANG() while (true) {}

MsgQueue::MsgQueue(void* buf, u32 size, int owner) : mWriter(buf, size), mReader(buf, size) {
    mBuf = buf;
    mSize = size;
    mOwner = owner;
    Reset();
}

void MsgQueue::Reset() {
    memset(mBuf, 0xFF, mSize);
    *(u32*)mBuf = 0;
    mWriting = 0;
    mStart = 0;
    mReading = 0;
    mEnd = 0;
    mWriter.mCur = mWriter.mBegin;
    mReader.mCursor = mReader.mBase;
}

MsgWriter* MsgQueue::BeginWrite() {
    if (mWriting) {
        HANG();
    }
    mWriting = 1;
    mStart = mWriter.mCur - mWriter.mBegin;
    ((mpsStream*)&mWriter)->WriteU32(0);
    return &mWriter;
}

u32 MsgQueue::EndWrite() {
    if (!mWriting) {
        HANG();
    }
    mWriting = 0;
    u32 len = (mWriter.mCur - mWriter.mBegin) - (mStart + 4);
    if (len) {
        mWriter.mCur = mWriter.mBegin + mStart;
        ((mpsStream*)&mWriter)->WriteU32(len);
        mWriter.mCur += len;
        ((mpsStream*)&mWriter)->WriteU32(0);
        mWriter.mCur -= 4;
    } else {
        mWriter.mCur = mWriter.mBegin + mStart;
    }
    return len;
}

u8 MsgQueue::BeginRead(MemReader** out, u32* size) {
    if (mReading) {
        HANG();
    }
    fn_800186B4(&mReader);
    ((mpsStream*)&mReader)->ReadU32(size);
    if (*size == 0) {
        Reset();
        *out = 0;
        return 0;
    }
    mEnd = *size + (mReader.mCursor - mReader.mBase);
    *out = &mReader;
    mReading = 1;
    return 1;
}

void MsgQueue::EndRead() {
    if (!mReading) {
        HANG();
    }
    mReading = 0;
    mReader.mCursor = mReader.mBase + mEnd;
}
