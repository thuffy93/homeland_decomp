#ifndef GAME_MANUALMSGRECVER_H
#define GAME_MANUALMSGRECVER_H

#include "types.h"

// Read cursor for a reassembled message (main.dol).
class MsgReader {
public:
    ~MsgReader();

    u8 unk0[0x14];
};

// Reassembles a large message (see ManualMsgSender) in a 4 KiB buffer and
// reads its fields through the transport virtuals. Data is declared before the
// virtuals, so the vptr lands at 0x1014.
class ManualMsgRecver {
public:
    /* 0x0000 */ u8 mBuffer[0x1000];
    /* 0x1000 */ MsgReader mReader;
    /* 0x1014 */ // vtable

    virtual void ReadU16(u16* out) = 0;
    virtual void ReadU32(u32* out) = 0;
    virtual void ReadData(u8* out, u32 size) = 0;
};

#endif
