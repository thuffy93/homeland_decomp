#ifndef GAME_SCRIPTSTREAMV_H
#define GAME_SCRIPTSTREAMV_H

#include "types.h"

// The server's message stream as the script builtins see it: the host
// writes through mpsStream's virtual writers (alone calls mpsStream's
// WriteU8/WriteS16/... directly). Slot names follow the alone call each
// replaces; the stream pointer is SBD_4ACB8 (server lbl_4_bss_55854).
struct WStreamV {
    virtual void d8();
    virtual void U8(u8 v);    // 0x0C: WriteU8
    virtual void W16(u16 v);  // 0x10: WriteS16 of an unsigned id
    virtual void W32(u32 v);  // 0x14: WriteU32
    virtual void F32(f32 v);  // 0x18: WriteFloat
    virtual void d1C();
    virtual void S8(s8 v);    // 0x20: WriteS8
    virtual void S16(s16 v);  // 0x24: WriteS16
};

#define WSTREAM (*(WStreamV**)&SBD_4ACB8)

#endif
