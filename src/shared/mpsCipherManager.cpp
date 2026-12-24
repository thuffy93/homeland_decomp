// The network library's cipher manager: the session handshake and the
// packet encryption.
// NONMATCHING: Decrypt, CheckEcho, Accept (where PacketChecksum's p is set) and
// Respond (one mr/addi pair in the second checksum).
// PacketChecksum's loop guards are cmplwi x,0 + ble in the original: the count is
// compared with a variable that is 0. A literal folds into beq.
// The packets' fields are read through MpsNetToHost: read directly, checksum, length
// and seq take the registers of PacketChecksum's own variables.
// Open: with p set from a data parameter after rest, Decrypt and CheckEcho are exact
// and Accept is at 98%, but Encrypt and MakeHello drop to 79%. A second copy of
// PacketChecksum with that change makes five of the six exact, but Respond then needs
// the first copy for its check and Decrypt the second for the same thing, so it is not
// used. No single form found: 24 orders of the setup lines, taking the whole
// packet, wrappers for checking or writing, and inlines around the arguments.
#define MPSCOMM_STATES_DECL_ONLY
#include "types.h"
#include "game/mtStream.h"
#include "game/NetMessage.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void* memset(void* dst, int c, u32 n);
void* memmove(void* dst, const void* src, u32 n);
u32 strlen(const char* s);
struct mtFILE {
    u8 unk0[0x50];
};
extern mtFILE __files[];
int fprintf(mtFILE* f, const char* format, ...);
void abort();
}
#define stderr (&__files[2])
static const u32 npos = (u32)-1;
static inline u32 max_size() { return (u32)-2; }

#pragma readonly_strings on

// The packets' checksum: the words, then the bytes into the first byte,
// folded to 16 bits, byte-swapped.
static inline u16 PacketChecksum(const u8* p, u32 n) {
    union {
        u32 w;
        u8 b[4];
    } sum;
    sum.w = 0;
    u32 words = n >> 2;
    u32 rest = n & 3;
    u32 end = 0;
    for (; words > end; words--) {
        sum.w ^= *(u32*)p;
        p += 4;
    }
    for (; rest > end; rest--) {
        sum.b[0] ^= *p;
        p++;
    }
    u16 c = (sum.w >> 16) ^ (u16)sum.w;
    u8 t = ((u8*)&c)[0];
    ((u8*)&c)[0] = ((u8*)&c)[1];
    ((u8*)&c)[1] = t;
    return c;
}

static inline u32 Round8(u32 n) {
    if (n & 7) {
        n = ((n >> 3) + 1) * 8;
    }
    return n;
}

mpsCipherManager::mpsCipherManager() {
    mKey = 0;
    mSendKey = 0;
    mRecvKey = 0;
    mBuffer = 0;
    mBufferSize = 0;
    mKeyBuffer = 0;
    mKeyBuffer2 = 0;
    mKeyBufferSize = 0;
    mSendSeq = 0;
    mRekeyPending = 0;
    mRecvSeq = 0;
}

mpsCipherManager::~mpsCipherManager() {
    if (mBuffer) {
        mtHeapFree(mBuffer);
        mBuffer = 0;
    }
    if (mKeyBuffer) {
        mtHeapFree(mKeyBuffer);
        mKeyBuffer = 0;
    }
    if (mKeyBuffer2) {
        mtHeapFree(mKeyBuffer2);
        mKeyBuffer2 = 0;
    }
}

void mpsCipherManager::Reserve(u16 sendLength, u16 recvLength, u32 blockLength) {
    u32 keys = 0xA + sendLength + recvLength;
    keys = Round8(keys);
    u32 block = blockLength + 8;
    block = Round8(block);
    mtHeapReserve(keys >= block ? keys : block);
    mtHeapReserve(sendLength >= recvLength ? sendLength : recvLength);
    mtHeapReserve(sendLength >= recvLength ? sendLength : recvLength);
}

