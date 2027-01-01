#ifndef GAME_SSOCKETMS_H
#define GAME_SSOCKETMS_H

#include "types.h"
#include "game/SocketBase.h"
#include "game/SocketMS.h"
#include "game/NetMessage.h"
#include "game/MsConnect.h"

// --- mps server library (server mtStreamOutputBuffer.cpp; placeholder names) ---

// Stream writer of an outgoing message (mtNetStreamOutputBuffer).
class mtNetStreamOutputBuffer {
public:
    virtual ~mtNetStreamOutputBuffer();
    virtual u8 WriteU8(u8 v);
    virtual u8 WriteU16(u16 v);
    virtual u8 WriteU32(u32 v);
    virtual u8 WriteF32(f32 v);
    virtual u8 WriteF64(f64 v);
    virtual u8 WriteS8(s8 v);
    virtual u8 WriteS16(s16 v);
    virtual u8 WriteS32(s32 v);
    virtual u8 WriteString(const char* s);
};
#define fn_4_EFD3C Write__20mtStreamOutputBufferFPCviii // mtStreamOutputBuffer::Write(data, size, offset, whence), by its symbol name
extern "C" int fn_4_EFD3C(mtNetStreamOutputBuffer* w, const void* data, int size, int a, int b);
#define mtWriteData fn_4_EFD3C

// Stream reader of an incoming message (mtNetStreamInputBuffer).
class mtNetStreamInputBuffer {
public:
    virtual ~mtNetStreamInputBuffer();
    virtual u8 ReadU8(u8* v);
    virtual u8 ReadU16(u16* v);
    virtual u8 ReadU32(u32* v);
    virtual u8 ReadS8(s8* v);
    virtual u8 ReadS16(s16* v);
    virtual u8 ReadS32(s32* v);
    virtual u8 ReadF32(f32* v);
    virtual u8 ReadF64(f64* v);
    virtual u8 ReadString(char* s);
};
int mtReadData(mtNetStreamInputBuffer* r, void* data, int size, int a, int b);

// A message of the server's mps session.
class mpsMessage {
public:
    virtual ~mpsMessage();
    virtual void Unk0C();

    void Reset();
    void Finish();
    mtNetStreamOutputBuffer* Writer();
    void EndRead();
    mtNetStreamInputBuffer* Reader();

    /* 0x4 */ u16 mId;
};

// The library's stack and message factory (mtStream.h, mpsServerSystem.h), as
// far as the game's code uses them. SSocketMS_2.cpp instantiates them for
// mpsMessage, and the link keeps its copies for the library too.
template <class T>
class mtStack {
public:
    u8 Push(T value);
    T Pop();

    /* 0x0 */ int unk0; // vtable
    /* 0x4 */ int mCapacity;
    /* 0x8 */ T* mData;
    /* 0xC */ int mTop; // -1 when empty
};

template <class T>
class mpsUniMessageFactory {
public:
    virtual ~mpsUniMessageFactory();
    virtual mpsMessage* Create(int flags);
    virtual void Release(mpsMessage* msg);

    /* 0x4 */ int unk4; // mtObject_static's vtable
    /* 0x8 */ mtStack<mpsMessage*> mPool;
};

struct mpsLinkState {
    /* 0x00 */ u8 unk0[0x28];
    /* 0x28 */ u8 mNeedsFlush;
};

// The server's mps session system (*gClientsActive).
class mpsPlayerServerSystem {
public:
    u8 Connect(const char* host, u16 port, u8 a, u8 b);
    void Disconnect();
    u8 Send(mpsMessage* msg);
    void Flush();
    void GetLocalAddress(u32* out);

    /* 0x000 */ u8 unk0[0x19C];
    /* 0x19C */ int mBusy;
    /* 0x1A0 */ u8 unk1A0[0x5C];
    /* 0x1FC */ mpsUniMessageFactory<mpsMessage> mLinkMessages;
    /* 0x214 */ u8 unk214[0x8C];
    /* 0x2A0 */ mpsLinkState* mLink;
};

u8 mpsSendAuth(MpsAuth* auth);

// --- server master-server socket ---

typedef void (*SocketResultCallback)(void* ctx, int result);
typedef void (*SocketDisconnectCallback)(void* ctx, int code, int flag);
typedef void (*MsTextCallback)(void* ctx, const char* text);

struct SocketConnectCb {
    void* ctx;
    SocketResultCallback fn;
};
struct SocketDisconnectCb {
    void* ctx;
    SocketDisconnectCallback fn;
    s8 mPending; // an error arrived while dispatching
    int mCode;
};
struct MsNoticeCb {
    void* ctx;
    MsTextCallback onText;   // 0x701D
    MsReplyCallback on2013;
};

// The world record of the creation menu (main.dol 0x8017C690).
struct MsWorldRecord {
    /* 0x00 */ s16 location;
    /* 0x02 */ char password[0x11];
    /* 0x13 */ char comment[0x65];
    /* 0x78 */ int startDelay;
    /* 0x7C */ u8 repeat;
};

