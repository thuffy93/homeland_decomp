#ifndef GAME_MANUALMSGSENDER_H
#define GAME_MANUALMSGSENDER_H

#include "types.h"

// Sends a request and reports the outcome through a callback
// (ManualMsgSender.cpp; not yet decompiled).
class ManualMsgSender {
public:
    typedef void (*Callback)(void* ctx, bool ok);

    ManualMsgSender();
    void Start(void* ctx, Callback callback, int, int);
    void Update();

#if defined(MODULE_CLIENT)
    u8 unk0[0xC0];
#else
    u8 unk0[0x14];
#endif
};

#endif
