// mpsCommunicationModule (mtStreamOutputBuffer.cpp): a TCP session over the
// main.dol TCP stack, run as a state machine (mState; Run polls mSubState and
// the transfers).

extern "C" {
s64 OSGetTime();
void OSYieldThread();
s16 tcp_create();
s16 tcp_connect(s16 socket, void* address, u16 port, int flags);
s16 tcp_send(s16 socket, void* callback, int count, void* buffers);
s16 tcp_receive(s16 socket, void* callback, s16 size, void* buffer);
s16 tcp_cancel(s16 socket, int which);
s16 tcp_abort(s16 socket);
s16 tcp_delete(s16 socket);
s16 fn_8009E4F0(s16 socket, int option, void* value);   // set an option
s16 fn_8009E628(s16 socket, s16* state, int, int, int); // the state
s16 fn_8009E6CC(s16 socket, void* local, u16* localPort, void* remote, u16* remotePort);
}
#define OS_TIMER_CLOCK (*(u32*)0x800000F8 / 4)

// (A message of the kind given.)
extern "C" void fn_3_ABAB4(NetMessage* msg, int kind);

#ifndef MODULE_SERVER
// Sends a keepalive every mKeepAlive seconds.
void mpsCommunicationModule::Ping() {
    s64 now = OSGetTime();
    if (now / OS_TIMER_CLOCK - mLastPing / OS_TIMER_CLOCK >= (s64)mKeepAlive) {
        fn_3_ABAB4(mOut.Begin(2), 2);
        mOut.Send();
        mLastPing = now;
    }
}

void mpsCommunicationModule::SetKeepAlive(u32 seconds) {
    mKeepAlive = seconds;
    if (seconds) {
        mSubState = &mpsCommunicationModule::Ping;
        return;
    }
    mSubState = &mpsCommunicationModule::Idle;
}
#endif

// Counts traffic in the history slot for this second.
inline void mpsCommunicationModule::Count(u32 sent, u32 received) {
    u32 second = OSGetTime() / OS_TIMER_CLOCK;
    u32 slot = second % mTrafficSize;
    if (slot != mTrafficIndex || second != mTrafficTimes[slot]) {
        u32 gap = second - mTrafficTimes[mTrafficIndex];
        if (gap != 1) {
            if (gap < mTrafficSize) {
                u32 last = mTrafficSize - 1;
                u32 next = (mTrafficIndex + 1) & ((s32)((mTrafficIndex - last) | (last - mTrafficIndex)) >> 31);
                if (slot < next) {
                    memset(&mTraffic[next], 0, (mTrafficSize - next) * 8);
                    next = 0;
                }
                memset(&mTraffic[next], 0, (slot - next) * 8);
            } else {
                memset(mTraffic, 0, mTrafficSize * 8);
            }
        }
        mTrafficTimes[slot] = second;
        mTraffic[slot].mSent = sent;
        mTraffic[slot].mReceived = received;
        mTrafficIndex = slot;
    } else {
        mTraffic[slot].mSent += sent;
        mTraffic[slot].mReceived += received;
    }
}

// Takes in what arrived and starts the next receive.
u8 mpsCommunicationModule::PollReceive() {
    if (!mReceiveIdle) {
        return 1;
    }
    s16 result = mReceiveResult;
    if (result >= 0) {
        mError = 0;
        Count(0, mReceiveResult);
        if (mReceiveResult) {
            mIn.mTail += mReceiveResult;
            if (mIn.mSize <= mIn.mTail) {
                mIn.mTail -= mIn.mSize;
            }
            mReceiveResult = 0;
        }
        u32 room;
        if (mIn.mHead <= mIn.mTail) {
            if (mIn.mHead) {
                room = mIn.mSize - mIn.mTail;
            } else {
                room = mIn.mSize - mIn.mTail - 1;
            }
        } else {
            room = mIn.mHead - mIn.mTail - 1;
        }
        if (room > 0x2000) {
            room = 0x2000;
        }
        if (room) {
            mReceiveIdle = 0;
            mError = tcp_receive(mSocket, mReceiveCallback, room, mIn.mData + mIn.mTail);
            if (mError == -1) {
                mError = 0;
                return 1;
            }
            mStatus = 0;
            mState = &mpsCommunicationModule::Idle;
            mSubState = &mpsCommunicationModule::Idle;
            return 0;
        }
        if (mCallback) {
            mCallback(0, mCallbackContext, 1);
        }
        return 1;
    }
    mError = result;
    mStatus = 0;
    mState = &mpsCommunicationModule::Idle;
    mSubState = &mpsCommunicationModule::Idle;
    return 0;
}

