#ifndef GAME_MANUALMSGSENDER_H
#define GAME_MANUALMSGSENDER_H

#include "types.h"

// Write cursor over a caller-supplied buffer (main.dol).
class MsgWriter {
public:
    MsgWriter(void* buffer, u32 size);
    ~MsgWriter();
    void Finish();

    u8* Begin() { return mBegin; }
    u32 Size() { return mCur - mBegin; }
    void Reset() { mCur = mBegin; }

    /* 0x0 */ u8* mBegin;
    /* 0x4 */ u8* mCur;
    /* 0x8 */ u8* mEnd;
};

// Builds a message in a 4 KiB buffer, then sends it through the transport
// virtuals: in one message if it fits, otherwise as a header message, chunks
// of up to 0x1E8 bytes, and a terminator. Data is declared before the
// virtuals, so the vptr lands at 0x1014.
class ManualMsgSender {
public:
    /* 0x0000 */ u8 mBuffer[0x1000];
    /* 0x1000 */ MsgWriter mWriter;
    /* 0x100C */ u16 mMsgId;
    /* 0x100E */ u16 mHeadId;
    /* 0x1010 */ u16 mChunkId;
    /* 0x1012 */ u16 mTailId;
    /* 0x1014 */ // vtable

    ManualMsgSender(u16 headId, u16 chunkId, u16 tailId);
    MsgWriter* Begin(u16 msgId);
    void Send();

    virtual u8 BeginMsg(u16 id) = 0;
    virtual void EndMsg() = 0;
    virtual void WriteU16(u16 value) = 0;
    virtual void WriteU32(u32 value) = 0;
    virtual void WriteData(void* data, u32 size) = 0;
};

#endif
