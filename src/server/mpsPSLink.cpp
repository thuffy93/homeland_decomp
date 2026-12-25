// mpsPlayerServerSystem (server.rel, the network library): listening for players,
// the link to the master server, and the network itself.
// Functions are in the reverse of their address order (-inline deferred). Placeholder names.
#include "types.h"
#define MPSCOMM_STOP_DECL_ONLY
#include "game/mpsServerSystem.h"

extern "C" {
void* memset(void* dst, int c, u32 n);
int rand();
}

#pragma readonly_strings on

static inline void RunModule(mpsCommunicationModule* m) {
    (m->*m->mState)();
}

static inline void MakeSettings(mpsNetSettings* s, mpsNetStartParams* p) {
    memset(s, 0, sizeof(*s));
    s->mMode = gServerConfig.mNetMode;
    s->mCallback = p->mCallback;
    s->mContext = p->mContext;
    s->mInterfaceMtu = p->mMtu;
    s->mPhoneNumber = p->mPhoneNumber;
    s->mToneDial = p->mToneDial;
    s->mWaitDialTone = p->mWaitDialTone;
    s->m18 = p->m14;
    s->mConnectTimeout = p->mConnectTimeout;
    s->mUser = p->mUser;
    s->mPassword = p->mPassword;
    s->mNoAccomp = p->mNoAccomp;
    s->mNoPcomp = p->mNoPcomp;
    s->mNoMagic = p->mNoMagic;
    s->mHostName = p->mHostName;
    s->mAddress = p->mAddress;
    s->mNetmask = p->mNetmask;
    s->mBroadcast = p->mBroadcast;
    s->mGateway = p->mGateway;
    s->mDns1 = p->mDns1;
    s->mDns2 = p->mDns2;
}

int mpsPlayerServerSystem::NetStartBlocking(mpsNetStartParams* p) {
    if (!gServerSystem) {
        return 1;
    }
    if (mNetUp) {
        return 2;
    }
    mpsNetSettings s;
    MakeSettings(&s, p);
    int r = mpsNetStartBlocking(&s);
    if (r) {
        return r;
    }
    mNetUp = 1;
    return 0;
}

int mpsPlayerServerSystem::NetStart(mpsNetStartParams* p) {
    if (!gServerSystem) {
        return 1;
    }
    if (mNetUp) {
        return 2;
    }
    mpsNetSettings s;
    MakeSettings(&s, p);
    return mpsNetStart(&s);
}

int mpsPlayerServerSystem::NetPoll() {
    if (!gServerSystem) {
        return 1;
    }
    if (mNetUp) {
        return 2;
    }
    int r = mpsNetPoll();
    if (r) {
        return r;
    }
    if (mpsIsLinkUp() == 1) {
        mNetUp = 1;
    }
    return 0;
}

void mpsPlayerServerSystem::NetStop2() {
    mpsNetStop();
    mNetUp = 0;
}

void mpsPlayerServerSystem::NetStop() {
    mpsNetStop();
    mNetUp = 0;
}

int mpsPlayerServerSystem::IsLinkUp() {
    return mpsIsLinkUp();
}

u8 mpsPlayerServerSystem::Connect(const char* host, u16 port, u8 noDelay, u8 keepAlive) {
    if (mLink.mStatus) {
        return 0;
    }
    if (mLink.Connect(host, port, noDelay, keepAlive)) {
        mState = &mpsPlayerServerSystem::StateLinkConnecting;
        return 1;
    }
    mLink.Close();
    return 0;
}

void mpsPlayerServerSystem::Disconnect() {
    mLink.Close();
}

u8 mpsPlayerServerSystem::Send(mpsMessage* msg) {
    return SendNow(msg);
}

void mpsPlayerServerSystem::RunLink() {
    RunModule(&mLink);
}

void mpsPlayerServerSystem::LinkCallback(NetMessage* msg, void* ctx, int kind) {
    gServerSystem->mGame->OnLinkData(msg->mBegin, msg->mSize, kind, msg);
}

u8 mpsPlayerServerSystem::Flush() {
    for (int i = 0; i < mLinkKeyLength; i++) {
        mLinkKeyData[i] = rand() % 256;
    }
    mpsMessage* msg = mLinkMessages.Create(0);
    if (!msg) {
        return 0;
    }
    msg->mId = 0x31;
    msg->Writer()->Write(mLinkKeyData, mLinkKeyLength, 0, 2);
    msg->Finish();
    u8 ok = SendNow(msg);
    mLinkMessages.Release(msg);
    if (ok) {
        mLinkCipher->SetSendKey(mLinkKeyData, mLinkKeyLength);
        mLinkCipher->mRekeyPending = 0;
    }
    return ok;
}

extern "C" u8 SendLinkMessage(mpsPlayerServerSystem* sys, mpsMessage* msg) {
    if (sys->SendNow(msg)) {
        if (sys->mLinkCipher && sys->mLinkCipher->mRekeyPending) {
            sys->Flush();
        }
        return 1;
    }
    return 0;
}

void mpsPlayerServerSystem::Listen(u16 port, u8 noDelay, u8 keepAlive) {
    mPort = port;
    mListener.Listen("0.0.0.0", port, noDelay, keepAlive);
}

void mpsPlayerServerSystem::StopListening() {
    mListener.Stop();
    mPort = 0;
}