static void ReceiveDoneCallback(s16 result, int unused, void* ctx) {
    mpsCommunicationModule* m = (mpsCommunicationModule*)ctx;
    if (m) {
        m->mReceiveResult = result;
        m->mReceiveIdle = 1;
    }
}

// Starts sending what is buffered.
void mpsCommunicationModule::PollSend() {
    if (!mSendIdle) {
        return;
    }
    u32 sent = mSending;
    if (sent) {
        if (mSendResult == 0) {
            Count(sent, 0);
            mOut.mSent += mSending;
            if (mOut.mSize <= mOut.mSent) {
                mOut.mSent -= mOut.mSize;
            }
        } else {
            mStatus = 0;
            mState = &mpsCommunicationModule::Idle;
            mSubState = &mpsCommunicationModule::Idle;
            return;
        }
    }
    u32 n;
    if (mOut.mSent <= mOut.mEnd) {
        n = mOut.mEnd - mOut.mSent;
    } else {
        n = mOut.mSize - mOut.mSent;
    }
    if (n > 0x2000) {
        n = 0x2000;
    }
    if (n) {
        mSending = n;
        mSendIdle = 0;
        struct {
            s16 size;
            u8* data;
        } buffer;
        buffer.size = n;
        buffer.data = mOut.mData + mOut.mSent;
        mError = tcp_send(mSocket, mSendCallback, 1, &buffer);
        if (mError != -1) {
            mStatus = 0;
            mState = &mpsCommunicationModule::Idle;
            mSubState = &mpsCommunicationModule::Idle;
        }
    } else {
        mSending = 0;
    }
}

static void SendDoneCallback(s16 result, int unused, void* ctx) {
    mpsCommunicationModule* m = (mpsCommunicationModule*)ctx;
    if (m) {
        m->mSendResult = result;
        m->mSendIdle = 1;
    }
}

void mpsCommunicationModule::Run() {
    (this->*mSubState)();
    if (PollReceive()) {
        PollSend();
    }
}

void mpsCommunicationModule::SetCallback(int kind, void* cb, void* ctx) {
    if (kind == 0) {
        mOut.SetCallback(cb, ctx);
        return;
    }
    mCallback = (void (*)(int, void*, int))cb;
    mCallbackContext = ctx;
}

// Waits for the connection.
void mpsCommunicationModule::Connecting() {
    OSYieldThread();
    s16 state;
    mError = fn_8009E628(mSocket, &state, 0, 0, 0);
    if (mError != 0) {
        mStatus = 0;
        mState = &mpsCommunicationModule::Idle;
        mSubState = &mpsCommunicationModule::Idle;
        return;
    }
    switch (state) {
    case 4:
        break;
    case 2:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return;
    default:
        mError = -0xB;
        mStatus = 0;
        mState = &mpsCommunicationModule::Idle;
        mSubState = &mpsCommunicationModule::Idle;
        return;
    }
    struct {
        u32 unk0;
        u32 mAddress;
    } local, remote;
    u16 localPort;
    u16 remotePort;
    fn_8009E6CC(mSocket, &local, &localPort, &remote, &remotePort);
    mRemoteAddress = local.mAddress;
    mRemotePort = localPort;
    mLocalAddress = remote.mAddress;
    mLocalPort = remotePort;
    mState = &mpsCommunicationModule::Run;
    mStatus = 2;
}

extern "C" {
void fn_3_A9768(s16 socket);
void fn_3_A988C(s16 socket, void (*cb)(s16, int, void*), void* ctx);
void fn_3_A99D0(s16 socket);
void fn_3_A9AF4(s16 socket, void (*cb)(s16, int, void*), void* ctx, void* state);
u8 fn_3_A9C38(const char* host, void* address);
}

