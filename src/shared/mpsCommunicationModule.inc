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

u8 mpsWriteKind(NetMessage* msg, u16 kind);
void* mpsGetReceiveDispatcher();
void* mpsGetSendDispatcher();

// Sends a keepalive every mKeepAlive seconds.
void mpsCommunicationModule::Ping() {
    s64 now = OSGetTime();
    if (now / OS_TIMER_CLOCK - mLastPing / OS_TIMER_CLOCK >= (s64)mKeepAlive) {
        mpsWriteKind(mOut.Begin(2), 2);
        mOut.Send();
        mLastPing = now;
    }
}

#ifndef MODULE_SERVER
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
    int slot = second % mTrafficSize;
    if (slot != mTrafficIndex || second != mTrafficTimes[slot]) {
        u32 gap = second - mTrafficTimes[mTrafficIndex];
        if (gap != 1) {
            if (gap < mTrafficSize) {
                int last = mTrafficSize - 1;
                int next = (mTrafficIndex + 1) & ((s32)((mTrafficIndex - last) | (last - mTrafficIndex)) >> 31);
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
    case 4: {
        struct {
            u32 unk0;
            u32 mAddress;
            u8 unk8[0xC];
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
        break;
    }
    case 2:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    default:
        mError = -0xB;
        mStatus = 0;
        mState = &mpsCommunicationModule::Idle;
        mSubState = &mpsCommunicationModule::Idle;
        break;
    }
}

u8 mpsRemoveReceiveCallback(s16 socket);
u8 mpsSetReceiveCallback(s16 socket, void* cb, void* ctx);
u8 mpsRemoveSendCallback(s16 socket);
u8 mpsSetSendCallback(s16 socket, void* cb, void* ctx);
u8 mpsResolve(const char* host, void* out);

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
        mpsRemoveSendCallback(mSocket);
        mpsRemoveReceiveCallback(mSocket);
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

#ifdef MODULE_SERVER
// Takes over an accepted connection.
void mpsCommunicationModule::Attach(s16 socket) {
    if (socket != -1) {
        Close();
        mSocket = socket;
        mLastPing = OSGetTime();
        mState = &mpsCommunicationModule::Connecting;
        mpsSetSendCallback(mSocket, (void*)SendDoneCallback, this);
        mpsSetReceiveCallback(mSocket, (void*)ReceiveDoneCallback, this);
        mStatus = 1;
    }
}
#endif

u8 mpsCommunicationModule::Connect(const char* host, u16 port, u8 noDelay, u8 keepAlive) {
    Close();
    struct {
        u32 unk0;
        u32 mAddress;
    } address;
    if (!mpsResolve(host, &address)) {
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
    mpsSetSendCallback(mSocket, (void*)SendDoneCallback, this);
    mpsSetReceiveCallback(mSocket, (void*)ReceiveDoneCallback, this);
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
    mSendCallback = mpsGetSendDispatcher();
    mReceiveCallback = mpsGetReceiveDispatcher();
}

// ---- mpsReceiveBuffer ------------------------------------------------------

u8 mpsReceiveBuffer::Release() {
    if (!mHolding) {
        return 0;
    }
    if (!mWrapped) {
        mHead += mMessageLength;
        if (mHead == mSize) {
            mHead = 0;
        }
    } else {
        mHead += mMessageLength;
        mHead -= mSize;
        mWrapped = 0;
    }
    mHaveLength = 0;
    mHolding = 0;
    return 1;
}

NetMessage* mpsReceiveBuffer::Receive() {
    if (mHolding) {
        return 0;
    }
    if (!mHaveLength) {
        u32 head = mHead;
        u32 tail = mTail;
        if ((head < tail && tail < head + 2) || (tail < head && tail + mSize < head + 2)) {
            return 0;
        }
        if (head + 2 <= mSize) {
            mMessageLength = *(u16*)(mData + head);
            mHead += 2;
            if (mHead == mSize) {
                mHead = 0;
            }
        } else {
            mLengthBytes[0] = mData[mSize - 1];
            mLengthBytes[1] = mData[0];
            mMessageLength = *(u16*)mLengthBytes;
            mHead = 1;
        }
        mMessageStart = mHead;
        mHaveLength = 1;
    }
    u16 length = mMessageLength;
    u16 max;
    if (length == 0 || (max = mMaxMessage) < length) {
        mClosed = 1;
        return 0;
    }
    u32 start = mMessageStart;
    u32 tail = mTail;
    if (start == tail || (start < tail && tail < start + length) || (tail < start && tail + mSize < start + length)) {
        return 0;
    }
    u32 size = mSize;
    if (start + length <= size) {
        mMessage.mBegin = mData + start;
        mMessage.mCur = mMessage.mBegin;
        mMessage.mSize = mMessageLength;
    } else {
        if (max < length) {
            return 0;
        }
        u32 first = size - start;
        memcpy(mScratch, mData + start, first);
        memcpy(mScratch + first, mData, mMessageLength - first);
        mMessage.mBegin = mScratch;
        mMessage.mCur = mScratch;
        mMessage.mSize = mMessageLength;
        mWrapped = 1;
    }
    mHolding = 1;
    return &mMessage;
}

void mpsReceiveBuffer::Reset() {
    mHead = 0;
    mTail = 0;
    mMessageStart = 0;
    mMessageLength = 0;
    mHaveLength = 0;
    mHolding = 0;
}

u8 mpsReceiveBuffer::Create(u32 size, u16 maxMessage) {
    if (!size) {
        return 0;
    }
    mData = (u8*)mtHeapAlloc(size);
    if (!mData) {
        return 0;
    }
    mSize = size;
    mScratch = (u8*)mtHeapAlloc(maxMessage);
    if (!mScratch) {
        mtHeapFree(mData);
        mData = 0;
        mSize = 0;
        return 0;
    }
    mMaxMessage = maxMessage;
    mHead = 0;
    mTail = 0;
    mMessageStart = 0;
    mMessageLength = 0;
    mHaveLength = 0;
    mHolding = 0;
    return 1;
}

void mpsReceiveBuffer::Reserve(u32 size, u16 maxMessage) {
    if (size) {
        mtHeapReserve(size);
        mtHeapReserve(maxMessage);
    }
}

mpsReceiveBuffer::~mpsReceiveBuffer() {
    if (mData) {
        mtHeapFree(mData);
        mData = 0;
    }
    if (mScratch) {
        mtHeapFree(mScratch);
        mScratch = 0;
    }
}

mpsReceiveBuffer::mpsReceiveBuffer() {
    mSize = 0;
    mData = 0;
    mMaxMessage = 0;
    mScratch = 0;
    mWrapped = 0;
    mHead = 0;
    mTail = 0;
    mMessageStart = 0;
    mMessageLength = 0;
    mHaveLength = 0;
    mHolding = 0;
    mClosed = 0;
}

// ---- mpsSendBuffer ---------------------------------------------------------

u8 mpsSendBuffer::Send() {
    if (!mBuilding) {
        return 0;
    }
    u8 ok = 1;
    u16 length = mMessage.mCur - mMessage.mBegin;
    if (!mInScratch) {
        *(u16*)(mData + mEnd) = length;
        mEnd += 2;
        mEnd += length;
        if (mEnd == mSize) {
            mEnd = 0;
        }
    } else {
        u32 total = length + 2;
        *(u16*)mScratch = length;
        if (mCallback) {
            int tries = 1;
            while (Room() < total) {
                if (!mCallback(&mMessage, mCallbackContext, tries++)) {
                    break;
                }
                OSYieldThread();
            }
        }
        if (total <= Room()) {
            u32 end = mEnd;
            u32 first = mSize - end;
            if (total <= first) {
                memcpy(mData + end, mScratch, total);
                mEnd += total;
                if (mEnd == mSize) {
                    mEnd = 0;
                }
            } else {
                memcpy(mData + end, mScratch, first);
                mEnd = total - first;
                memcpy(mData, mScratch + first, (u16)mEnd);
            }
        } else {
            ok = 0;
        }
        mInScratch = 0;
    }
    mBuilding = 0;
    return ok;
}

NetMessage* mpsSendBuffer::Begin(u16 size) {
    if (mBuilding) {
        return 0;
    }
    u16 total = size + 2;
    if (mSize < size || mMaxMessage < total) {
        return 0;
    }
    u32 room = mSent - mEnd - 1;
    if (mSent <= mEnd) {
        room = mSize - (mEnd - mSent) - 1;
    }
    if (total <= room && total <= mSize - mEnd) {
        mMessage.mBegin = mData + (mEnd + 2);
        mMessage.mCur = mMessage.mBegin;
        mMessage.mSize = size;
    } else {
        mMessage.mBegin = mScratch + 2;
        mMessage.mCur = mMessage.mBegin;
        mMessage.mSize = size;
        mInScratch = 1;
    }
    mBuilding = 1;
    return &mMessage;
}

void mpsSendBuffer::SetCallback(void* cb, void* ctx) {
    mCallback = (WaitCallback)cb;
    mCallbackContext = ctx;
}

void mpsSendBuffer::Reset(int mode) {
    mSent = 0;
    mEnd = 0;
    mBuilding = 0;
}

u8 mpsSendBuffer::Create(u32 size, u16 maxMessage) {
    if (!size) {
        return 0;
    }
    if (maxMessage > 0xFFFD) {
        return 0;
    }
    mData = (u8*)mtHeapAlloc(size);
    if (!mData) {
        return 0;
    }
    mSize = size;
    u32 total = maxMessage + 2;
    mScratch = (u8*)mtHeapAlloc(total);
    if (!mScratch) {
        mtHeapFree(mData);
        mData = 0;
        mSize = 0;
        return 0;
    }
    mMaxMessage = total;
    mSent = 0;
    mEnd = 0;
    mBuilding = 0;
    return 1;
}

void mpsSendBuffer::Reserve(u32 size, u16 maxMessage) {
    if (size) {
        if (maxMessage > 0xFFFD) {
        } else {
            mtHeapReserve(size);
            mtHeapReserve(maxMessage + 2);
        }
    }
}

mpsSendBuffer::~mpsSendBuffer() {
    if (mData) {
        mtHeapFree(mData);
        mData = 0;
    }
    if (mScratch) {
        mtHeapFree(mScratch);
        mScratch = 0;
    }
}

mpsSendBuffer::mpsSendBuffer() {
    mSize = 0;
    mData = 0;
    mMaxMessage = 0;
    mScratch = 0;
    mInScratch = 0;
    mSent = 0;
    mEnd = 0;
    mBuilding = 0;
    mCallback = 0;
    mCallbackContext = 0;
}
