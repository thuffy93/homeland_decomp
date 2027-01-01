// The client socket over an mps session (client and alone; CSocketPS and
// CSocketMS derive from it): connects (and, where the cipher needs it,
// authenticates), receives the session's messages and hands them to
// OnMessage, and on an error closes the session and tells the caller.
// Alone runs over the local link (game/LocalLink.h) instead of the mps
// library: the same calls, no authentication, and messages are taken at
// the link's interval. Placeholder names.
#include "types.h"
#include "game/CSocket.h"
#include "game/common.h"

#define HANG() while (true) {}

extern "C" {
void* memset(void* dst, int c, u32 n);
char* strcpy(char* dst, const char* src);
void OSYieldThread();
void SetLoadingScreenStyle(int a);
u8 AreDiscReadsDone();
void ShowConfirmMessageBox(const char* text, int buttons, void* ctx, void (*cb)(void*)); // a message box
#ifdef MODULE_ALONE
#define ErrorCodeMessage ErrorCodeMessage // link-all: the alone name
#endif
const char* ErrorCodeMessage(int code); // the error's text
extern s16 gSocketRetryWait;
extern int gMemoryCardOp;
extern int kMasterKeepAliveInterval;
extern const u8 kSocketNoDelay[1];
extern const u8 kSocketKeepAlive;
}

#ifdef MODULE_ALONE
#include "alone/CSocket.h"
#include "game/LocalLink.h"
extern "C" {
u32 OpenLocalSession(int a, int b);
u8 ConnectLocalSession(u32 s, const char* host, u16 port, u8 a, u8 b);
int LocalSessionError(u32 s);
int LocalSessionStatus(u32 s);
void SetLocalSessionCallback(u32 s, int (*cb)(void* x, CSocket* sock), CSocket* sock, int kind);
void SetLocalSessionKeepAlive(u32 s, int key);
NetMessage* NextLocalHostMessage(u32 s);
void ReleaseLocalSessionMessage(u32 s);
void UpdateLocalSession(u32 s);
void DisconnectLocalSession(u32 s);
void CloseLocalSession(u32 s);
}
#define MPS_OPEN(cfg) OpenLocalSession(0, 0)
#define MPS_CONNECT ConnectLocalSession
#define MPS_ERROR LocalSessionError
#define MPS_STATUS LocalSessionStatus
#define MPS_SETCB SetLocalSessionCallback
#define MPS_SETKEEPALIVE SetLocalSessionKeepAlive
#define MPS_RECV NextLocalHostMessage
#define MPS_RELEASE ReleaseLocalSessionMessage
#define MPS_POLL UpdateLocalSession
#define MPS_DISCONNECT DisconnectLocalSession
#define MPS_CLOSE CloseLocalSession
#else
// The mps buffer and cipher configurations (CNetStartupTask.cpp).
struct MpsBuffer {
    u8 m0[0xC];
};
struct MpsCipher {
    u8 mAuth; // the session must authenticate
    u8 m1[0x1B];
};
extern "C" {
extern MpsBuffer gMpsBufferConfigs[];
extern MpsCipher gMpsCipherConfigs[];
u32 MpsOpenSession(MpsBuffer* buf, MpsCipher* cipher);
u8 MpsConnectSession(u32 s, const char* host, u16 port, u8 a, u8 b);
int MpsSessionError(u32 s);
int MpsSessionStatus(u32 s);
void MpsSetSessionCallback(u32 s, int (*cb)(void* x, CSocket* sock), CSocket* sock, int kind);
void MpsSetSessionKeepAlive(u32 s, int key);
NetMessage* MpsReceiveSessionMessage(u32 s);
void MpsReleaseSessionMessage(u32 s);
void MpsUpdateSession(u32 s);
void MpsDisconnectSession(u32 s);
void MpsCloseSession(u32 s);
u8 MpsAuthenticateSession(u32 s);
u8 MpsStartKeyExchange(u32 s); // sends the cipher's Hello (mpsSession.cpp)
}
#define MPS_OPEN(cfg) MpsOpenSession(&gMpsBufferConfigs[cfg], &gMpsCipherConfigs[cfg])
#define MPS_CONNECT MpsConnectSession
#define MPS_ERROR MpsSessionError
#define MPS_STATUS MpsSessionStatus
#define MPS_SETCB MpsSetSessionCallback
#define MPS_SETKEEPALIVE MpsSetSessionKeepAlive
#define MPS_RECV MpsReceiveSessionMessage
#define MPS_RELEASE MpsReleaseSessionMessage
#define MPS_POLL MpsUpdateSession
#define MPS_DISCONNECT MpsDisconnectSession
#define MPS_CLOSE MpsCloseSession
#endif

