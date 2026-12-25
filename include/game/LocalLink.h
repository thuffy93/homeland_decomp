#ifndef GAME_LOCALLINK_H
#define GAME_LOCALLINK_H

// The local link (alone): the client and the host exchange LocalMessages
// through two MsgQueues instead of a socket (LocalLinkClient.cpp is the client
// end, LocalLink.cpp the host end, mtNetStreamInputBuffer.cpp the
// message, LocalLinkState.cpp the shared state). Placeholder names.
#include "types.h"
#include "game/MsgQueue.h"

class mpsStream;

// (Its MsgWriter is a member: the vtable is set before it is built.)
class mtNetStreamOutputBuffer {
public:
    /* 0x0 */ MsgWriter mWriter;
    /* 0xC */ // vtable (data members are declared first)

    mtNetStreamOutputBuffer(void* buf, u32 size) : mWriter(buf, size) {}
    virtual ~mtNetStreamOutputBuffer() {}
};

class mtNetStreamInputBuffer : public MemReader {
public:
    mtNetStreamInputBuffer(void* buf, int size) : MemReader(buf, size) {}
    virtual ~mtNetStreamInputBuffer() {}
};

// A message of the local link (alone GameObject.cpp's LocalMessage).
class LocalMessage {
public:
    LocalMessage();
    LocalMessage(MemReader* reader, u32 size); // reads one from a queue

    /* 0x000 */ u16 mId;
    /* 0x002 */ u16 mClient;
    /* 0x004 */ u8 unk4[4];
    /* 0x008 */ u8 mData[0x300];
    /* 0x308 */ u32 mSize;
    /* 0x30C */ mtNetStreamOutputBuffer mOut;
    /* 0x31C */ mtNetStreamInputBuffer mIn;
};

// Two countdowns, each with its start value (MsgQueueDestructor.cpp).
struct Countdowns {
    Countdowns() {
        Clear();
    }
    void Clear();
    void Set(s16 a, s16 b);
    void Tick();

    /* 0x0 */ s16 mStartA;
    /* 0x2 */ s16 mHostDelay;
    /* 0x4 */ s16 mStartB;
    /* 0x6 */ s16 mClientDelay;
};

extern "C" {
extern MsgQueue gLocalToHostQueue; // to the host (LocalLinkQueues.cpp)
extern MsgQueue gLocalToClientQueue; // to the client
extern int gLocalClientUp;      // the client is connected (LocalLinkState.cpp)
extern int gLocalSessionState;      // the link state: 1 opening, 2 open
extern int gLocalSessionKeepAlive;
extern Countdowns gLocalLinkCountdowns; // the host's receive interval
}

#endif
