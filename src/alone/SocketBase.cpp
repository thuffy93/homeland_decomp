#include "game/SocketBase.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);

extern const u8 kFrameNetWaitError;
extern const u8 kFrameNetWaitClosed;
const u8 kFrameNetWaitError = 0x20;
const u8 kFrameNetWaitClosed = 0x40;

s16 gSocketErrorDelay = 30;

SocketBase::SocketBase(int errorCode) {
    mErrorFrame = NULL;
    mErrorDelay = 0;
    mErrorCode = errorCode;
    mWaitFrame = NULL;
    mConnectFlag = 0;
}

SocketBase::~SocketBase() {
    mConnectFlag = 0;
    Unk3744();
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
    sprintf(host, "%d.%d.%d.%d", (ip & 0xFF000000) >> 24, (ip & 0xFF0000) >> 16, (ip & 0xFF00) >> 8, ip & 0xFF);
    Connect(a, b, host, d);
}

void SocketBase::ConnectToAlt(int a, int b, u32 ip, int d) {
    char host[16];
    mConnectFlag = 1;
    sprintf(host, "%d.%d.%d.%d", (ip & 0xFF000000) >> 24, (ip & 0xFF0000) >> 16, (ip & 0xFF00) >> 8, ip & 0xFF);
    Connect(a, b, host, d);
}

void SocketBase::Unk3744() {}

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

void SocketBase::Unk3818() {}

void SocketBase::CloseWaitFrame() {
    if (mWaitFrame != NULL) {
        mWaitFrame->mFlags |= kFrameNetWaitClosed;
        mWaitFrame = NULL;
    }
}
