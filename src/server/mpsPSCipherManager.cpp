// mpsPSCipherManager (server.rel, the network library): the players'
// ciphers (a shared send key, a receive key per player), and the library
// heap. Placeholder names.
#include "types.h"
#define MPSCOMM_STATES_DECL_ONLY
#include "game/mpsServerSystem.h"

#pragma readonly_strings on

extern "C" {
int rand();
}

// ---- mpsPSCipherManager --------------------------------------------------------------

mpsCipherManager* mpsMultiCipherManager_Table::Get(u32 id) {
    if (id <= mMaxId) {
        return mTable[id];
    }
    return 0;
}

// A new shared send key for every player, sent as message 0x31.
void mpsPSCipherManager::Rekey() {
    u16 i = 0;
    mpsPlayerServerSystem* sys = gServerSystem;
    for (; i < mKeyLength; i++) {
        mKeyData[i] = rand() % 256;
    }
    u16 count = 0;
    sys->ListReady(mIds, &count);
    if (count) {
        mpsGameMessage* msg = (mpsGameMessage*)sys->mMessages->Create(0);
        if (!msg) {
            return;
        }
        msg->mId = 0x31;
        msg->mFrom = 0xFFFF;
        msg->Writer()->Write(mKeyData, mKeyLength, 0, 2);
        msg->Finish();
        sys->Broadcast(mIds, count, msg);
        sys->mMessages->Release(msg);
    }
    mSendKey->SetKey(mKeyData, mKeyLength);
    mSendSeq = 1;
    Reset();
}

// Fills the shared send key with random bytes.
static inline void RandomKey(mpsPSCipherManager* m) {
    for (u16 i = 0; i < m->mKeyLength; i++) {
        m->mKeyData[i] = rand() % 256;
    }
}

u8 mpsPSCipherManager::Setup(u16 maxId, u8* key, u16 keyLength, u16 sendLength, u16 recvLength, u16 blockLength,
                             u16* plainIds, u16 plainCount) {
    if (!key || !keyLength || !sendLength || !recvLength || !blockLength) {
        return 0;
    }
    mMaxId = maxId;
    Create(maxId);
    mKeyLength = sendLength;
    u32 n = maxId + 1;
    mManagers = (mpsCipherManager**)mtHeapAlloc(n * 4);
    if (mManagers) {
        mRecvKeys = (mtCipherModule**)mtHeapAlloc(n * 4);
        if (mManagers) {
            mKey = new mtBlowfishCipherModule;
            if (mKey) {
                if (mKey->Create(keyLength)) {
                    mKey->SetKey(key, keyLength);
                    mSendKey = new mtBlowfishCipherModule;
                    if (mSendKey) {
                        if (mSendKey->Create(sendLength)) {
                            mKeyData = (u8*)mtHeapAlloc(sendLength);
                            if (mKeyData) {
                                RandomKey(this);
                                mSendKey->SetKey(mKeyData, mKeyLength);
                                for (u16 i = 0; i <= maxId; i++) {
                                    mtCipherModule* recv = new mtBlowfishCipherModule;
                                    if (!recv) {
                                        goto fail;
                                    }
                                    if (!recv->Create(recvLength)) {
                                        goto bad;
                                    }
                                    mpsCipherManager* m = new mpsCipherManager;
                                    if (!m) {
                                        goto fail;
                                    }
                                    if (!m->Setup(mKey, mSendKey, recv, sendLength, recvLength, blockLength)) {
                                        goto bad;
                                    }
                                    Register(i, m);
                                    mManagers[i] = m;
                                    mRecvKeys[i] = recv;
                                }
                                if (plainIds && plainCount) {
                                    mPlainMin = 0xFFFF;
                                    mPlainMax = 0;
                                    for (u16 i = 0; i < plainCount; i++) {
                                        const u16 id = plainIds[i];
                                        if (id < mPlainMin) {
                                            mPlainMin = id;
                                        }
                                        if (mPlainMax < id) {
                                            mPlainMax = id;
                                        }
                                    }
                                    mPlain = (u8*)mtHeapAlloc((mPlainMax - mPlainMin + 1) * 2);
                                    if (!mPlain) {
                                        goto fail;
                                    }
                                    for (u16 i = mPlainMin; i <= mPlainMax; i++) {
                                        mPlain[i - mPlainMin] = 0;
                                    }
                                    for (u16 i = 0; i < plainCount; i++) {
                                        mPlain[plainIds[i] - mPlainMin] = 1;
                                    }
                                } else {
                                    mPlainMin = 0;
                                    mPlainMax = 0;
                                    mPlain = 0;
                                }
                                mIds = (u16*)mtHeapAlloc(n * 2);
                                return 1;
                            }
                            goto fail;
                        }
                    bad:
                        return 0;
                    }
                    goto fail;
                }
                goto bad;
            }
        }
    }
fail:
    return 0;
}

