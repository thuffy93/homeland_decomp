// The client's cipher manager: wraps a session, encrypting what it sends and
// decrypting what it receives, with a key exchange. Placeholder member names.
// NONMATCHING: Receive (msg in r30, not r29, in the inlined copy; inlines for its steps and other
// locals are no better, nor are declaration orders, a const msg, the result or the held
// message through msg, u32 size, the plain branch inverted, or any mix of these), .data.
// 2026-12-25: exact only with a comma expression around mSession->Receive() (mvit/homeland at
// 7f53389), which makes the inlined copy's msg a temporary; not kept. Also no better: msg
// assigned in the test, const, copied from another local, or the session in a local.
// Nor a local with a destructor, or mSession->Receive() through an inline that has one.
#define MPSCOMM_STOP_DECL_ONLY
#include "game/mpsClientCipherManager.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void* memset(void* dst, int c, u32 n);
int rand();
void srand(u32 seed);
s64 OSGetTime();
}

// ---- the cipher session ----------------------------------------------------

// The buffer a message needs: the larger of a block-padded payload and the
// padded key exchange.
static inline u32 Round8(u32 n) {
    if (n & 7) {
        n = ((n >> 3) + 1) * 8;
    }
    return n;
}

static inline u16 BufferSize(MpsCipherConfig* config) {
    u32 block = config->mBlockLength + 8;
    block = Round8(block);
    u16 size = block + 2;
    u32 keys = 0xA + config->mClientKeyLength + config->mSessionKeyLength;
    keys = Round8(keys);
    u16 size2 = keys + 2;
    if (size < size2) {
        size = size2;
    }
    return size;
}

mpsClientCipherManager::mpsClientCipherManager() {
    mRandom = 0;
    mRandomLength = 0;
    mBlockLength = 0;
    mHeaderLength = 0;
    mMinId = 0;
    mMaxId = 0;
    mPlain = 0;
    mBuf = 0;
    mBufSize = 0;
    mPending = 0;
    mHolding = 0;
    mSession = 0;
}

mpsClientCipherManager::~mpsClientCipherManager() {
    MpsHeapFree(mBuf);
    MpsHeapFree(mPlain);
    MpsHeapFree(mRandom);
}

// Counts the allocations Init makes.
void mpsClientCipherManager::CountHeap(MpsCipherConfig* config) {
    u16 bufSize = BufferSize(config);
    mtBlowfishCipherModule::Reserve(config->mKeyLength);
    MpsHeapReserve(config->mKeyLength);
    mtBlowfishCipherModule::Reserve(config->mClientKeyLength);
    mtBlowfishCipherModule::Reserve(config->mSessionKeyLength);
    MpsHeapReserve(config->mSessionKeyLength);
    mpsCipherManager::Reserve(config->mSessionKeyLength, config->mClientKeyLength, config->mBlockLength);
    if (config->mPlainIds && config->mPlainIdCount) {
        u16 min = 0xFFFF;
        u16 max = 0;
        for (int i = 0; i < config->mPlainIdCount; i++) {
            u16 id = config->mPlainIds[i];
            if (id < min) {
                min = id;
            }
            if (max < id) {
                max = id;
            }
        }
        MpsHeapReserve(max - min + 1);
    }
    MpsHeapReserve(bufSize);
}

u8 mpsClientCipherManager::Init(MpsCipherConfig* config) {
    int i;
    if (!config->mKey || !config->mKeyLength || !config->mClientKeyLength || !config->mSessionKeyLength || !config->mBlockLength) {
        return 0;
    }
    u16 bufSize = BufferSize(config);
    if (!mKey.Create(config->mKeyLength)) {
        goto create_failed;
    }
    mKey.SetKey(config->mKey, config->mKeyLength);
    mKeyLength = config->mKeyLength;
    mKeyData = (u8*)MpsHeapAlloc(mKeyLength);
    if (!mKeyData) {
        goto alloc_failed;
    }
    memcpy(mKeyData, config->mKey, mKeyLength);
    if (!mClientKey.Create(config->mClientKeyLength)) {
        goto create_failed;
    }
    mClientKeyLength = config->mClientKeyLength;
    if (!mSessionKey.Create(config->mSessionKeyLength)) {
        goto create_failed;
    }
    mRandom = (u8*)MpsHeapAlloc(config->mSessionKeyLength);
    mRandomLength = config->mSessionKeyLength;
    if (!mRandom) {
        goto alloc_failed;
    }
    if (!mCipher.Setup(&mKey, &mSessionKey, &mClientKey, config->mSessionKeyLength, config->mClientKeyLength, config->mBlockLength)) {
        goto create_failed;
    }
    mBlockLength = config->mBlockLength;
    mHeaderLength = config->mHeaderLength;
    if (config->mPlainIds && config->mPlainIdCount) {
        mMinId = 0xFFFF;
        mMaxId = 0;
        for (i = 0; i < config->mPlainIdCount; i++) {
            u16 id = config->mPlainIds[i];
            if (id < mMinId) {
                mMinId = id;
            }
            if (mMaxId < id) {
                mMaxId = id;
            }
        }
        mPlain = (u8*)MpsHeapAlloc(mMaxId - mMinId + 1);
        if (!mPlain) {
            goto alloc_failed;
        }
        for (int id = mMinId; id <= mMaxId; id++) {
            mPlain[id - mMinId] = 0;
        }
        for (i = 0; i < config->mPlainIdCount; i++) {
            mPlain[config->mPlainIds[i] - mMinId] = 1;
        }
    } else {
        mMinId = 0;
        mMaxId = 0;
        mPlain = 0;
    }
    mBuf = (u8*)MpsHeapAlloc(bufSize);
    if (!mBuf) {
        goto alloc_failed;
    }
    mBufSize = bufSize;
    mPending = 0;
    mHeld.mCur = 0;
    mHeld.mBegin = 0;
    mHeld.mSize = 0;
    mHolding = 0;
    srand((u32)this * (u32)OSGetTime());
    return 1;
create_failed:
    return 0;
alloc_failed:
    return 0;
}

