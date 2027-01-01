// A message double buffer helper (alone DoubleBuffer, server DoubleBuffer):
// two 0x44-byte buffers, and a pointer to the one in use; returns the
// other one.
// Names are placeholders.
#include "game/StateCC.h"

struct DoubleBuffer {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8* mCurrent;
    /* 0x1C */ u8 unk1C[4];
    /* 0x20 */ u8 mBufA[0x44];
    /* 0x64 */ u8 mBufB[0x44];
};

u8* OtherBuffer(u32 size, DoubleBuffer* db) {
    if (size > 0x44) {
        HANG();
    }
    if (db->mCurrent != db->mBufA) {
        return db->mBufA;
    }
    return db->mBufB;
}