extern "C" {
int SocketStatus(CSocket* s);
int SocketError(CSocket* s, int fallback);
void SocketStateOpen(CSocket* s);
void SocketStateWaitConnect(CSocket* s);
void SocketStateAuth(CSocket* s);
void SocketStateConnected(CSocket* s);
void SocketStateReceive(CSocket* s);
void SocketStateShowError(CSocket* s);
void SocketEnterConnected(CSocket* s);
void SocketRaiseError(CSocket* s, int code);
void SocketReceiveMessages(CSocket* s);
int SocketOnSendBufferFull(void* x, CSocket* s);
int SocketOnReceiveBufferFull(void* x, CSocket* s);
void ShowSocketErrorDialog(CSocket* s);
void OnSocketErrorDialogClosed(CSocket* s);
}

CSocket::CSocket(int configIndex, int errorCode) : SocketBase(errorCode) {
    mConfigIndex = configIndex;
}

void CSocket::Init() {
    mState = 0;
    mSession = 0;
    mHost[0] = 0;
    mPort = 0;
    mClosing = 0;
    memset(&mConnectCtx, 0, 8);
    memset(&mDropCtx, 0, 0x10);
    mReceiveMode = 0;
    mInMessage = 0;
    mConnecting = 0;
    mLastError = 0;
}

// The session's status (0 none, 1 connecting, 2 connected).
extern "C" int SocketStatus(CSocket* s) {
    if (s->mSession) {
        return MPS_STATUS(s->mSession);
    }
    return 0;
}

// The session's error, or fallback.
extern "C" int SocketError(CSocket* s, int fallback) {
    int error = MPS_ERROR(s->mSession);
    if (error == 0) {
        error = fallback;
    }
    return error;
}

void CSocket::Update() {
    SocketBase::Update();
    if (!mErrorPending) {
        if (mSession) {
            MPS_POLL(mSession);
            OSYieldThread();
        }
        switch (mState) {
        case 1:
            SocketStateOpen(this);
            break;
        case 2:
            SocketStateWaitConnect(this);
            break;
        case 3:
            SocketStateAuth(this);
            break;
        case 4:
            SocketStateConnected(this);
            break;
        case 5:
            SocketStateReceive(this);
            break;
        case 6:
            SocketStateShowError(this);
            break;
        }
    }
    if (mErrorPending) {
        mErrorPending = 0;
        OnError(mPendingError);
    }
}

// Opens the session and connects.
extern "C" void SocketStateOpen(CSocket* s) {
    if (!s->mSession) {
        s->mSession = MPS_OPEN(s->mConfigIndex);
        if (!s->mSession) {
            HANG();
        }
    }
    if (!MPS_CONNECT(s->mSession, s->mHost, s->mPort, kSocketNoDelay[0], kSocketKeepAlive)) {
        if (MPS_ERROR(s->mSession) != -0x103) {
            SocketRaiseError(s, SocketError(s, 0x3E8));
        }
    } else {
        if (MPS_STATUS(s->mSession) != 1) {
            HANG();
        }
        s->mState = 2;
#ifndef MODULE_ALONE
        s->ScheduleError();
#endif
        MPS_SETCB(s->mSession, SocketOnSendBufferFull, s, 0);
        MPS_SETCB(s->mSession, SocketOnReceiveBufferFull, s, 1);
        if (s->mConfigIndex == 1) {
            MPS_SETKEEPALIVE(s->mSession, kMasterKeepAliveInterval);
        } else {
            MPS_SETKEEPALIVE(s->mSession, 0);
        }
    }
}

// Waits for the connection.
extern "C" void SocketStateWaitConnect(CSocket* s) {
    switch (MPS_STATUS(s->mSession)) {
    case 0:
        SocketRaiseError(s, SocketError(s, 0x3EB));
        break;
    case 2:
#ifdef MODULE_ALONE
        SocketEnterConnected(s);
#else
        if (gMpsCipherConfigs[s->mConfigIndex].mAuth) {
            if (MpsStartKeyExchange(s->mSession)) {
                s->mState = 3;
                return;
            }
            SocketRaiseError(s, 0x3E9);
            return;
        }
        SocketEnterConnected(s);
#endif
        break;
    case 1:
        break;
    }
}

// Authenticates (no authentication over the local link).
extern "C" void SocketStateAuth(CSocket* s) {
#ifdef MODULE_ALONE
    HANG();
#else
    if (MpsAuthenticateSession(s->mSession)) {
        SocketEnterConnected(s);
        return;
    }
    if (MPS_STATUS(s->mSession) != 2) {
        SocketRaiseError(s, 0x3EA);
    }
#endif
}

// Connected: once the error frame has been up long enough, the caller is
// told.
extern "C" void SocketStateConnected(CSocket* s) {
    FrameNetWait* f = s->mErrorFrame;
    if (!f || f->mTimer >= gSocketRetryWait) {
        s->ClearError();
        s->mConnecting = 0;
        s->mState = 5;
        s->mConnectCb(s->mConnectCtx, 0);
        memset(&s->mConnectCtx, 0, 8);
        s->mReceiveMode = 0;
    }
}

