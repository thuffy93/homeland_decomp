#ifndef GAME_NETCONNECTTASK_H
#define GAME_NETCONNECTTASK_H

#include "types.h"

// Runs the network connect sequence and reports the outcome through a callback
// (no RTTI, so the name is a placeholder; in alone it has its own TU, in
// client it sits in ManualMsgSender.cpp; not yet decompiled).
class NetConnectTask {
public:
    typedef void (*Callback)(void* ctx, bool ok);

    NetConnectTask();
    void Start(void* ctx, Callback callback, int, int);
    void Update();

#if defined(MODULE_CLIENT)
    u8 unk0[0xC0];
#else
    u8 unk0[0x14];
#endif
};

#endif
