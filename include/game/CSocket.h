#ifndef GAME_CSOCKET_H
#define GAME_CSOCKET_H

#include "game/SocketBase.h"
#include "game/CManualMsgRecver.h"
#include "game/NetMessage.h"

// Client socket over an mps session (CSocket.cpp).
class CSocket : public SocketBase {
public:
    CSocket(int configIndex, int errorCode);

    /* 0x018 */ int mState;
    /* 0x01C */ u32 mSession; // mps session handle, 0 if none
    /* 0x020 */ int mConfigIndex; // entry in the mps buffer/cipher configs
    /* 0x024 */ char mHost[0x100];
    /* 0x124 */ u16 mPort;
    /* 0x126 */ s8 mClosing;
    /* 0x127 */ u8 unk127[0x29];

    virtual void Update();
    virtual void Unk10();
    virtual u8 IsConnected();
    virtual void Connect(int a, int b, const char* host, int d);
    virtual void OnError(int code);
    virtual void SetDisconnectCallback(void* ctx, void* cb);
    virtual void ClearDisconnectCallback();
    virtual void Init(); // introduced here, slot 0x28
    virtual void Unk2C();
    virtual void Unk30();
    virtual void OnMessage(NetMessage* msg) = 0;
    virtual void Unk38();
    virtual void Unk3C();
};

// Connection to the world host (CSocketPS.cpp). Also reassembles large
// messages through its CManualMsgRecver member.
class CSocketPS : public CSocket {
public:
    CSocketPS();
    virtual void Update();
    virtual void OnError(int code);
    virtual void Init();
    virtual void Unk2C();
    virtual void Unk30();
    virtual void OnMessage(NetMessage* msg);
    virtual void Unk38();

    /* 0x0150 */ CManualMsgRecver mRecver;
    /* 0x1168 */ u8 unk1168[0x14];
    /* 0x117C */ u32 unk117C;
    /* 0x1180 */ u8 unk1180[0x30];
};

// Master-server requests (docs/NETWORK.md). Each stores its reply callback,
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
    virtual int Unk24() = 0;
};

// One Homeland in the master server's list (0x2003).
struct MsWorldEntry {
    /* 0x00 */ s32 id;
    /* 0x04 */ u32 ip;
    /* 0x08 */ char hostName[14];
    /* 0x16 */ u16 token;
    /* 0x18 */ s16 location;
    /* 0x1C */ s32 minutes; // since the adventure started; negative = until it starts
    /* 0x20 */ char password[17];
    /* 0x31 */ char comment[0x65];
    /* 0x96 */ s8 connected;
    /* 0x97 */ s8 registered;
    /* 0x98 */ s32 guidance;
    /* 0x9C */ bool repeat;
    /* 0x9E */ u16 latency;
};

// World-list reply as handed to the request's callback.
struct MsWorldList {
    /* 0x00 */ int result;
    /* 0x04 */ s8 count;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ MsWorldEntry worlds[50];
    /* 0x1F4C */ u16 latency; // ms from request to reply
    /* 0x1F50 */ int received;
    /* 0x1F58 */ s64 sentTime;
};

// Search filters of the "search for a Homeland" screen (0x2002).
struct MsWorldSearch {
    /* 0x00 */ int range;
    /* 0x04 */ int players;
    /* 0x08 */ int elapsed;
    /* 0x0C */ int password;
    /* 0x10 */ int priority;
    /* 0x14 */ int unk14;
    /* 0x18 */ s16 location;
    /* 0x1A */ char name[1];
};

// Connection to the master server (CSocketMS.cpp).
class CSocketMS : public CSocket, public ISocketMS {
public:
    CSocketMS();
    virtual void Update();
    virtual void OnError(int code);
    virtual void Init();
    virtual void OnMessage(NetMessage* msg);
    virtual void Unk38();
    virtual void Login(void* ctx, MsReplyCallback cb, s32 account, void* key, u8 sendAuth);
    virtual void GetMatchingServer(void* ctx, MsReplyCallback cb);
    virtual void JoinWorld(void* ctx, MsReplyCallback cb, s32 world, u16 token);
    virtual void Request2007(void* ctx, MsResultCallback cb, s32 a, s32 b, u16 c);
    virtual void Request2005(void* ctx, MsResultCallback cb, int a);
    virtual void Request2011(s32 a, int b, s32 c, int d, int e);
    virtual void Request2012(void* ctx, MsReplyCallback cb);
    virtual int Unk24();

    void ClearCallbacks();
    void SearchWorlds(void* ctx, MsReplyCallback cb, MsWorldSearch* search); // 0x2002
    void OnPing(NetMessage* msg);
    void OnLoginReply(NetMessage* msg);
    void OnMatchingServerReply(NetMessage* msg);
    void On2007Reply(NetMessage* msg);
    void On2005Reply(NetMessage* msg);
    void On2011Reply(NetMessage* msg);
    void On2012Reply(NetMessage* msg);
    void OnWorldListReply(NetMessage* msg);
    void OnWorldEntry(NetMessage* msg);
    void OnJoinReply(NetMessage* msg);

    /* 0x0168 */ MsCallback mLoginCb;
    /* 0x0170 */ MsCallback mMatchCb;
    /* 0x0178 */ MsResultCb m2007Cb;
    /* 0x0180 */ MsResultCb m2005Cb;
    /* 0x0188 */ MsCallback m2012Cb;
    /* 0x0190 */ MsCallback mListCb;
    /* 0x0198 */ MsWorldList mList;
    /* 0x20F8 */ MsCallback mJoinCb;
};

extern CSocketPS gSocketPS;
extern CSocketMS gSocketMS;

#endif
