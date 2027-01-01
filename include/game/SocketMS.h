#ifndef GAME_SOCKETMS_H
#define GAME_SOCKETMS_H

#include "types.h"

// Master-server requests (docs/game/network.md). Each stores its reply callback,
// sends the message and marks it pending until the reply arrives.
typedef void (*MsResultCallback)(void* ctx, int result);
typedef void (*MsReplyCallback)(void* ctx, void* reply);

struct MsCallback {
    void* ctx;
    MsReplyCallback fn;
};
struct MsResultCb {
    void* ctx;
    MsResultCallback fn;
};

// Replies passed to the request callbacks.
struct MsLoginReplyData { // 0x2000
    int result;
    s32 account;
    u8 key[16];
    s8 reportInterval;
    int status; // 1/3: show text1/text2 as an announcement
    char text1[0x101];
    char text2[0x101];
};
struct MsMatchReplyData { // 0x2009: the matching server
    int result;
    u32 ip;
    u16 port;
};
struct MsJoinReplyData { // 0x2006: the world host
    int result;
    u32 ip;
    u32 altIp;
};
struct Ms2012ReplyData {
    int result;
    int b;
    s32 c;
    int d;
    int e;
};

// Master-server request interface (implemented by CSocketMS).
class ISocketMS {
public:
    /* 0x00 */ u16 mPendingId; // request awaiting a reply, 0xFFFF if none
    /* 0x08 */ s64 mSentTime;  // OSGetTime() when it was sent
    /* 0x10 */ // vtable

    virtual void Login(void* ctx, MsReplyCallback cb, s32 account, void* key, u8 sendAuth) = 0; // 0x2000
    virtual void GetMatchingServer(void* ctx, MsReplyCallback cb) = 0;                           // 0x2009
    virtual void JoinWorld(void* ctx, MsReplyCallback cb, s32 world, u16 token) = 0;            // 0x2006
    virtual void Request2007(void* ctx, MsResultCallback cb, s32 a, s32 b, u16 c) = 0;
    virtual void Request2005(void* ctx, MsResultCallback cb, int a) = 0;
    virtual void Request2011(s32 a, int b, s32 c, int d, int e) = 0;
    virtual void Request2012(void* ctx, MsReplyCallback cb) = 0;
    virtual u8 Unk24() = 0; // server: 0x2010 received; client: always 0
};

#endif
