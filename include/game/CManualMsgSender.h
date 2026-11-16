#ifndef GAME_CMANUALMSGSENDER_H
#define GAME_CMANUALMSGSENDER_H

#include "game/ManualMsgSender.h"

// Client-side ManualMsgSender (message IDs 0x100-0x102).
class CManualMsgSender : public ManualMsgSender {
public:
    ~CManualMsgSender();
    CManualMsgSender();
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};

#endif
