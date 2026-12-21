// The client socket over an mps session (client and alone; CSocketPS and
// CSocketMS derive from it): connects (and, where the cipher needs it,
// authenticates), receives the session's messages and hands them to
// OnMessage, and on an error closes the session and tells the caller.
// Alone runs over the local link (game/LocalLink.h) instead of the mps
// library: the same calls, no authentication, and messages are taken at
// the link's interval. Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#include "game/CSocket.h"
#include "game/common.h"

#define HANG() while (true) {}

extern "C" {
void* memset(void* dst, int c, u32 n);
char* strcpy(char* dst, const char* src);
void OSYieldThread();
void fn_8002D210(int a);
u8 fn_80023CDC();
void fn_8000D6F4(const char* text, int buttons, void* ctx, void (*cb)(void*)); // a message box
#ifdef MODULE_ALONE
#define fn_3_3308 fn_2_3930 // link-all: the alone name
#endif
const char* fn_3_3308(int code); // the error's text
extern s16 gSocketRetryWait;
extern int lbl_804D7984;
extern int lbl_804D9570;
extern const u8 lbl_804D9584[1];
extern const u8 lbl_804D9585;
}

#ifdef MODULE_ALONE
#include "alone/CSocket.h"
#include "game/LocalLink.h"
extern "C" {
u32 fn_2_1AA14(int a, int b);
u8 fn_2_1AA20(u32 s, const char* host, u16 port, u8 a, u8 b);
int fn_2_1AA58(u32 s);
int fn_2_1AA48(u32 s);
void fn_2_1AB58(u32 s, int (*cb)(void* x, CSocket* sock), CSocket* sock, int kind);
void fn_2_1AB5C(u32 s, int key);
NetMessage* NextLocalHostMessage(u32 s);
void fn_2_1AB24(u32 s);
void fn_2_1A9F4(u32 s);
void fn_2_1AA38(u32 s);
void fn_2_1AA1C(u32 s);
}
#define MPS_OPEN(cfg) fn_2_1AA14(0, 0)
#define MPS_CONNECT fn_2_1AA20
#define MPS_ERROR fn_2_1AA58
#define MPS_STATUS fn_2_1AA48
#define MPS_SETCB fn_2_1AB58
#define MPS_SETKEY fn_2_1AB5C
#define MPS_RECV NextLocalHostMessage
#define MPS_RELEASE fn_2_1AB24
#define MPS_POLL fn_2_1A9F4
#define MPS_DISCONNECT fn_2_1AA38
#define MPS_CLOSE fn_2_1AA1C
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
extern MpsBuffer lbl_3_bss_57F40[];
extern MpsCipher lbl_3_bss_57F58[];
u32 fn_3_9F9BC(MpsBuffer* buf, MpsCipher* cipher);
u8 fn_3_9F8E4(u32 s, const char* host, u16 port, u8 a, u8 b);
int fn_3_9F7F8(u32 s);
int fn_3_9F840(u32 s);
void fn_3_9F3D4(u32 s, int (*cb)(void* x, CSocket* sock), CSocket* sock, int kind);
void fn_3_9F378(u32 s, int key);
NetMessage* fn_3_9F4C8(u32 s);
void fn_3_9F444(u32 s);
void fn_3_9FAE0(u32 s);
void fn_3_9F888(u32 s);
void fn_3_9F944(u32 s);
u8 fn_3_9F708(u32 s);
}
#define MPS_OPEN(cfg) fn_3_9F9BC(&lbl_3_bss_57F40[cfg], &lbl_3_bss_57F58[cfg])
#define MPS_CONNECT fn_3_9F8E4
#define MPS_ERROR fn_3_9F7F8
#define MPS_STATUS fn_3_9F840
#define MPS_SETCB fn_3_9F3D4
#define MPS_SETKEY fn_3_9F378
#define MPS_RECV fn_3_9F4C8
#define MPS_RELEASE fn_3_9F444
#define MPS_POLL fn_3_9FAE0
#define MPS_DISCONNECT fn_3_9F888
#define MPS_CLOSE fn_3_9F944
#endif

extern "C" {
int fn_3_74ECC(CSocket* s);
int fn_3_74F00(CSocket* s, int fallback);
void fn_3_75030(CSocket* s);
void fn_3_7517C(CSocket* s);
void fn_3_7523C(CSocket* s);
void fn_3_7529C(CSocket* s);
void fn_3_75328(CSocket* s);
void fn_3_753B8(CSocket* s);
void fn_3_75428(CSocket* s);
void fn_3_75448(CSocket* s, int code);
void fn_3_754A4(CSocket* s);
int fn_3_757DC(void* x, CSocket* s);
int fn_3_75800(void* x, CSocket* s);
void fn_3_75808(CSocket* s);
void fn_3_75908(CSocket* s);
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
extern "C" int fn_3_74ECC(CSocket* s) {
    if (s->mSession) {
        return MPS_STATUS(s->mSession);
    }
    return 0;
}

// The session's error, or fallback.
extern "C" int fn_3_74F00(CSocket* s, int fallback) {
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
            fn_3_75030(this);
            break;
        case 2:
            fn_3_7517C(this);
            break;
        case 3:
            fn_3_7523C(this);
            break;
        case 4:
            fn_3_7529C(this);
            break;
        case 5:
            fn_3_75328(this);
            break;
        case 6:
            fn_3_753B8(this);
            break;
        }
    }
    if (mErrorPending) {
        mErrorPending = 0;
        OnError(mPendingError);
    }
}