void mpsPSCipherManager::Reserve(u16 maxId, u16 keyLength, u16 sendLength, u16 recvLength, u16 blockLength,
                                 u16* plainIds, u16 plainCount) {
    if (!keyLength || !sendLength || !recvLength || !blockLength) {
        return;
    }
    mpsMultiCipherManager_Table::Reserve(maxId);
    u32 n = maxId + 1;
    mtHeapReserve(n * 4);
    mtHeapReserve(n * 4);
    mtBlowfishCipherModule::Reserve(keyLength);
    mtHeapReserve(sizeof(mtBlowfishCipherModule));
    mtBlowfishCipherModule::Reserve(sendLength);
    mtHeapReserve(sizeof(mtBlowfishCipherModule));
    mtHeapReserve(sendLength);
    for (u16 i = 0; i <= maxId; i++) {
        mtBlowfishCipherModule::Reserve(recvLength);
        mtHeapReserve(sizeof(mtBlowfishCipherModule));
        mpsCipherManager::Reserve(sendLength, recvLength, blockLength);
        mtHeapReserve(sizeof(mpsCipherManager));
    }
    if (plainIds && plainCount) {
        u16 lo = 0xFFFF;
        u16 hi = 0;
        for (u16 i = 0; i < plainCount; i++) {
            u16 id = plainIds[i];
            if (plainIds[i] < lo) {
                lo = plainIds[i];
            }
            if (hi < id) {
                hi = id;
            }
        }
        mtHeapReserve((hi - lo + 1) * 2);
    }
    mtHeapReserve(n * 2);
}

mpsPSCipherManager::~mpsPSCipherManager() {
    if (mManagers) {
        for (u16 i = 0; i <= mMaxId; i++) {
            delete mManagers[i];
        }
        mtHeapFree(mManagers);
        mManagers = 0;
    }
    if (mKey) {
        delete mKey;
        mKey = 0;
    }
    if (mSendKey) {
        delete mSendKey;
        mSendKey = 0;
    }
    if (mKeyData) {
        mtHeapFree(mKeyData);
        mKeyData = 0;
    }
    if (mRecvKeys) {
        for (u16 i = 0; i <= mMaxId; i++) {
            delete mRecvKeys[i];
        }
        mtHeapFree(mRecvKeys);
        mRecvKeys = 0;
    }
    if (mPlain) {
        mtHeapFree(mPlain);
        mPlain = 0;
    }
    if (mIds) {
        mtHeapFree(mIds);
        mIds = 0;
    }
}

mpsPSCipherManager::mpsPSCipherManager() {
    mManagers = 0;
    mKey = 0;
    mSendKey = 0;
    mRecvKeys = 0;
    mKeyLength = 0;
    mPlain = 0;
    mPlainMin = 0;
    mPlainMax = 0;
    mIds = 0;
}

// ---- the library heap -----------------------------------------------------------

static mtStaticMemoryManager sStaticHeap;
static mtDynamicMemoryManager sDynamicHeap;

extern "C" void MpsServerHeapFree(void* p) {
    sStaticHeap.Free(p);
}

extern "C" void* MpsServerHeapAlloc(u32 size) {
    return sStaticHeap.Alloc(size);
}

extern "C" void MpsServerHeapRelease() {
    sStaticHeap.Release();
}

extern "C" u32 MpsServerHeapInit(void* mem, u32 size) {
    return (u32)sStaticHeap.Init(mem, size);
}

extern "C" u32 MpsServerHeapSize() {
    return sStaticHeap.GetSize();
}

extern "C" void MpsServerHeapUnreserve(u32 size) {
    sStaticHeap.Unreserve(size);
}

extern "C" void MpsServerHeapReserve(u32 size) {
    sStaticHeap.Reserve(size);
}

