#ifndef GAME_MANUALMSGRECVER_H
#define GAME_MANUALMSGRECVER_H

#include "types.h"

// Receives a message stream (interface; RTTI shows no data or base).
class ManualMsgRecver {
public:
    virtual void Begin(u32 arg) = 0;
    virtual void End(u32 arg) = 0;
    virtual void Receive(u8* data, u32 size) = 0;
};

#endif
