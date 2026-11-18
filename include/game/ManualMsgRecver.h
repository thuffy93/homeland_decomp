#ifndef GAME_MANUALMSGRECVER_H
#define GAME_MANUALMSGRECVER_H

#include "types.h"

// Read cursor for a reassembled message (main.dol).
class MemReader {
public:
    MemReader(void* buf, int size) { Init(buf, size); }
    void Init(void* buf, int size);

    /* 0x00 */ u8* mBase;
    /* 0x04 */ u8* mCursor;
    /* 0x08 */ int mSize;
    /* 0x0C */ // vtable
    virtual ~MemReader();
};

// Reassembles a large message (see ManualMsgSender) in a 4 KiB buffer and
// reads its fields through the transport virtuals. Data is declared before the
// virtuals, so the vptr lands at 0x1014.
class ManualMsgRecver {
public:
    /* 0x0000 */ u8 mBuffer[0x1000];
    /* 0x1000 */ MemReader mReader;
    /* 0x1010 */ u16 mLargeId; // real ID of the message being reassembled
    /* 0x1014 */ // vtable

    ManualMsgRecver();
    void ReadSmall();   // a message small enough to arrive whole
    void BeginLarge();  // head: remember the real ID
    void ReadChunk();   // chunk: append to the buffer
    u16 GetLargeId() { return mLargeId; }

    virtual void ReadU16(u16* out) = 0;
    virtual void ReadU32(u32* out) = 0;
    virtual void ReadData(u8* out, u32 size) = 0;
};

#endif
