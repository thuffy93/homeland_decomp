// Base of the network sockets. Shared by alone, client and server; each
// src/<module>/SocketBase.cpp includes this file. alone has no network, so its
// error/wait-frame helpers are empty.
#include "game/SocketBase.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);

// Frame flag masks, emitted to .rodata in first-use order.
extern const u8 kFrameNetWaitError;
extern const u8 kFrameNetWaitClosed;
#if defined(MODULE_ALONE)
const u8 kFrameNetWaitError = 0x20;
const u8 kFrameNetWaitClosed = 0x40;
#else
const u8 kFrameNetWaitClosed = 0x40;
const u8 kFrameNetWaitError = 0x20;
#endif

#if !defined(MODULE_ALONE)
s16 gSocketErrorDelay = 60; // frames before a scheduled error is shown
#endif
s16 gSocketRetryWait = 30;

#define FORMAT_IP(buf, ip)                                                     \
    sprintf(buf, "%d.%d.%d.%d", ((ip) & 0xFF000000) >> 24, ((ip) & 0xFF0000) >> 16, \
            ((ip) & 0xFF00) >> 8, (ip) & 0xFF)

SocketBase::SocketBase(int errorCode) {
    mErrorFrame = NULL;
    mErrorDelay = 0;
    mErrorCode = errorCode;
    mWaitFrame = NULL;
    mConnectFlag = 0;
}

SocketBase::~SocketBase() {
    mConnectFlag = 0;
    ClearError();
    CloseWaitFrame();
}

void SocketBase::Update() {
    if (mErrorFrame == NULL && mErrorDelay > 0) {
        mErrorDelay--;
        if (mErrorDelay == 0) {
            ShowError(mErrorCode);
        }
    }
}

void SocketBase::ConnectTo(int a, int b, u32 ip, int d) {
    char host[16];
    mConnectFlag = 0;
    FORMAT_IP(host, ip);
    Connect(a, b, host, d);
}

#if !defined(MODULE_SERVER)
void SocketBase::ConnectToAlt(int a, int b, u32 ip, int d) {
    char host[16];
    mConnectFlag = 1;
    FORMAT_IP(host, ip);
    Connect(a, b, host, d);
}
#endif

#if !defined(MODULE_ALONE)
void SocketBase::ScheduleError() {
    if (mErrorFrame == NULL) {
        mErrorDelay = gSocketErrorDelay;
    }
}
#endif

void SocketBase::ClearError() {
#if !defined(MODULE_ALONE)
    if (mErrorFrame != NULL) {
        mErrorFrame->mFlags |= kFrameNetWaitClosed;
        mErrorFrame = NULL;
    }
    mErrorDelay = 0;
    if (mWaitFrame != NULL) {
        mWaitFrame->mFlags &= ~0x20;
    }
#endif
}

void SocketBase::ShowError(int code) {
    if (mWaitFrame != NULL) {
        mWaitFrame->mFlags |= kFrameNetWaitError;
    }
    if (mErrorFrame != NULL) {
        mErrorFrame->SetCode(code);
    } else {
        mErrorFrame = new NetErrorFrame(this, (void (*)(void*))OnErrorClosed, code);
    }
}

void SocketBase::OnErrorClosed(SocketBase* self) {
    self->mErrorFrame = NULL;
    self->OnError(0x3EE);
}

void SocketBase::ShowWaitFrame(int code) {
#if !defined(MODULE_ALONE)
    if (mWaitFrame != NULL) {
        mWaitFrame->SetCode(code);
    } else {
        mWaitFrame = new FrameNetWait(code);
    }
#endif
}

void SocketBase::CloseWaitFrame() {
    if (mWaitFrame != NULL) {
        mWaitFrame->mFlags |= kFrameNetWaitClosed;
        mWaitFrame = NULL;
    }
}