void mpsCommunicationModule::Close() {
    if (mSocket != -1) {
        s16 state;
        if (fn_8009E628(mSocket, &state, 0, 0, 0) == 0) {
            if (state != -1) {
                tcp_cancel(mSocket, 1);
                tcp_cancel(mSocket, 2);
                tcp_abort(mSocket);
            } else {
                tcp_delete(mSocket);
            }
        }
        fn_3_A99D0(mSocket);
        fn_3_A9768(mSocket);
        mSocket = -1;
    }
    mStatus = 0;
    mError = 0;
    mRemoteAddress = 0;
    mRemotePort = 0;
    mLocalAddress = 0;
    mLocalPort = 0;
    mSendIdle = 1;
    mSendResult = 0;
    mSending = 0;
    mReceiveIdle = 1;
    mReceiveResult = 0;
    mKeepAlive = 0;
    mLastPing = 0;
    mOut.Reset(0);
    mIn.Reset();
    for (u16 i = 0; i < mTrafficSize; i++) {
        mTrafficTimes[i] = 0;
        memset(&mTraffic[i], 0, 8);
    }
    mTrafficIndex = 0;
    mState = &mpsCommunicationModule::Idle;
    mSubState = &mpsCommunicationModule::Idle;
}

u8 mpsCommunicationModule::Connect(const char* host, u16 port, u8 noDelay, u8 keepAlive) {
    Close();
    struct {
        u32 unk0;
        u32 mAddress;
    } address;
    if (!fn_3_A9C38(host, &address)) {
        return 0;
    }
    mError = tcp_create();
    if (mError < 0) {
        return 0;
    }
    mSocket = mError;
    if (noDelay) {
        int on = 1;
        mError = fn_8009E4F0(mSocket, 0x2008, &on);
        if (mError != 0) {
            return 0;
        }
    }
    if (keepAlive) {
        int on = 1;
        mError = fn_8009E4F0(mSocket, 0x2001, &on);
        if (mError != 0) {
            return 0;
        }
    }
    mLocalAddress = address.mAddress;
    mLocalPort = port;
    mError = tcp_connect(mSocket, &address, port, 0);
    if (mError != 0) {
        return 0;
    }
    mLastPing = OSGetTime();
    mState = &mpsCommunicationModule::Connecting;
    fn_3_A9AF4(mSocket, SendDoneCallback, this, 0);
    fn_3_A988C(mSocket, ReceiveDoneCallback, this);
    mStatus = 1;
    return 1;
}

u8 mpsCommunicationModule::Create(u32 sendSize, u32 recvSize, u16 port) {
    if (!sendSize || !recvSize) {
        return 0;
    }
    if (!mOut.Create(sendSize, port) || !mIn.Create(recvSize, port)) {
        return 0;
    }
    mTrafficSize = 300;
    mTrafficTimes = (u32*)mtHeapAlloc(mTrafficSize * 4);
    mTraffic = (mpsTraffic*)mtHeapAlloc(mTrafficSize * 8);
    if (!mTrafficTimes || !mTraffic) {
        return 0;
    }
    mPort = port;
    Close();
    return 1;
}

void mpsCommunicationModule::Reserve(u32 sendSize, u32 recvSize, u16 port) {
    if (!sendSize || !recvSize) {
        return;
    }
    mpsSendBuffer::Reserve(sendSize, port);
    mpsReceiveBuffer::Reserve(recvSize, port);
    mtHeapReserve(300 * 4);
    mtHeapReserve(300 * 8);
}

mpsCommunicationModule::~mpsCommunicationModule() {
    Close();
    if (mTrafficTimes) {
        mtHeapFree(mTrafficTimes);
        mTrafficTimes = 0;
    }
    if (mTraffic) {
        mtHeapFree(mTraffic);
        mTraffic = 0;
    }
}

extern "C" {
void* fn_3_AAF1C();
void* fn_3_AAED8();
}

mpsCommunicationModule::mpsCommunicationModule() {
    mSocket = -1;
    mPort = 0;
    mStatus = 0;
    mError = 0;
    mRemoteAddress = 0;
    mRemotePort = 0;
    mLocalAddress = 0;
    mLocalPort = 0;
    mSendIdle = 1;
    mSendResult = 0;
    mSending = 0;
    mB4 = 1;
    mReceiveIdle = 1;
    mReceiveResult = 0;
    mSendCallback = 0;
    mReceiveCallback = 0;
    mCallback = 0;
    mCallbackContext = 0;
    mKeepAlive = 0;
    mLastPing = 0;
    mTrafficSize = 0;
    mTrafficTimes = 0;
    mTraffic = 0;
    mTrafficIndex = 0;
    mState = &mpsCommunicationModule::Idle;
    mSubState = &mpsCommunicationModule::Idle;
    mSendCallback = fn_3_AAF1C();
    mReceiveCallback = fn_3_AAED8();
}
