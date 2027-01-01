#ifndef GAME_NETCONNECTTASK_H
#define GAME_NETCONNECTTASK_H

#include "types.h"
#if defined(MODULE_CLIENT) || defined(MODULE_SERVER)
#include "game/MsConnect.h"
#endif

// Runs the network connect sequence and reports the outcome through a callback
// (no RTTI, so the name is a placeholder; in alone it has its own TU, in
// client and server it sits in ManualMsgSender.cpp: src/shared/net/NetConnectTask.cpp).
class NetConnectTask {
public:
    typedef void (*Callback)(void* ctx, bool ok);

    NetConnectTask();
    void Start(void* ctx, Callback callback, int, int);
    void Update();

#if defined(MODULE_CLIENT) || defined(MODULE_SERVER)
    /* 0x00 */ int mState;
    /* 0x04 */ void* mCtx;
    /* 0x08 */ Callback mCallback;
    /* 0x0C */ int mHostLink;
    /* 0x10 */ u8 mLookUpOnly; // look up only (no log-on)
    /* 0x14 */ u32 mPassword[6]; // the password entry (client PasswordEntry)
    /* 0x2C */ s8 mRetry;          // the password was entered: retry it on error 15
    /* 0x30 */ MsConnect mConnect;
#else
    // alone (src/alone/NetConnectTask.cpp): a local look-up only.
    /* 0x00 */ int mState;
    /* 0x04 */ void* mCtx;
    /* 0x08 */ Callback mCallback;
    /* 0x0C */ int mHostLink; // 0: the local link, else the other look-up
    /* 0x10 */ u8 mLookUpOnly;
#endif
};

#endif