// Opens the session and connects.
extern "C" void fn_3_75030(CSocket* s) {
    if (!s->mSession) {
        s->mSession = MPS_OPEN(s->mConfigIndex);
        if (!s->mSession) {
            HANG();
        }
    }
    if (!MPS_CONNECT(s->mSession, s->mHost, s->mPort, lbl_804D9584[0], lbl_804D9585)) {
        if (MPS_ERROR(s->mSession) != -0x103) {
            fn_3_75448(s, fn_3_74F00(s, 0x3E8));
        }
    } else {
        if (MPS_STATUS(s->mSession) != 1) {
            HANG();
        }
        s->mState = 2;
#ifndef MODULE_ALONE
        s->ScheduleError();
#endif
        MPS_SETCB(s->mSession, fn_3_757DC, s, 0);
        MPS_SETCB(s->mSession, fn_3_75800, s, 1);
        if (s->mConfigIndex == 1) {
            MPS_SETKEY(s->mSession, lbl_804D9570);
        } else {
            MPS_SETKEY(s->mSession, 0);
        }
    }
}

// Waits for the connection.
extern "C" void fn_3_7517C(CSocket* s) {
    switch (MPS_STATUS(s->mSession)) {
    case 0:
        fn_3_75448(s, fn_3_74F00(s, 0x3EB));
        break;
    case 2:
#ifdef MODULE_ALONE
        fn_3_75428(s);
#else
        if (lbl_3_bss_57F58[s->mConfigIndex].mAuth) {
            if (fn_3_9F708(s->mSession)) {
                s->mState = 3;
                return;
            }
            fn_3_75448(s, 0x3E9);
            return;
        }
        fn_3_75428(s);
#endif
        break;
    case 1:
        break;
    }
}

// Authenticates (no authentication over the local link).
extern "C" void fn_3_7523C(CSocket* s) {
#ifdef MODULE_ALONE
    HANG();
#else
    if (fn_3_9F708(s->mSession)) {
        fn_3_75428(s);
        return;
    }
    if (MPS_STATUS(s->mSession) != 2) {
        fn_3_75448(s, 0x3EA);
    }
#endif
}

// Connected: once the error frame has been up long enough, the caller is
// told.
extern "C" void fn_3_7529C(CSocket* s) {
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

extern "C" void fn_3_75328(CSocket* s) {
    if (MPS_STATUS(s->mSession) != 2) {
        s->OnError(fn_3_74F00(s, 0x3EF));
        return;
    }
    if (s->mClosing) {
        s->OnError(0x3F0);
        return;
    }
    fn_3_754A4(s);
}

// Shows the error when the disc is free.
extern "C" void fn_3_753B8(CSocket* s) {
    if (lbl_804D7984 == 0 && fn_80023CDC()) {
        if (s->mLastError == 0x406) {
            s->Unk3C();
            return;
        }
        fn_3_75808(s);
    }
}

extern "C" void fn_3_75428(CSocket* s) {
    FrameNetWait* f = s->mErrorFrame;
    if (f) {
        f->unk129 = 0;
    }
    s->mState = 4;
}

extern "C" void fn_3_75448(CSocket* s, int code) {
    s->ClearError();
    if (code == 0) {
        code = 0x3E8;
    }
    s->OnError(code);
}

// Hands the session's messages to OnMessage.
extern "C" void fn_3_754A4(CSocket* s) {
#ifdef MODULE_ALONE
    Countdowns* c = &lbl_2_bss_2CF0;
    if (c->mB > 0) {
        return;
    }
    c->mB = c->mStartB;
#endif
    s->Unk30();
    while (s->mReceiveMode == 0) {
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
    fn_8002D210(2);
}

void CSocket::OnError(int code) {
    int state = mState;
    if (state < 6) {
        if (state == 0) {
            return;
        }
    } else if (state < 8) {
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
    MPS_SETKEY(mSession, 0);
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

// The session closed from the other side.
extern "C" int fn_3_757DC(void* x, CSocket* s) {
    if (s->mClosing) {
        return 0;
    }
    s->mClosing = 1;
    return 0;
}

extern "C" int fn_3_75800(void* x, CSocket* s) {
    return 1;
}

extern "C" void fn_3_75808(CSocket* s) {
    s->mState = 7;
    fn_8000D6F4(fn_3_3308(s->mLastError), 3, s, (void (*)(void*))fn_3_75908);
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

extern "C" void fn_3_75908(CSocket* s) {
    s->Unk3C();
}

bool CSocket::Unk10() {
    return mState != 0;
}

void CSocket::Unk2C() {}