// Connection to the master server from a host (server.rel). Docs: docs/game/network.md.
class SSocketMS : public SocketBase, public ISocketMS {
public:
    SSocketMS();
    virtual void Update();
    virtual bool Unk10() { return mState != 0; }
    virtual bool IsConnected(); // SSocketMS.cpp
    virtual void Connect(int ctx, int cb, const char* host, int port);
    virtual void OnError(int code);
    virtual void SetDisconnectCallback(void* ctx, void* cb);
    virtual void ClearDisconnectCallback();
    virtual void Login(void* ctx, MsReplyCallback cb, s32 account, void* key, u8 sendAuth);
    virtual void GetMatchingServer(void* ctx, MsReplyCallback cb);
    virtual void JoinWorld(void* ctx, MsReplyCallback cb, s32 world, u16 token);
    virtual void Request2007(void* ctx, MsResultCallback cb, s32 a, s32 b, u16 c);
    virtual void Request2005(void* ctx, MsResultCallback cb, int a);
    virtual void Request2011(s32 a, int b, s32 c, int d, int e);
    virtual void Request2012(void* ctx, MsReplyCallback cb);
    virtual u8 Unk24();

    void Reset();
    void Close2();
    void AcquireMessage();
    void Close();
    void ResetState();
    void StateConnect();
    void StateHandshake();
    void StateConnected();
    void StateOnline();
    void StateFailed();
    void HandshakeDone();
    void Fail(int code);
    void ShowFailure();
    void FinishFailure();
    static void OnFailureClosed(SSocketMS* self);
    void OnMessage(mpsMessage* msg);
    void Cancel();
    void SetNoticeCallbacks(void* ctx, MsTextCallback onText, MsReplyCallback on2013);
    void ClearCallbacks();
    void RegisterWorld(void* ctx, MsResultCallback cb, MsWorldRecord* world, int resumed); // 0x2001
    void Request200F(void* ctx, MsResultCallback cb, u32 a, int b, int c);
    void Request2004(void* ctx, MsResultCallback cb, int a, int b);
    void Request2008(void* ctx, MsReplyCallback cb);
    void Request2015(int count, s32* values);
    void Request2014(void* ctx, MsResultCallback cb);
    void Request201B(void* ctx, const char* text);
    void OnLoginReply(mtNetStreamInputBuffer* r);
    void OnPing(mtNetStreamInputBuffer* r);
    void OnMatchingServerReply(mtNetStreamInputBuffer* r);
    void OnJoinReply(mtNetStreamInputBuffer* r);
    void On201BReply(mtNetStreamInputBuffer* r);
    void On2007Reply(mtNetStreamInputBuffer* r);
    void On2005Reply(mtNetStreamInputBuffer* r);
    void On2011Reply(mtNetStreamInputBuffer* r);
    void On2012Reply(mtNetStreamInputBuffer* r);
    void On2001Reply(mtNetStreamInputBuffer* r);
    void On200FReply(mtNetStreamInputBuffer* r);
    void On2004Reply(mtNetStreamInputBuffer* r);
    void On2008Reply(mtNetStreamInputBuffer* r);
    void On2014Reply(mtNetStreamInputBuffer* r);
    void On2013Reply(mtNetStreamInputBuffer* r);
    void On2015Reply(mtNetStreamInputBuffer* r);
    void OnNotice(mtNetStreamInputBuffer* r);
    void On2016Reply(mtNetStreamInputBuffer* r);
    s16 GetUnk144Seconds();

    /* 0x030 */ int mState;
    /* 0x034 */ int mSubState;
    /* 0x038 */ char mHost[0x100];
    /* 0x138 */ u16 mPort;
    /* 0x13C */ mpsMessage* mMsg;
    /* 0x140 */ s8 mDispatching;
    /* 0x141 */ s8 mCancelled;
    /* 0x142 */ s8 mGotPing; // 0x2010 received
    /* 0x144 */ s16 mUnk144;
    /* 0x148 */ int mUnk148;
    /* 0x14C */ SocketConnectCb mConnectCb;
    /* 0x154 */ SocketDisconnectCb mDisconnectCb;
    /* 0x164 */ MsCallback mLoginCb;
    /* 0x16C */ MsCallback mMatchCb;
    /* 0x174 */ MsCallback mJoinCb;
    /* 0x17C */ MsResultCb m2007Cb;
    /* 0x184 */ MsResultCb m2001Cb;
    /* 0x18C */ MsResultCb m2005Cb;
    /* 0x194 */ MsCallback m2012Cb;
    /* 0x19C */ MsResultCb m2004Cb; // also 0x200F
    /* 0x1A4 */ MsCallback m2008Cb;
    /* 0x1AC */ MsResultCb m2014Cb;
    /* 0x1B4 */ MsNoticeCb mNoticeCb;
    /* 0x1C0 */ MsResultCb m2016Cb;
    /* 0x1C8 */ int mConnecting;
    /* 0x1CC */ int mError;
};

// Publishes the host's world (server SSocketMS_3.cpp; placeholder name):
// runs the session sequence, registers the world with 0x2001 and reports
// 0 (published) or 1 (failed). Used by SModeStateServerWorldCreate and
// SModeStateWorldContinue.
class WorldPublisher {
public:
    WorldPublisher(SSocketMS* socket, ISocketMS* ms);
    void Publish(void* ctx, void (*cb)(void*, int), const MsWorldRecord* world, int resumed);
    void Update();
    static void OnSessionReady(WorldPublisher* self, int result);
    static void OnRegistered(WorldPublisher* self, int result);
    static void OnDisconnected(WorldPublisher* self, int code, u8 flag);
    void OnPublished();
    void OnFailed();

    /* 0x000 */ MsConnect mSession;
    /* 0x090 */ SSocketMS* mSocket;
    /* 0x094 */ int mState;
    /* 0x098 */ void* mCtx;
    /* 0x09C */ void (*mCb)(void*, int);
    /* 0x0A0 */ MsWorldRecord mWorld;
    /* 0x120 */ int mResumed;
};

#endif