u8 mpsCipherManager::Setup(mtCipherModule* key, mtCipherModule* sendKey, mtCipherModule* recvKey, u16 sendLength, u16 recvLength, u32 blockLength) {
    u32 keys = 0xA + sendLength + recvLength;
    keys = Round8(keys);
    u32 block = blockLength + 8;
    block = Round8(block);
    mBufferSize = keys >= block ? keys : block;
    mBuffer = (u8*)mtHeapAlloc(mBufferSize);
    mKeyBufferSize = sendLength >= recvLength ? sendLength : recvLength;
    mKeyBuffer = (u8*)mtHeapAlloc(mKeyBufferSize);
    mKeyBuffer2 = (u8*)mtHeapAlloc(mKeyBufferSize);
    if (!mBuffer || !mKeyBuffer || !mKeyBuffer2) {
        return 0;
    }
    mKey = key;
    mSendKey = sendKey;
    mRecvKey = recvKey;
    return 1;
}

u8 mpsCipherManager::MakeHello(u8* out, u32* outSize) {
    u16 keyLength = mKeyBufferSize;
    mSendKey->GetKey(mKeyBuffer, &keyLength);
    if (keyLength == 0) {
        return 0;
    }
    u8* q = mBuffer;
    u32 total = keyLength + 8;
    *(u16*)(q + 2) = keyLength;
    q += 4;
    memcpy(q, mKeyBuffer, keyLength);
    q += keyLength;
    if (mSendSeq == 0) {
        mSendSeq = 1;
    }
    *(u32*)q = mSendSeq;
    *(u16*)mBuffer = PacketChecksum(mBuffer + 2, total - 2);
    return mKey->Encrypt(mBuffer, total, out, outSize);
}

u8 mpsCipherManager::Accept(const u8* in, u32 size, u8* out, u32* outSize) {
    u32 n = mBufferSize;
    if (!mKey->Decrypt(in, size, mBuffer, &n)) {
        return 0;
    }
    u8* p = mBuffer;
    if (n < 2) {
        return 0;
    }
    u16 checksum = MpsNetToHost(*(u16*)p);
    if (n - 2 < 2) {
        return 0;
    }
    u16 length = MpsNetToHost(*(u16*)(p + 2));
    u8* q = p + 4;
    u32 rest = n - 4;
    if (rest < length) {
        return 0;
    }
    if (checksum != PacketChecksum(p + 2, length + 6)) {
        return 0;
    }
    if (mKeyBufferSize < length) {
        return 0;
    }
    memcpy(mKeyBuffer, q, length);
    rest -= length;
    if (!mRecvKey->SetKey(mKeyBuffer, length)) {
        return 0;
    }
    if (rest < 4) {
        return 0;
    }
    mRecvSeq = MpsNetToHost32(*(u32*)(q + length));
    mRecvSeq--;
    u16 keyLength = mKeyBufferSize;
    mSendKey->GetKey(mKeyBuffer2, &keyLength);
    q = mBuffer;
    u32 total = length + 0xA + keyLength;
    *(u16*)(q + 2) = length;
    q += 4;
    memcpy(q, mKeyBuffer, length);
    q += length;
    *(u16*)q = keyLength;
    q += 2;
    memcpy(q, mKeyBuffer2, keyLength);
    q += keyLength;
    if (mSendSeq == 0) {
        mSendSeq = 1;
    }
    *(u32*)q = mSendSeq;
    *(u16*)mBuffer = PacketChecksum(mBuffer + 2, total - 2);
    return mKey->Encrypt(mBuffer, total, out, outSize);
}

