#ifndef GAME_MSCONNECT_H
#define GAME_MSCONNECT_H

#include "types.h"
#include "game/SocketBase.h"
#include "game/SocketMS.h"

// The master-server session sequence (client unk_089E14.cpp; the server's
// twin is unk_0E1864.cpp). Placeholder name. It connects to the master
// server, follows the 0x2009 redirect to the matching server, logs in, and
// then runs the requests queued by the game (join, list upkeep, ...).
// Callers drive it with Update() every frame; it reports through the
// callback given to Start/StartJoin. States: see Update().
class MsConnect {
public:
    void Init(SocketBase* socket, ISocketMS* ms);
    void Reset();
    void Start(void* ctx, void (*cb)(void*, int), s8 login);
    void StartJoin(void* ctx, void (*cb)(void*, int), s32 world, u16 token);
    void StartNoAnnounce(void* ctx, void (*cb)(void*, int), s8 login); // server
    void Update();
    void StateShowWait();
    void StateWait();
    void StateConnect();
    static void OnConnected(MsConnect* self, int result);
    static void OnMatchingServer(MsConnect* self, const MsMatchReplyData* reply);
    void StateDisconnect();
    void StateWaitDisconnect();
    void StateReconnect();
    static void OnReconnected(MsConnect* self, int result);
    void StateLogin();
    void StateLoginNew();
    static void OnLogin(MsConnect* self, const MsLoginReplyData* reply);
    void StateIdle();
    static void OnDisconnectReset(MsConnect* self, int code, u8 flag);
    void StateJoin();
    static void OnJoin(MsConnect* self, const MsJoinReplyData* reply);
    static void On2012(MsConnect* self, const Ms2012ReplyData* reply);
    void State2007();
    static void On2007(MsConnect* self, int result);
    void State2011();
    static void On2005(MsConnect* self, int result);
    void StateCloseWait();
    static void OnSaveDone(int result);
    void StateAnnounce();
    static void OnAnnounceClosed(MsConnect* self);
    static void OnAnnounceClosed2(MsConnect* self);
    void StateMessage();
    void StateConfirm();
    static void OnMessageClosed(MsConnect* self);
    static void OnMessageClosed2(MsConnect* self);
    static int OnConfirm(MsConnect* self, int choice);
    void StateConfirm2();
    static int OnConfirm2(MsConnect* self, int choice);
    static void OnErrorClosed(MsConnect* self);
    void StateRejoin();
    static void OnRejoin(MsConnect* self, const MsJoinReplyData* reply);
    void StateErrorWait();
    void StateGuidance();
    static void OnGuidanceClosed(MsConnect* self);
    void StateRelogin();
    static void OnRelogin(MsConnect* self, const MsLoginReplyData* reply);
    void StateWaitPing();
    void Finish(int result);
    static void OnDisconnected(MsConnect* self, int code, u8 flag);

    /* 0x00 */ int mState;
    /* 0x04 */ int mPrevState;
    /* 0x08 */ s8 mFailed;
    /* 0x09 */ s8 mLogin;
    /* 0x0A */ s8 mSaved;
    /* 0x0B */ s8 mKeepWaitFrame;
    /* 0x0C */ int mTimer;
    /* 0x10 */ int unk10;
    /* 0x14 */ u32 mServerIp;
    /* 0x18 */ u16 mServerPort;
    /* 0x1C */ MsJoinReplyData mJoinReply;
    /* 0x28 */ Ms2012ReplyData m2012Reply;
    /* 0x40 */ s64 mStartTime;
    /* 0x48 */ int mJoinResult;
    /* 0x4C */ char mWorldName[0x10];
    /* 0x5C */ int mStatus;
    /* 0x60 */ void* mCtx;
    /* 0x64 */ void* mStartCtx;
    /* 0x68 */ void (*mCb)(void*, int);
    /* 0x6C */ void (*mStartCb)(void*, int);
    /* 0x70 */ u8 mDisconnectOnError;
    /* 0x74 */ int mErrorTimer;
    /* 0x78 */ Frame* mErrorFrame;
    /* 0x7C */ SocketBase* mSocket;
    /* 0x80 */ ISocketMS* mMs;
    /* 0x84 */ u8 mJoin;
    /* 0x88 */ s32 mWorld;
    /* 0x8C */ u16 mToken;
    /* 0x8E */ u8 mShowAnnounce;
};

#endif
