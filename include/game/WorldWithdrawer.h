#ifndef GAME_WORLDWITHDRAWER_H
#define GAME_WORLDWITHDRAWER_H

#include "types.h"
#include "game/SSocketMS.h"

// Withdraws the host's world from the master server (server WorldWithdrawer;
// placeholder name), as WorldPublisher publishes it: opens a session
// without announcing, sends 0x2005 and reports to the callback (0 done,
// 1 failed).
class WorldWithdrawer {
public:
    WorldWithdrawer(SSocketMS* socket, ISocketMS* ms);
    void Withdraw(void* ctx, void (*cb)(void*, int), int arg);
    void Update();
    static void OnSessionReady(WorldWithdrawer* self, int result);
    static void OnWithdrawn(WorldWithdrawer* self, int result);
    static void OnDisconnected(WorldWithdrawer* self, int code, u8 flag);
    void OnDone();
    void OnFailed();

    /* 0x000 */ MsConnect mSession;
    /* 0x090 */ SSocketMS* mSocket;
    /* 0x094 */ int mState; // 0 idle, 1 opening, 2 withdrawing, 3 disconnected
    /* 0x098 */ void* mCtx;
    /* 0x09C */ void (*mCb)(void*, int);
    /* 0x0A0 */ int mArg; // the 0x2005 argument
};

#endif