u8 mpsCipherManager::Respond(const u8* in, u32 size, u8* out, u32* outSize) {
    u16 checksum;
    u16 length;
    u16 length2;
    u8* p;
    u8* echo;
    u32 rest;
    u32 n = mBufferSize;
    if (!mKey->Decrypt(in, size, mBuffer, &n)) {
        return 0;
    }
    p = mBuffer;
    if (n < 2) {
        return 0;
    }
    checksum = MpsNetToHost(*(u16*)p);
    if (n - 2 < 2) {
        return 0;
    }
    length = MpsNetToHost(*(u16*)(p + 2));
    rest = n - 4;
    p += 4;
    if (rest < length) {
        return 0;
    }
    echo = p;
    p += length;
    rest -= length;
    u16 keyLength = mKeyBufferSize;
    mSendKey->GetKey(mKeyBuffer, &keyLength);
    if (length != keyLength) {
        return 0;
    }
    u8* key = mKeyBuffer;
    for (int i = 0; i < length; i++) {
        if (*echo++ != *key++) {
            return 0;
        }
    }
    if (rest < 2) {
        return 0;
    }
    length2 = MpsNetToHost(*(u16*)p);
    rest -= 2;
    p += 2;
    if (rest < length2) {
        return 0;
    }
    if (checksum != PacketChecksum(mBuffer + 2, length + 8 + length2)) {
        return 0;
    }
    if (mKeyBufferSize < length2) {
        return 0;
    }
    memcpy(mKeyBuffer, p, length2);
    rest -= length2;
    if (!mRecvKey->SetKey(mKeyBuffer, length2)) {
        return 0;
    }
    if (rest < 2) {
        return 0;
    }
    u32 total = length2 + 4;
    p += length2;
    mRecvSeq = MpsNetToHost32(*(u32*)p);
    mRecvSeq--;
    p = mBuffer;
    *(u16*)(p + 2) = length2;
    memcpy(p + 4, mKeyBuffer, length2);
    *(u16*)mBuffer = PacketChecksum(mBuffer + 2, total - 2);
    return mKey->Encrypt(mBuffer, total, out, outSize);
}

u8 mpsCipherManager::CheckEcho(const u8* in, u32 size) {
    u32 n = mBufferSize;
    if (!mKey->Decrypt(in, size, mBuffer, &n)) {
        return 0;
    }
    u8* p = mBuffer;
    if (n < 2) {
        return 0;
    }
    u16 checksum = MpsNetToHost(*(u16*)p);
    if (n - 2 < 2) {
        return 0;
    }
    u16 length = MpsNetToHost(*(u16*)(p + 2));
    if (n - 4 < length) {
        return 0;
    }
    if (checksum != PacketChecksum(p + 2, length + 2)) {
        return 0;
    }
    u8* echo = p + 4;
    u16 keyLength = mKeyBufferSize;
    mSendKey->GetKey(mKeyBuffer, &keyLength);
    if (length != keyLength) {
        return 0;
    }
    u8* key = mKeyBuffer;
    for (int i = 0; i < length; i++) {
        if (*echo++ != *key++) {
            return 0;
        }
    }
    return 1;
}

u8 mpsCipherManager::Encrypt(const u8* in, u32 size, u8* out, u32* outSize) {
    u32 total = size + 8;
    u8* p = mBuffer;
    *(u32*)(p + 2) = mSendSeq;
    if (mSendSeq < 0x80000000) {
        mSendSeq++;
    } else {
        mSendSeq++;
        mRekeyPending = 1;
    }
    *(u16*)(p + 6) = size;
    memcpy(p + 8, in, size);
    *(u16*)mBuffer = PacketChecksum(mBuffer + 2, size + 6);
    return mSendKey->Encrypt(mBuffer, total, out, outSize);
}

u8 mpsCipherManager::Decrypt(const u8* in, u32 size, u8* out, u32* outSize) {
    u32 n = mBufferSize;
    u8 ok = mRecvKey->Decrypt(in, size, mBuffer, &n);
    if (ok) {
        if (n < 8) {
            return 0;
        }
        u8* p = mBuffer;
        u16 length = MpsNetToHost(*(u16*)(p + 6));
        u16 checksum = MpsNetToHost(*(u16*)p);
        u32 seq = MpsNetToHost32(*(u32*)(p + 2));
        if (n - 8 < length) {
            return 0;
        }
        if (checksum != PacketChecksum(p + 2, length + 6)) {
            return 0;
        }
        if (seq <= mRecvSeq) {
            return 0;
        }
        mRecvSeq = seq;
        if (*outSize < length) {
            return 0;
        }
        *outSize = length;
        if (length) {
            memcpy(out, p + 8, length);
        }
    }
    return ok;
}

