// mpsPlayerServerSystem (server.rel, the network library): a player connection's
// states, from accepted through the key exchange to running.
// Functions are in the reverse of their address order (-inline deferred). Placeholder names.
// NONMATCHING: StateClientRun (the message's kind is in r3 in the original, r5 here),
// .data (padding only).
#include "types.h"
#define MPSCOMM_STATES_OUT_OF_CLASS
#include "game/mpsServerSystem.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
}

#pragma readonly_strings on

static inline void RunModule(mpsCommunicationModule* m) {
    (m->*m->mState)();
}

// Connected without ciphers.
// Identity inline: passing a value through it changes MWCC's register allocation (docs/permuter.md).
template <class T> static inline T ReadRef(T& v) { return v; }

// Just accepted: once the connection is up, start the handshake (or run).
void mpsPlayerServerSystem::StateClientConnected(u16 id) {
    mpsCommunicationModule* c = mClients[id];
    RunModule(c);
    if (c->mStatus == 2) {
        if (!mCiphers) {
            if (!mGame->OnClientReady(id)) {
                c->Close();
                return;
            }
            mClientStates[id] = &mpsPlayerServerSystem::StateClientPlain;
            return;
        }
        mClientStates[id] = &mpsPlayerServerSystem::StateClientAccept;
    }
}

// Waiting for the client's hello (0x34).
void mpsPlayerServerSystem::StateClientAccept(u16 id) {
    mpsCommunicationModule* c = mClients[id];
    RunModule(c);
    NetMessage* in = 0;
    u8 got = 0;
    in = c->Receive();
    if (in) {
        if (in->mSize >= 2) {
            u16 kind = *(u16*)in->mBegin;
            if (kind == 0x34) {
                u8 idle;
                if (mRekeyIdle) {
                    idle = 1;
                    mRekeying++;
                } else {
                    idle = 0;
                }
                if (!idle) {
                    mHelloSizes[id] = in->mSize - 2;
                    memcpy(mHellos[id], in->mBegin + 2, mHelloSizes[id]);
                    mClientStates[id] = &mpsPlayerServerSystem::StateClientHello;
                    c->Release();
                    return;
                }
                mRekeyWait[id] = 1;
                u32 len = mCipherBufferSize;
                if (!mCiphers->Accept(id, in->mBegin + 2, in->mSize - 2, mCipherBuffer, &len)) {
                    c->Release();
                    Disconnect(id);
                    return;
                }
                NetMessage* out = c->BeginSend();
                mpsWriteKind(out, 0x35);
                mpsWriteData(out, mCipherBuffer, len);
                c->Send();
                mClientStates[id] = &mpsPlayerServerSystem::StateClientEcho;
            } else if (kind != 2) {
                c->Release();
                Disconnect(id);
                return;
            }
            c->Release();
            got = 1;
        } else {
            c->Release();
            Disconnect(id);
            return;
        }
    }
    if (mTimeout) {
        if (got) {
            mTimer.Restart(id);
            return;
        }
        if (mTimer.Expired(id)) {
            Disconnect(id);
        }
    }
}

// Answers a hello kept while a rekey was going on.
void mpsPlayerServerSystem::StateClientHello(u16 id) {
    mpsCommunicationModule* c = mClients[id];
    u8 idle;
    if (mRekeyIdle) {
        idle = 1;
        mRekeying++;
    } else {
        idle = 0;
    }
    if (idle) {
        mRekeyWait[id] = 1;
        u32 len = mCipherBufferSize;
        if (!mCiphers->Accept(id, mHellos[id], mHelloSizes[id], mCipherBuffer, &len)) {
            Disconnect(id);
            return;
        }
        NetMessage* out = c->BeginSend();
        mpsWriteKind(out, 0x35);
        mpsWriteData(out, mCipherBuffer, len);
        c->Send();
        mClientStates[id] = &mpsPlayerServerSystem::StateClientEcho;
    }
}

// Waiting for the client to echo our key (0x36).
void mpsPlayerServerSystem::StateClientEcho(u16 id) {
    mpsCommunicationModule* c = mClients[id];
    RunModule(c);
    NetMessage* in = 0;
    u8 got = 0;
    in = c->Receive();
    if (in) {
        if (in->mSize >= 2) {
            u16 kind = *(u16*)in->mBegin;
            if (kind == 0x36) {
                if (!mCiphers->CheckEcho(id, in->mBegin + 2, in->mSize - 2)) {
                    c->Release();
                    Disconnect(id);
                    return;
                }
                mRekeying--;
                mRekeyWait[id] = 0;
                if (!mGame->OnClientReady(id)) {
                    c->Release();
                    Disconnect(id);
                    return;
                }
                mClientStates[id] = &mpsPlayerServerSystem::StateClientRun;
            } else if (kind != 2) {
                c->Release();
                Disconnect(id);
                return;
            }
            c->Release();
            got = 1;
        } else {
            c->Release();
            Disconnect(id);
            return;
        }
    }
    if (mTimeout) {
        if (got) {
            mTimer.Restart(id);
            return;
        }
        if (mTimer.Expired(id)) {
            Disconnect(id);
        }
    }
}

