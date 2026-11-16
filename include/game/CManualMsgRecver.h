#ifndef GAME_CMANUALMSGRECVER_H
#define GAME_CMANUALMSGRECVER_H

#include "game/ManualMsgRecver.h"

// Client-side ManualMsgRecver: reads from the current incoming NetMessage.
class CManualMsgRecver : public ManualMsgRecver {
public:
    virtual void ReadU16(u16* out);
    virtual void ReadU32(u32* out);
    virtual void ReadData(u8* out, u32 size);
};

#endif
