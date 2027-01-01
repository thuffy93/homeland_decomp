// ManualMsgRecver (client ManualMsgRecver, alone ManualMsgRecver, server
// ManualMsgRecver): reassembles a large message (see ManualMsgSender) in its
// buffer, reading through the transport's virtuals.
#include "types.h"
#include "game/ManualMsgRecver.h"
#include "game/common.h"

extern "C" void CheckMemReaderBounds(MemReader* reader); // hangs past the end

ManualMsgRecver::ManualMsgRecver() : mReader(mBuffer, 0x1000) {
    mLargeId = 0xFFFF;
    mReader.mCursor = mReader.mBase;
}

void ManualMsgRecver::ReadSmall() {
    u32 size;
    ReadU32(&size);
    ReadData(mBuffer, size);
    CheckMemReaderBounds(&mReader);
}

void ManualMsgRecver::BeginLarge() {
    mReader.mCursor = mReader.mBase;
    ReadU16(&mLargeId);
}

void ManualMsgRecver::ReadChunk() {
    u32 size;
    ReadU32(&size);
    ReadData(mReader.mCursor, size);
    mReader.mCursor += size;
    CheckMemReaderBounds(&mReader);
}
