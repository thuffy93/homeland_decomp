// The server's listen module and messages (mtStreamOutputBuffer.cpp).

extern "C" {
s16 tcp_accept(s16 socket, void* callback, int);
s16 tcp_bind(s16 socket, void* address, u16 port);
s16 tcp_listen(s16 socket, int, int, int, int, int);
}
u8 mpsRemoveListenCallback(s16 socket);
u8 mpsSetListenCallback(s16 socket, void* cb, void* ctx);
void* mpsGetListenDispatcher();

// ---- mpsListenModule -------------------------------------------------------

static inline void StopListening(mpsListenModule* l) {
    if (l->mSocket != -1) {
        if (l->mIdle) {
            tcp_abort(l->mSocket);
        } else {
            tcp_cancel(l->mSocket, 4);
            tcp_delete(l->mSocket);
        }
        mpsRemoveListenCallback(l->mSocket);
        l->mSocket = -1;
    }
    l->mListening = 0;
}

mpsCommunicationModule* mpsListenModule::Poll() {
    mpsCommunicationModule* session = 0;
    if (mAccepted >= 0) {
        if (mPool.mTop != -1) {
            session = mPool.Pop();
            session->Attach(mAccepted);
        } else {
            tcp_abort(mAccepted);
        }
        mAccepted = -4;
    }
    mIdle = 0;
    mError = tcp_accept(mSocket, mDispatcher, 0);
    if (mError != -1) {
        StopListening(this);
    }
    return session;
}

void mpsListenModule::AcceptCallback(s16 socket, u32* peer, s16 port, void* ctx) {
    mpsListenModule* l = (mpsListenModule*)ctx;
    if (l) {
        l->mAccepted = socket;
        l->mPeer[0] = peer[0];
        l->mPeer[1] = peer[1];
        l->mPeer[2] = peer[2];
        l->mPeer[3] = peer[3];
        l->mPeer[4] = peer[4];
        l->mPeerPort = port;
        l->mIdle = 1;
    }
}

void mpsListenModule::Release(mpsCommunicationModule* session) {
    session->Close();
    mPool.Push(session);
}

void mpsListenModule::Stop() {
    StopListening(this);
}

u8 mpsListenModule::Listen(const char* host, u16 port, u8 noDelay, u8 keepAlive) {
    if (mSocket != -1) {
        return 0;
    }
    struct {
        u32 mLength;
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
    mError = tcp_bind(mSocket, &address, port);
    if (mError != 0) {
        StopListening(this);
        return 0;
    }
    mError = tcp_listen(mSocket, 0, 0, 3, 0, 0);
    if (mError != 0) {
        StopListening(this);
        return 0;
    }
    mpsSetListenCallback(mSocket, (void*)AcceptCallback, this);
    mIdle = 1;
    mAccepted = -4;
    mPeerPort = 0;
    mListening = 1;
    return 1;
}

u8 mpsListenModule::Create(u16 count, u32 sendSize, u32 recvSize, u16 maxMessage) {
    if (!mPool.Create(count)) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        mpsCommunicationModule* s = new mpsCommunicationModule;
        if (!s) {
            return 0;
        }
        if (!s->Create(sendSize, recvSize, maxMessage)) {
            return 0;
        }
        mPool.Push(s);
    }
    mCount = count;
    mSocket = -1;
    mDispatcher = mpsGetListenDispatcher();
    mIdle = 1;
    mAccepted = -4;
    mPeerPort = 0;
    mListening = 0;
    mError = 0;
    return 1;
}

void mpsListenModule::Reserve(u16 count, u32 sendSize, u32 recvSize, u16 maxMessage) {
    mtStack<mpsCommunicationModule*>::Reserve(count);
    for (int i = 0; i < count; i++) {
        mtHeapReserve(sizeof(mpsCommunicationModule));
        mpsCommunicationModule::Reserve(sendSize, recvSize, maxMessage);
    }
}

