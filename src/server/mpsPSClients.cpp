// mpsPlayerServerSystem (server.rel, the network library): sending to the players,
// the announcements they owe an answer to, and closing their connections.
// Functions are in the reverse of their address order (-inline deferred). Placeholder names.
#include "types.h"
#define MPSCOMM_STOP_DECL_ONLY
#include "game/mpsServerSystem.h"

#pragma readonly_strings on

static inline u32 ReceiveRoom(mpsReceiveBuffer* in) {
    if (in->mHead <= in->mTail) {
        return in->mSize - (in->mTail - in->mHead) - 1;
    }
    return in->mHead - in->mTail - 1;
}

static inline void RunModule(mpsCommunicationModule* m) {
    (m->*m->mState)();
}

static inline mpsGameMessage* CreateGameMessage(mpsMessageFactory* factory) {
    return (mpsGameMessage*)factory->Create(0);
}

extern "C" void MpsDisconnectClient(mpsPlayerServerSystem* sys, u16 id) {
    if (id < sys->mMaxClients) {
        mpsCommunicationModule* c = sys->mClients[id];
        if (c) {
            c->Close();
        }
    }
}

extern "C" void MpsDisconnectAllClients(mpsPlayerServerSystem* sys) {
    for (u16 i = 0; i < sys->mMaxClients; i++) {
        mpsCommunicationModule* c = sys->mClients[i];
        if (c) {
            c->Close();
        }
    }
}

extern "C" u8 MpsGetClientAddress(mpsPlayerServerSystem* sys, u16 id, u32* address, u16* port) {
    if (id < sys->mMaxClients && sys->mClients[id]) {
        *address = sys->mClients[id]->mRemoteAddress;
        *port = sys->mClients[id]->mRemotePort;
        return 1;
    }
    return 0;
}

void mpsPlayerServerSystem::Announce(u16 id) {
    mpsGameMessage* msg = CreateGameMessage(mMessages);
    if (!msg) {
        mFree.Push(id);
        return;
    }
    msg->mId = 0x40;
    u8 none = 1;
    msg->mFrom = id;
    for (u16 i = 0; i < mMaxClients; i++) {
        if (i != id) {
            mpsCommunicationModule* c = mClients[i];
            if (c && c->mStatus == 2 &&
                (mClientStates[i] == &mpsPlayerServerSystem::StateClientPlain ||
                 mClientStates[i] == &mpsPlayerServerSystem::StateClientRun)) {
                Broadcast(&i, 1, msg);
                none = 0;
                mPending[id][i] = 1;
            }
        }
    }
    mMessages->Release(msg);
    if (none) {
        mFree.Push(id);
    }
}

void mpsPlayerServerSystem::Ack(u16 id, u16 from) {
    u8* p = mPending[id];
    p[from] = 0;
    for (u16 i = 0; i < mMaxClients; i++, p++) {
        if (*p) {
            return;
        }
    }
    mFree.Push(id);
}

void mpsPlayerServerSystem::Acked(u16 id) {
    for (u16 i = 0; i < mMaxClients; i++) {
        if (mPending[i][id]) {
            Release(i, id);
        }
    }
}

void mpsPlayerServerSystem::Broadcast(u16* ids, u16 count, mpsMessage* msg) {
    mWriter.mPos = 0;
    msg->WriteTo(&mWriter);
    u8* data;
    u16 size;
    if (mCiphers && mCiphers->IsEncrypted((u16)msg->mId)) {
        u8* buf = mCipherBuffer;
        *(u16*)buf = ((mpsGameMessage*)msg)->mFrom;
        *(u16*)(buf + 2) = 0x30;
        u32 len = mCipherBufferSize - 4;
        if (!mCiphers->Encrypt(0, mBuffer, mWriter.Size(), buf + 4, &len)) {
            return;
        }
        data = mCipherBuffer;
        size = len + 4;
    } else {
        data = mBuffer;
        size = mWriter.mPos;
    }
    for (u16 i = 0; i < count; i++) {
        u16 id = ids[i];
        if (id < mMaxClients) {
            if (mClients[id]) {
                mpsCommunicationModule* c = mClients[id];
                mpsWriteData(c->BeginSend(), data, size);
                c->Send();
            }
        }
    }
}

void mpsPlayerServerSystem::ListReady(u16* ids, u16* count) {
    *count = 0;
    for (u16 i = 0; i < mMaxClients; i++) {
        if (mClientStates[i] == &mpsPlayerServerSystem::StateClientRun) {
            ids[(*count)++] = i;
        }
    }
}

void mpsPlayerServerSystem::RunClient(u16 id) {
    if (id < mMaxClients && mClients[id]) {
        mpsCommunicationModule* c = mClients[id];
        RunModule(c);
    }
}

void mpsPlayerServerSystem::ClientCallback(NetMessage* msg, u32 id, int kind) {
    gServerSystem->mGame->OnClientData((u16)id, msg->mBegin, msg->mSize, kind, msg);
}

void mpsPlayerServerSystem::UpdateRekey() {
    if (mCiphers->mRekeyPending) {
        if (mRekeying) {
            mRekeyIdle = 0;
            return;
        }
        mCiphers->Rekey();
        return;
    }
    if (mRekeyTimer != 0xFFFF && mTimer.Expired(mRekeyTimer)) {
        if (mRekeying) {
            mRekeyIdle = 0;
            return;
        }
        mCiphers->Rekey();
    }
}

extern "C" u32 MpsClientBufferSize(mpsPlayerServerSystem* sys, u16 id, int which) {
    if (id < sys->mMaxClients) {
        mpsCommunicationModule* c = sys->mClients[id];
        if (c) {
            if (which == 0) {
                return c->mOut.mSize;
            }
            return c->mIn.mSize;
        }
    }
    return 0;
}

extern "C" u32 MpsClientBufferRoom(mpsPlayerServerSystem* sys, u16 id, int which) {
    if (id < sys->mMaxClients) {
        if (sys->mClients[id]) {
            mpsCommunicationModule* c = sys->mClients[id];
            if (which == 0) {
                return c->mOut.Room();
            }
            return ReceiveRoom(&c->mIn);
        }
    }
    return 0;
}
