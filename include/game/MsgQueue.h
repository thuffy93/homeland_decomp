#ifndef GAME_MSGQUEUE_H
#define GAME_MSGQUEUE_H

#include "types.h"
#include "game/ManualMsgSender.h"
#include "game/ManualMsgRecver.h"

// A queue of local messages in one buffer (alone; MsgQueue.cpp, its
// destructor in MsgQueueDestructor.cpp): each message is written with a length
// word in front and a zero word after (the end); reading takes them in
// order and an empty one resets the buffer. Placeholder names.
class MsgQueue {
public:
    MsgQueue(void* buf, u32 size, int owner);
    ~MsgQueue();
    void Reset();
    MsgWriter* BeginWrite();
    u32 EndWrite();
    u8 BeginRead(MemReader** out, u32* size);
    void EndRead();

    /* 0x00 */ int mOwner;
    /* 0x04 */ void* mBuf;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ MsgWriter mWriter;
    /* 0x18 */ MemReader mReader;
    /* 0x28 */ u8 mWriting;
    /* 0x2C */ int mStart; // the message being written
    /* 0x30 */ u8 mReading;
    /* 0x34 */ int mEnd;   // the end of the message being read
};

#endif
