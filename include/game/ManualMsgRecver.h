#ifndef GAME_MANUALMSGRECVER_H
#define GAME_MANUALMSGRECVER_H

#include "types.h"

// Reads fields of the current incoming message (interface; RTTI shows no data
// or base). Used by the large-message reassembly.
class ManualMsgRecver {
public:
    virtual void ReadU16(u16* out) = 0;
    virtual void ReadU32(u32* out) = 0;
    virtual void ReadData(u8* out, u32 size) = 0;
};

#endif