void mpsPlayerServerSystem::StateClientPlain(u16 id) {
    mpsCommunicationModule* c = mClients[id];
    RunModule(c);
    u8 got = 0;
    NetMessage* in;
    while ((in = c->Receive()) != 0) {
        if (in->mSize >= 2) {
            mReader.Attach(in->mBegin, in->mSize);
            mtStreamInputBuffer::sError = -1;
            mMessage->ReadFrom(&mReader);
            if (mtStreamInputBuffer::sError != -1) {
                mReader.Detach();
                c->Release();
                Disconnect(id);
                return;
            }
            mMessage->mFrom = id;
            mpsGameMessage* msg = ReadRef(mMessage);
            if (msg->mId != 0x41) {
                if (msg->mId != 2) {
                    mtStreamInputBuffer::sError = -1;
                    mGame->OnReceive(mMessage);
                    if (mtStreamInputBuffer::sError != -1) {
                        mReader.Detach();
                        c->Release();
                        Disconnect(id);
                        return;
                    }
                }
            } else {
                u16 from;
                msg->Reader()->Read(from);
                mMessage->EndRead();
                if (from < mMaxClients) {
                    Ack(from, msg->mFrom);
                } else {
                    Disconnect(msg->mFrom);
                }
            }
            mReader.Detach();
            c->Release();
            got = 1;
        } else {
            c->Release();
            Disconnect(id);
            return;
        }
    }
    if (mTimeout) {
        if (got) {
            mTimer.Restart(id);
            return;
        }
        if (mTimer.Expired(id)) {
            Disconnect(id);
        }
    }
}

// Connected and keyed: messages (0x30: encrypted) go to the game.
void mpsPlayerServerSystem::StateClientRun(u16 id) {
    mpsCommunicationModule* c = mClients[id];
    RunModule(c);
    u8 got = 0;
    NetMessage* in;
    while ((in = c->Receive()) != 0) {
        if (in->mSize >= 2) {
            u8* data = 0;
            u16 size = 0;
            if (*(u16*)in->mBegin == 0x30) {
                u32 len = mCipherBufferSize;
                if (!mCiphers->Decrypt(id, in->mBegin + 2, in->mSize - 2, mCipherBuffer, &len)) {
                    mReader.Detach();
                    c->Release();
                    Disconnect(id);
                    return;
                }
                data = mCipherBuffer;
                size = len;
            } else if (*(u16*)in->mBegin != 2) {
                if (!mCiphers->IsEncrypted(*(u16*)in->mBegin)) {
                    data = in->mBegin;
                    size = in->mSize;
                } else {
                    mReader.Detach();
                    c->Release();
                    Disconnect(id);
                    return;
                }
            }
            if (data) {
                mReader.Attach(data, size);
                mtStreamInputBuffer::sError = -1;
                mMessage->ReadFrom(&mReader);
                if (mtStreamInputBuffer::sError != -1) {
                    mReader.Detach();
                    c->Release();
                    Disconnect(id);
                    return;
                }
                mMessage->mFrom = id;
                mpsGameMessage* msg = mMessage;
                if (msg->mId != 0x41) {
                    if (msg->mId != 0x31) {
                        mtStreamInputBuffer::sError = -1;
                        mGame->OnReceive(mMessage);
                        if (mtStreamInputBuffer::sError != -1) {
                            mReader.Detach();
                            c->Release();
                            Disconnect(id);
                            return;
                        }
                    } else {
                        mtStreamInputBuffer* r = msg->Reader();
                        u16 len = r->mSize;
                        u8* key = r->mBuffer;
                        mCiphers->SetRecvKey(id, key, len);
                        mMessage->EndRead();
                    }
                } else {
                    u16 from;
                    msg->Reader()->Read(from);
                    mMessage->EndRead();
                    if (from < mMaxClients) {
                        Ack(from, msg->mFrom);
                    } else {
                        Disconnect(msg->mFrom);
                    }
                }
                mReader.Detach();
            }
            c->Release();
            got = 1;
        } else {
            c->Release();
            Disconnect(id);
            return;
        }
    }
    if (mTimeout) {
        if (got) {
            mTimer.Restart(id);
            return;
        }
        if (mTimer.Expired(id)) {
            Disconnect(id);
        }
    }
}