// Whether the session was made with this configuration.
u8 mpsClientCipherManager::Matches(const MpsCipherConfig* config) {
    if (config->mKeyLength != mKeyLength) {
        return 0;
    }
    for (int i = 0; i < mKeyLength; i++) {
        if (mKeyData[i] != config->mKey[i]) {
            return 0;
        }
    }
    if (config->mClientKeyLength != mClientKeyLength) {
        return 0;
    }
    if (config->mSessionKeyLength != mRandomLength) {
        return 0;
    }
    if (config->mBlockLength != mBlockLength) {
        return 0;
    }
    if (config->mHeaderLength != mHeaderLength) {
        return 0;
    }
    if (config->mPlainIds && config->mPlainIdCount) {
        if (!mPlain) {
            return 0;
        }
        for (int id = mMinId; id <= mMaxId; id++) {
            if (mPlain[id - mMinId]) {
                int j;
                for (j = 0; j < config->mPlainIdCount; j++) {
                    if (id == config->mPlainIds[j]) {
                        break;
                    }
                }
                if (j == config->mPlainIdCount) {
                    return 0;
                }
            }
        }
        for (int j = 0; j < config->mPlainIdCount; j++) {
            u16 id = config->mPlainIds[j];
            if (id < mMinId || mMaxId < id) {
                return 0;
            }
            if (!mPlain[id - mMinId]) {
                return 0;
            }
        }
    } else if (mPlain) {
        return 0;
    }
    return 1;
}

// Starts the key exchange (0x34) with a new random send key.
u8 mpsClientCipherManager::Hello() {
    for (int i = 0; i < mRandomLength; i++) {
        mRandom[i] = rand() % 256;
    }
    if (mCipher.mSendKey->SetKey(mRandom, mRandomLength)) {
        mCipher.mSendSeq = 1;
    }
    int size = mBufSize;
    if (!mCipher.MakeHello(mBuf, (u32*)&size)) {
        mSession->Close();
        return 0;
    }
    NetMessage* out = mSession->BeginSend();
    out->WriteU16(0x34);
    out->WriteData(mBuf, size);
    return mSession->Send();
}

// Answers the server's key (0x35) with ours (0x36).
u8 mpsClientCipherManager::Answer() {
    (mSession->*mSession->mState)();
    NetMessage* msg = mSession->Receive();
    if (!msg) {
        return 0;
    }
    u16 id;
    msg->ReadU16(&id);
    if (id != 0x35) {
        mSession->Release();
        mSession->Close();
        return 0;
    }
    int size = mBufSize;
    if (!mCipher.Respond(msg->mCur, msg->mSize - (msg->mCur - msg->mBegin), mBuf, (u32*)&size)) {
        mSession->Close();
        return 0;
    }
    mSession->Release();
    NetMessage* out = mSession->BeginSend();
    out->WriteU16(0x36);
    out->WriteData(mBuf, size);
    return mSession->Send();
}

NetMessage* mpsClientCipherManager::BeginSend() {
    NetMessage* msg = mSession->BeginSend();
    if (msg) {
        mPending = msg;
    }
    return msg;
}

// Sends the message begun (then the new key, when it is time to rekey).
u8 mpsClientCipherManager::EndSend() {
    if (!Flush()) {
        return 0;
    }
    if (mCipher.mRekeyPending) {
        for (int i = 0; i < mRandomLength; i++) {
            mRandom[i] = rand() % 256;
        }
        NetMessage* msg = mSession->BeginSend();
        if (msg) {
            mPending = msg;
        }
        msg->WriteU16(0x31);
        msg->WriteData(mRandom, mRandomLength);
        Flush();
        if (mCipher.mSendKey->SetKey(mRandom, mRandomLength)) {
            mCipher.mSendSeq = 1;
        }
        mCipher.mRekeyPending = 0;
    }
    return 1;
}

// (The original inlines this into itself once, so it was an inline function there,
// kept by a caller that is no longer in the game.)
#pragma auto_inline on
NetMessage* mpsClientCipherManager::Receive() {
    NetMessage* msg = mSession->Receive();
    if (!msg) {
        return 0;
    }
    msg->mCur += mHeaderLength;
    u16 id;
    msg->ReadU16(&id);
    if (id != 0x30) {
        msg->mCur = msg->mBegin;
        if (!IS_PLAIN(id)) {
            mSession->Release();
            mSession->Close();
            return 0;
        }
        return msg;
    }
    int size = mBufSize;
    if (!mCipher.Decrypt(msg->mCur, msg->mSize - mHeaderLength - 2, mBuf, (u32*)&size)) {
        mSession->Release();
        mSession->Close();
        return 0;
    }
    mSession->Release();
    id = MpsNetToHost(*(u16*)(mBuf + mHeaderLength));
    if (id == 0x31) {
        mCipher.SetRecvKey(mBuf + mHeaderLength + 2, size - mHeaderLength - 2);
        return Receive();
    }
    mHolding = 1;
    mHeld.mBegin = mHeld.mCur = mBuf;
    mHeld.mSize = size;
    return &mHeld;
}
#pragma auto_inline reset

void mpsClientCipherManager::ReleaseMessage() {
    if (mHolding) {
        mHolding = 0;
        mHeld.mCur = 0;
        mHeld.mBegin = 0;
        mHeld.mSize = 0;
        return;
    }
    mSession->Release();
}
