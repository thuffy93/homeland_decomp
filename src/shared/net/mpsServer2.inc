// The server's multi-session cipher table (mtStreamOutputBuffer.cpp).
// Written in reverse: -inline deferred emits a TU's functions in reverse order.

mpsMultiCipherManager_Table::mpsMultiCipherManager_Table() {
    mMaxId = 0;
    mTable = 0;
}

mpsMultiCipherManager_Table::~mpsMultiCipherManager_Table() {
    if (mTable) {
        mtHeapFree(mTable);
        mTable = 0;
    }
}

void mpsMultiCipherManager_Table::Reserve(u32 maxId) {
    if (maxId) {
        mtHeapReserve((maxId + 1) * 4);
    }
}

u8 mpsMultiCipherManager_Table::Create(u32 maxId) {
    if (!maxId) {
        return 0;
    }
    mTable = (mpsCipherManager**)mtHeapAlloc((maxId + 1) * 4);
    if (!mTable) {
        return 0;
    }
    mMaxId = maxId;
    for (u32 i = 0; i < maxId; i++) {
        mTable[i] = 0;
    }
    return 1;
}

u8 mpsMultiCipherManager_Table::Register(u32 id, mpsCipherManager* manager) {
    if (id <= mMaxId) {
        mTable[id] = manager;
        return 1;
    }
    printf("[mpsMultiCipherManager_Table] register_cipher_manager: bad id\n\n");
    return 0;
}

void mpsMultiCipherManager_Table::Unregister(u32 id) {
    if (id <= mMaxId) {
        mTable[id] = 0;
    }
}

void mpsMultiCipherManager_Table::Reset() {
    for (u32 i = 0; i <= mMaxId; i++) {
        mpsCipherManager* m = mTable[i];
        if (m) {
            m->mRekeyPending = 0;
        }
    }
    mRekeyPending = 0;
}
