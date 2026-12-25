// mpsPlayerServerSystem (server.rel, the network library): the master-server
// link's states, from connecting through the key exchange to running.
// Functions are in the reverse of their address order (-inline deferred). Placeholder names.
#include "types.h"
#define MPSCOMM_STATES_OUT_OF_CLASS
#include "game/mpsServerSystem.h"

#pragma readonly_strings on

static inline void RunModule(mpsCommunicationModule* m) {
    (m->*m->mState)();
}

static inline mpsMessage* NewLinkMessage(mpsUniMessageFactory<mpsMessage>& f) { return f.Create(0); }

void mpsPlayerServerSystem::StateLinkConnecting() {
    RunModule(&mLink);
    switch (mLink.mStatus) {
    case 2:
        if (!mLinkCipher) {
            mGame->OnLinkUp();
            if (mKeepAlive) {
                mTimer.Set(mKeepAliveTimer, mKeepAlive, 1);
            }
            mState = &mpsPlayerServerSystem::StateLinkPlain;
            return;
        }
        mState = &mpsPlayerServerSystem::StateLinkHello;
        return;
    case 0:
        mGame->OnLinkDown();
        mState = &mpsPlayerServerSystem::StateNone;
        break;
    case 1:
        return;
    }
}

// Sends our hello (0x34).
void mpsPlayerServerSystem::StateLinkHello() {
    u32 len = mLinkBufferSize;
    if (!mLinkCipher->MakeHello(mLinkBuffer, &len)) {
        Disconnect();
        return;
    }
    NetMessage* out = mLink.BeginSend();
    mpsWriteKind(out, 0x34);
    mpsWriteData(out, mLinkBuffer, len);
    mLink.Send();
    mState = &mpsPlayerServerSystem::StateLinkAnswer;
}

// Waiting for the server's answer to our hello (0x35); echoes it (0x36).
void mpsPlayerServerSystem::StateLinkAnswer() {
    RunModule(&mLink);
    NetMessage* in = 0;
    in = mLink.Receive();
    if (in) {
        if (in->mSize >= 2) {
            u16 kind = *(u16*)in->mBegin;
            if (kind == 0x35) {
                u32 len = mLinkBufferSize;
                if (!mLinkCipher->Respond(in->mBegin + 2, in->mSize - 2, mLinkBuffer, &len)) {
                    mLink.Release();
                    Disconnect();
                    return;
                }
                NetMessage* out = mLink.BeginSend();
                mpsWriteKind(out, 0x36);
                mpsWriteData(out, mLinkBuffer, len);
                mLink.Send();
                mGame->OnLinkUp();
                if (mKeepAlive) {
                    mTimer.Set(mKeepAliveTimer, mKeepAlive, 1);
                }
                mState = &mpsPlayerServerSystem::StateLinkRun;
            } else if (kind != 2) {
                mLink.Release();
                Disconnect();
                return;
            }
            mLink.Release();
        } else {
            mLink.Release();
            Disconnect();
            return;
        }
    }
}

void mpsPlayerServerSystem::StateLinkPlain() {
    RunModule(&mLink);
    NetMessage* in;
    while ((in = Recv(&mLink)) != 0) {
        if (in->mSize >= 2) {
            mLinkReader.Attach(in->mBegin, in->mSize);
            mtStreamInputBuffer::sError = -1;
            mLinkMessage.ReadFrom(&mLinkReader);
            if (mtStreamInputBuffer::sError != -1) {
                mLinkReader.Detach();
                mLink.Release();
                Disconnect();
                return;
            }
            mtStreamInputBuffer::sError = -1;
            mGame->OnSystemMessage(&mLinkMessage);
            if (mtStreamInputBuffer::sError != -1) {
                mLinkReader.Detach();
                mLink.Release();
                Disconnect();
                return;
            }
            mLinkReader.Detach();
            mLink.Release();
        } else {
            mLink.Release();
            Disconnect();
            return;
        }
    }
    if (mKeepAlive && mTimer.Expired(mKeepAliveTimer)) {
        mpsMessage* msg = NewLinkMessage(mLinkMessages);
        msg->mId = 2;
        SendLinkMessage(this, msg);
        mLinkMessages.Release(msg);
    }
}

void mpsPlayerServerSystem::StateLinkRun() {
    RunModule(&mLink);
    NetMessage* in;
    while ((in = Recv(&mLink)) != 0) {
        if (in->mSize >= 2) {
            u8* data;
            u16 size;
            if (*(u16*)in->mBegin == 0x30) {
                u32 len = mLinkBufferSize;
                if (!mLinkCipher->Decrypt(in->mBegin + 2, in->mSize - 2, mLinkBuffer, &len)) {
                    mLink.Release();
                    Disconnect();
                    return;
                }
                data = mLinkBuffer;
                size = len;
            } else if (!LinkEncrypted(*(u16*)in->mBegin)) {
                data = in->mBegin;
                size = in->mSize;
            } else {
                mLink.Release();
                Disconnect();
                return;
            }
            mLinkReader.Attach(data, size);
            mtStreamInputBuffer::sError = -1;
            mLinkMessage.ReadFrom(&mLinkReader);
            if (mtStreamInputBuffer::sError != -1) {
                mLinkReader.Detach();
                mLink.Release();
                Disconnect();
                return;
            }
            if (mLinkMessage.mId != 0x31) {
                mtStreamInputBuffer::sError = -1;
                mGame->OnSystemMessage(&mLinkMessage);
                if (mtStreamInputBuffer::sError != -1) {
                    mLinkReader.Detach();
                    mLink.Release();
                    Disconnect();
                    return;
                }
            } else {
                mtStreamInputBuffer* r = mLinkMessage.Reader();
                mLinkCipher->SetRecvKey(r->mBuffer, r->mSize);
                mLinkMessage.EndRead();
            }
            mLinkReader.Detach();
            mLink.Release();
        } else {
            mLink.Release();
            Disconnect();
            return;
        }
    }
    if (mKeepAlive && mTimer.Expired(mKeepAliveTimer)) {
        mpsMessage* msg = mLinkMessages.Create(0);
        msg->mId = 2;
        SendLinkMessage(this, msg);
        mLinkMessages.Release(msg);
    }
}