extern "C" void SocketStateReceive(CSocket* s) {
    if (MPS_STATUS(s->mSession) != 2) {
        s->OnError(SocketError(s, 0x3EF));
        return;
    }
    if (s->mClosing) {
        s->OnError(0x3F0);
        return;
    }
    SocketReceiveMessages(s);
}

// Shows the error when the disc is free.
extern "C" void SocketStateShowError(CSocket* s) {
    if (gMemoryCardOp == 0 && AreDiscReadsDone()) {
        if (s->mLastError == 0x406) {
            s->Unk3C();
            return;
        }
        ShowSocketErrorDialog(s);
    }
}

extern "C" void SocketEnterConnected(CSocket* s) {
    FrameNetWait* f = s->mErrorFrame;
    if (f) {
        f->mCanClose = 0;
    }
    s->mState = 4;
}

extern "C" void SocketRaiseError(CSocket* s, int code) {
    s->ClearError();
    if (code == 0) {
        code = 0x3E8;
    }
    s->OnError(code);
}

// Hands the session's messages to OnMessage.
extern "C" void SocketReceiveMessages(CSocket* s) {
#ifdef MODULE_ALONE
    Countdowns* c = &gLocalLinkCountdowns;
    if (c->mClientDelay > 0) {
        return;
    }
    c->mClientDelay = c->mStartB;
#endif
    s->Unk30();
    while (true) {
        if (s->mReceiveMode != 0) {
            break;
        }
        NetMessage* msg = MPS_RECV(s->mSession);
        if (!msg) {
            return;
        }
        s->mInMessage = 1;
        s->OnMessage(msg);
        s->mInMessage = 0;
        if (!s->mSession) {
            return;
        }
        MPS_RELEASE(s->mSession);
    }
    if (s->mReceiveMode != 2) {
        while (MPS_RECV(s->mSession)) {
            MPS_RELEASE(s->mSession);
        }
    }
}

void CSocket::Unk30() {}

void CSocket::Connect(int ctx, int cb, const char* host, int port) {
    if (mState != 0) {
        HANG();
    }
    mConnecting = 1;
    mState = 1;
    strcpy(mHost, host);
    mPort = port;
    mConnectCtx = (void*)ctx;
    mConnectCb = (void (*)(void*, int))cb;
    SetLoadingScreenStyle(2);
}

void CSocket::OnError(int code) {
    switch (mState) {
    case 0:
    case 6:
    case 7:
        return;
    }
    if (!mSession) {
        return;
    }
    if (mErrorPending) {
        return;
    }
    CloseWaitFrame();
    if (mInMessage) {
        mErrorPending = 1;
        mPendingError = code;
        return;
    }
    MPS_SETKEEPALIVE(mSession, 0);
    MPS_DISCONNECT(mSession);
    while (MPS_STATUS(mSession) == 2) {
        for (int i = 0; i < 100; i++) {
            OSYieldThread();
        }
    }
    MPS_CLOSE(mSession);
    mSession = 0;
    if (code == 0) {
        Init();
        return;
    }
    mLastError = code;
    if (mDropCb) {
        mDropCb(mDropCtx, mLastError, 1);
    }
    if (!mConnectFlag) {
        mState = 6;
        return;
    }
    mConnectFlag = 0;
    mState = 7;
    Unk3C();
}

void CSocket::SetDisconnectCallback(void* ctx, void* cb) {
    if (!IsConnected()) {
        HANG();
    }
    mDropCtx = ctx;
    mDropCb = (void (*)(void*, int, u8))cb;
}

void CSocket::ClearDisconnectCallback() {
    mDropCtx = 0;
    mDropCb = 0;
}

void CSocket::Unk38() {
    mConnectCtx = 0;
    mConnectCb = 0;
    ClearDisconnectCallback();
}

// The send buffer is full: starts closing.
extern "C" int SocketOnSendBufferFull(void* x, CSocket* s) {
    if (s->mClosing) {
        return 0;
    }
    s->mClosing = 1;
    return 0;
}

extern "C" int SocketOnReceiveBufferFull(void* x, CSocket* s) {
    return 1;
}

extern "C" void ShowSocketErrorDialog(CSocket* s) {
    s->mState = 7;
    ShowConfirmMessageBox(ErrorCodeMessage(s->mLastError), 3, s, (void (*)(void*))OnSocketErrorDialogClosed);
}

// Tells the callers about the error (after it was shown).
void CSocket::Unk3C() {
    switch (mConnecting) {
    case 1:
        if (mConnectCb) {
            mConnectCb(mConnectCtx, mLastError);
            memset(&mConnectCtx, 0, 8);
            mConnecting = 0;
        }
        break;
    default:
        if (mDropCb) {
            mDropCb(mDropCtx, mLastError, 0);
            memset(&mDropCtx, 0, 0x10);
        }
        break;
    }
    Init();
}

extern "C" void OnSocketErrorDialogClosed(CSocket* s) {
    s->Unk3C();
}

inline bool CSocket::Unk10() {
    return mState != 0;
}

inline void CSocket::Unk2C() {}