mpsListenModule::~mpsListenModule() {
    StopListening(this);
    while (mPool.mTop != -1) {
        mpsCommunicationModule* s = mPool.Pop();
        if (s) {
            delete s;
        }
    }
}

mpsListenModule::mpsListenModule() {
    mCount = 0;
    mSocket = -1;
    mDispatcher = 0;
    mIdle = 1;
    mAccepted = -4;
    mPeerPort = 0;
    mListening = 0;
    mError = 0;
}

template class mtStack<mpsCommunicationModule*>;

// ---- mpsMessage --------------------------------------------------------------

void mpsMessage::Reset() {
    if (!mReading) {
        if (mWriting) {
            return;
        }
        mData = 0;
        mSize = 0;
        mReadPos = 0;
        mOutData = 0;
        mOutSize = 0;
        mLength = 0;
        mReader.Detach();
        mWriter.Detach();
    }
}

void mpsMessage::Finish() {
    if (mWriting) {
        mLength = mWriter.mPos;
        mWriter.Detach();
        mWriting = 0;
        mHasOutput = 1;
    }
}

mtStreamOutputBuffer* mpsMessage::Writer() {
    if (!mWriting) {
        mWriting = 1;
        if (mOutData) {
            mWriter.Attach(mOutData, mOutSize);
        } else {
            mWriter.Attach(mBuffer, mBufferSize);
        }
        mWriter.Seek(mLength, 2);
    }
    return &mWriter;
}

void mpsMessage::EndRead() {
    if (mReading) {
        mReadPos = mReader.mPos;
        mReader.Detach();
        mReading = 0;
    }
}

mtStreamInputBuffer* mpsMessage::Reader() {
    if (!mReading) {
        mReading = 1;
        mReader.Attach(mData, mSize);
        mReader.Seek(mReadPos, 2);
    }
    return &mReader;
}

void mpsMessage::WriteHeader(mtStreamOutputBuffer* out) {
    out->Write(mId);
}

u32 mpsMessage::HeaderSize() {
    return 2;
}

void mpsMessage::WriteTo(mtStreamOutputBuffer* out) {
    WriteHeader(out);
    if (mHasOutput) {
        if (mLength) {
            out->Write(mBuffer, mLength, 0, 2);
        }
    } else if (mSize) {
        out->Write(mData, mSize, 0, 2);
    }
}

void mpsMessage::ReadHeader(mtStreamInputBuffer* in) {
    in->Read(mId);
}

void mpsMessage::ReadFrom(mtStreamInputBuffer* in) {
    Clear();
    ReadHeader(in);
    mData = in->mBuffer + in->mPos;
    mSize = in->mSize - in->mPos;
    mLength = mSize;
}

void mpsMessage::Clear() {
    mId = 0;
    mHasOutput = 0;
    if (mReading) {
        mReading = 0;
    }
    if (mWriting) {
        mWriting = 0;
    }
    if (!mReading && !mWriting) {
        mData = 0;
        mSize = 0;
        mReadPos = 0;
        mOutData = 0;
        mOutSize = 0;
        mLength = 0;
        mReader.Detach();
        mWriter.Detach();
    }
}

u8 mpsMessage::Create(u32 capacity) {
    if (capacity) {
        mBuffer = (u8*)mtHeapAlloc(capacity);
        if (!mBuffer) {
            return 0;
        }
    }
    mBufferSize = capacity;
    return 1;
}

void mpsMessage::Reserve(u32 capacity) {
    if (capacity) {
        mtHeapReserve(capacity);
    }
}

mpsMessage::~mpsMessage() {
    if (mBuffer) {
        mtHeapFree(mBuffer);
        mBuffer = 0;
    }
}

mpsMessage::mpsMessage() {
    mId = 0;
    mHasOutput = 0;
    mData = 0;
    mSize = 0;
    mReadPos = 0;
    mReading = 0;
    mBuffer = 0;
    mBufferSize = 0;
    mOutData = 0;
    mOutSize = 0;
    mLength = 0;
    mWriting = 0;
    Clear();
}
