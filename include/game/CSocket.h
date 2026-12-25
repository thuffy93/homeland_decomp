#ifndef GAME_CSOCKET_H
#define GAME_CSOCKET_H

#include "game/SocketBase.h"
#include "game/CManualMsgRecver.h"
#include "game/NetMessage.h"
#include "game/SocketMS.h"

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
    /* 0x128 */ int mReceiveMode;  // 0 dispatch, 2 hold, else drop
    /* 0x12C */ s8 mInMessage;     // inside OnMessage (errors are deferred)
    /* 0x130 */ int mConnecting;   // a Connect is pending (its callback is due)
    /* 0x134 */ void* mConnectCtx;
    /* 0x138 */ void (*mConnectCb)(void* ctx, int error);
    /* 0x13C */ void* mDropCtx;
    /* 0x140 */ void (*mDropCb)(void* ctx, int error, u8 lost);
    /* 0x144 */ s8 mErrorPending;
    /* 0x148 */ int mPendingError;
    /* 0x14C */ int mLastError;

    virtual void Update();
    virtual bool Unk10();
    virtual bool IsConnected();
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
struct PsCallback {
    void* ctx;
    void (*fn)(void* ctx, void* reply);
};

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

    u8 CheckTimeout();
    void OnLibraryMessage(u16 id, u16 value, NetMessage* msg);
    void OnGameMessage(u16 id, NetMessage* msg);
    void Dispatch(u16 id, struct PsMessageEntry* entry, void (**kindReader)(u8*));
    void DispatchLarge(u16 id, struct PsMessageEntry* entry, void (**kindReader)(u8*));
    void OnManualMessage(u16 id, NetMessage* msg);
    void CallHandler(u16 id, struct PsMessageEntry* entry, void (**kindReader)(u8*), int large);
    void EnterWorld(void* ctx, void (*cb)(void*, void*), s32 account, void* name, int a, s32 b, void* password);
    void Send105(void* ctx, void (*cb)(void*, void*), s32 a, void* name, s32 b, u8 c);
    void FinishEnter(void* reply);
    void Finish105(void* reply);
    void OnLibrary0();
    void SendPong(u16 value);

    /* 0x0150 */ CManualMsgRecver mRecver;
    /* 0x1168 */ s64 mLastSend;  // OSGetTime() of the last 0x108
    /* 0x1170 */ s64 mLastRecv;  // of the last 0x16E
    /* 0x1178 */ s64 mRtt;       // ms between them
    /* 0x1180 */ s64 mMaxRtt;
    /* 0x1188 */ int mSlowReplies; // RTT >= 2000 ms
    /* 0x118C */ int unk118C;
    /* 0x1190 */ u8 unk1190[0xC];
    /* 0x119C */ int mNotice;      // from 0x176, -1 after 0x177
    /* 0x11A0 */ PsCallback mEnterCb;
    /* 0x11A8 */ PsCallback m105Cb;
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
    /* 0x08 */ s32 total;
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
    /* 0x14 */ int region;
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
    virtual u8 Unk24();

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
