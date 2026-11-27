// The network library's core (client and server): its memory managers, the
// stream buffers the messages are read from and written to, the cipher
// modules (client), the communication module (the session) and its send and
// receive buffers, and the ping manager. Class names are from their RTTI;
// member names are placeholders.
// NONMATCHING: draft.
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

// ---- the memory managers ---------------------------------------------------

mtDynamicMemoryManager::~mtDynamicMemoryManager() {}

mtDynamicMemoryManager::mtDynamicMemoryManager() {
    m4 = 0;
}

void mtStaticMemoryManager::Free(void* p) {}

// (Each block keeps its size in the word before it.)
void* mtStaticMemoryManager::Alloc(u32 size) {
    u32 n = size + 4;
    u32 total = n & ~3;
    if (n & 3) {
        total += 4;
    }
    if (mFree < total) {
        return 0;
    }
    *(u32*)mCur = size;
    mCur += 4;
    mFree -= 4;
    u8* p = mCur;
    mCur = (u8*)(total + (u32)p - 4);
    mFree -= total - 4;
    return p;
}

void mtStaticMemoryManager::Release() {
    mBase = 0;
    mSize = 0;
    mFree = 0;
    mCur = 0;
    mInitialized = 0;
}

u8* mtStaticMemoryManager::Init(void* mem, u32 size) {
    if (mInitialized) {
        return 0;
    }
    if (mSize > size) {
        return 0;
    }
    mBase = (u8*)mem;
    mFree = mSize;
    mCur = mBase;
    mInitialized = 1;
    return mBase + mSize;
}

u32 mtStaticMemoryManager::GetSize() {
    return mSize;
}

u8 mtStaticMemoryManager::Unreserve(u32 size) {
    if (!mInitialized) {
        u32 n = size + 4;
        u32 total = n & ~3;
        if (n & 3) {
            total += 4;
        }
        if (mSize >= total) {
            mSize -= total;
            return 1;
        }
    }
    return 0;
}

void mtStaticMemoryManager::Reserve(u32 size) {
    if (!mInitialized) {
        u32 n = size + 4;
        u32 total = n & ~3;
        if (n & 3) {
            total += 4;
        }
        mSize += total;
    }
}

mtStaticMemoryManager::~mtStaticMemoryManager() {}

mtStaticMemoryManager::mtStaticMemoryManager() {
    mInitialized = 0;
    mBase = 0;
    mSize = 0;
    mFree = 0;
    mCur = 0;
}

// ---- mtStreamInputBuffer ---------------------------------------------------

// The position an offset from the start, end or cursor (whence 0-2) names.
static inline u8 FindPosition(const u32& size, const u32& cur, int offset, int whence, u32& pos) {
    switch (whence) {
    case 0:
        if (offset < 0 || size < (u32)offset) {
            return 0;
        }
        pos = offset;
        break;
    case 1:
        if (offset > 0 || size < (u32)-offset) {
            return 0;
        }
        pos = size + offset;
        break;
    case 2:
        pos = cur + offset;
        if (size < pos) {
            return 0;
        }
        break;
    }
    return 1;
}


int mtStreamInputBuffer::sError = -1;

// Reads a terminated string (sError 10 at the end, 11 if unterminated).
mtStreamInputBuffer& mtStreamInputBuffer::Read(mtString& out) {
    out.replace(0, npos, 0, 0);
    u32 start = mPos;
    u32 end = mSize;
    if (start >= end) {
        int* error = &sError;
        *error = 10;
        return *this;
    }
    u32 i;
    for (i = start; i < end; i++) {
        if (((char*)mBuffer)[i] == 0) {
            break;
        }
    }
    if (i != start) {
        if (i < end) {
            mtString str((char*)mBuffer + start, i - start);
            out.assign(str, 0, npos);
        } else {
            int* error = &sError;
            *error = 11;
            return *this;
        }
    }
    mPos = i + 1;
    return *this;
}

#define READ(type, code)                                        \
    mtStreamInputBuffer& mtStreamInputBuffer::Read(type& out) { \
        if (mPos + sizeof(type) > mSize) {                      \
            sError = code;                                      \
            return *this;                                       \
        }                                                       \
        out = *(type*)(mBuffer + mPos);                         \
        mPos += sizeof(type);                                   \
        return *this;                                           \
    }

READ(double, 9)
READ(float, 8)
READ(int, 6)
READ(short, 5)
READ(signed char, 4)
READ(unsigned int, 2)
READ(unsigned short, 1)
READ(unsigned char, 0)

void mtStreamInputBuffer::SetError(int error) {
    sError = error;
}

#ifdef MODULE_SERVER
u32 mtStreamInputBuffer::Seek(int offset, int whence) {
    u32 pos;
    if (FindPosition(mSize, mPos, offset, whence, pos)) {
        mPos = pos;
    }
    return mPos;
}

int mtReadData(mtNetStreamInputBuffer* in, void* data, int size, int offset, int whence) {
    if (!data) {
        return -1;
    }
    if (size < 0) {
        return -1;
    }
    u32 pos;
    if (!FindPosition(in->mSize, in->mPos, offset, whence, pos)) {
        return -1;
    }
    if (in->mSize < pos + size) {
        size = in->mSize - pos;
    }
    memcpy(data, in->mBuffer + pos, size);
    in->mPos = pos + size;
    return size;
}
#endif

u8* mtStreamInputBuffer::Detach() {
    u8* buffer = mBuffer;
    mBuffer = 0;
    mSize = 0;
    mPos = 0;
    return buffer;
}

void mtStreamInputBuffer::Attach(u8* buffer, u32 size) {
    if (buffer) {
        mBuffer = buffer;
        mSize = size;
        mPos = 0;
    }
}

mtStreamInputBuffer::~mtStreamInputBuffer() {}

mtStreamInputBuffer::mtStreamInputBuffer() {
    mBuffer = 0;
    mSize = 0;
    mPos = 0;
}

// ---- mtString --------------------------------------------------------------

// (The terminators written.)
#pragma explicit_zero_data on
static char sEos0 = 0;
static char sEos1 = 0;
static char sEos2 = 0;
static char sEos3 = 0;
#pragma explicit_zero_data off

static inline mtString::Rep* NewRep(u32 n) {
    mtString::Rep* r = (mtString::Rep*)fn_80017D84(sizeof(mtString::Rep));
    if (!r) {
        fprintf(stderr, "Memory allocation failure");
        abort();
    }
    return new (r) mtString::Rep(n);
}

static inline char* NewChars(u32 n) {
    char* p = (char*)fn_80017D84(n);
    if (!p) {
        fprintf(stderr, "Memory allocation failure");
        abort();
    }
    return p;
}

inline mtString::Rep::Rep(u32 n) {
    mCapacity = (n + 3) - (n & 3);
    mRefs = 1;
    mData = NewChars(mCapacity + 1);
}

static inline const u32& Min(const u32& a, const u32& b) {
    return b < a ? b : a;
}

mtString& mtString::replace(u32 pos, u32 n1, u32 n2, char c) {
    if (pos > mRep->mLength) {
        fprintf(stderr, "basic_string::replace pos out of range\n");
        abort();
    }
    u32 n = Min(n1, mRep->mLength - pos);
    if (n2 > max_size() || mRep->mLength - n > max_size() - n2) {
        fprintf(stderr, "basic_string::length error\n");
        abort();
    }
    u32 len = mRep->mLength;
    u32 newLength = n2 + (len - n);
    if (mRep->mRefs > 1 || newLength > mRep->mCapacity) {
        Rep* r = NewRep(newLength);
        memcpy(r->mData, mRep->mData, pos);
        if (n2) {
            memset(r->mData + pos, c, n2);
        }
        memcpy(r->mData + pos + n2, mRep->mData + pos + n, mRep->mLength - (pos + n));
        r->mData[newLength] = sEos0;
        r->mLength = newLength;
        Release();
        mRep = r;
    } else {
        memmove(mRep->mData + pos + n2, mRep->mData + pos + n, len - (pos + n));
        if (n2) {
            memset(mRep->mData + pos, c, n2);
        }
        mRep->mData[newLength] = sEos1;
        mRep->mLength = newLength;
    }
    return *this;
}

mtString& mtString::assign(const mtString& str, u32 pos, u32 n) {
    if (pos > str.mRep->mLength) {
        fprintf(stderr, "basic_string::assign pos out of range");
        abort();
    }
    u32 len = Min(n, str.mRep->mLength - pos);
    if (len == str.mRep->mLength && str.mRep->mRefs != 0) {
        if (mRep == str.mRep) {
            return *this;
        }
        Release();
        Rep* r = str.mRep;
        if (r->mRefs != 0) {
            r->mRefs++;
        } else {
            Rep* copy = (Rep*)fn_80017D84(sizeof(Rep));
            if (!copy) {
                fprintf(stderr, "Memory allocation failure");
                abort();
            }
            if (copy) {
                copy->mLength = r->mLength;
                copy->mCapacity = (r->mLength + 3) - (r->mLength & 3);
                copy->mRefs = 1;
                copy->mData = NewChars(copy->mCapacity + 1);
                memcpy(copy->mData, r->mData, copy->mLength + 1);
            }
            r = copy;
        }
        mRep = r;
        return *this;
    }
    if (this == &str) {
        erase(0, pos);
        resize(len, true);
    } else {
        resize(len, false);
        memcpy(mRep->mData, str.mRep->mData + pos, len);
    }
    return *this;
}

mtString& mtString::erase(u32 pos, u32 n) {
    return replace(pos, n, 0, 0);
}

mtString::~mtString() {
    Release();
}

mtString::mtString(const char* s, u32 n, const Alloc& a) {
    mRep = 0;
    if (n > max_size()) {
        fprintf(stderr, "string constructor: n > max_size\n");
        abort();
    }
    Tag tag;
    init(s, s + n, a, tag);
}

void mtString::init(const char* begin, const char* end, const Alloc& a, Tag t) {
    Rep* r = (Rep*)fn_80017D84(sizeof(Rep));
    if (!r) {
        fprintf(stderr, "Memory allocation failure");
        abort();
    }
    mRep = r;
    u32 n = end - begin;
    if (mRep) {
        new (mRep) Rep(n);
    }
    memcpy(mRep->mData, begin, n);
    mRep->mLength = n;
    mRep->mData[n] = sEos2;
}

void mtString::resize(u32 n, bool keep) {
    if (n > max_size()) {
        fprintf(stderr, "basic_string::length error.  Resizing out of range\n");
        abort();
    }
    if (mRep->mRefs > 1) {
        u32 size = n;
        Rep* r = mRep;
        if (r->mRefs > 1) {
            Rep* copy = NewRep(size);
            r->mRefs--;
            if (keep) {
                memcpy(copy->mData, r->mData, Min(size, r->mLength) + 1);
                copy->mLength = r->mLength;
            }
            r = copy;
        }
        mRep = r;
    }
    Rep* r = mRep;
    if (n > r->mCapacity) {
        u32 cap = r->mCapacity;
        while (cap < n) {
            cap *= 2;
        }
        u32 want = cap < r->mLength ? r->mLength : cap;
        u32 newCap = (want + 3) - (want & 3);
        if (newCap < r->mCapacity) {
            char* old = r->mData;
            r->mData = NewChars(newCap + 1);
            memcpy(r->mData, old, r->mLength + 1);
            operator delete(old);
            r->mCapacity = newCap;
        } else if (newCap > r->mCapacity) {
            char* old = r->mData;
            r->mData = NewChars(newCap + 1);
            memcpy(r->mData, old, r->mLength + 1);
            operator delete(old);
            r->mCapacity = newCap;
        }
    }
    mRep->mData[n] = sEos3;
    mRep->mLength = n;
    mRep->Sharable();
}

// ---- mtNetStreamInputBuffer ------------------------------------------------

#ifndef MODULE_SERVER
#ifndef MODULE_SERVER
mtNetStreamInputBuffer::~mtNetStreamInputBuffer() {}
#endif
#endif

mtStreamInputBuffer& mtNetStreamInputBuffer::Read(mtString& out) {
    out.replace(0, npos, 0, 0);
    u32 start = mPos;
    u32 end = mSize;
    if (start >= end) {
        SetError(10);
        return *this;
    }
    u32 i;
    for (i = start; i < end; i++) {
        if (((s8*)mBuffer)[i] == 0) {
            break;
        }
    }
    if (i != start) {
        if (i < end) {
            mtString str((char*)mBuffer + start, i - start);
            out.assign(str, 0, npos);
        } else {
            SetError(11);
            return *this;
        }
    }
    mPos = i + 1;
    return *this;
}

mtStreamInputBuffer& mtNetStreamInputBuffer::Read(double& out) {
    u32 pos = mPos;
    u32 end = pos + 8;
    if (end > mSize) {
        SetError(9);
        return *this;
    }
    mPos = end;
    u32* src = (u32*)(mBuffer + pos);
    ((u32*)&out)[0] = src[0];
    ((u32*)&out)[1] = src[1];
    return *this;
}

mtStreamInputBuffer& mtNetStreamInputBuffer::Read(float& out) {
    if (mPos + 4 > mSize) {
        SetError(8);
        return *this;
    }
    u32 word = *(u32*)(mBuffer + mPos);
    out = *(float*)&word;
    mPos += 4;
    return *this;
}

#define NETREAD(type, code)                                        \
    mtStreamInputBuffer& mtNetStreamInputBuffer::Read(type& out) { \
        if (mPos + sizeof(type) > mSize) {                         \
            SetError(code);                                        \
            return *this;                                          \
        }                                                          \
        out = *(type*)(mBuffer + mPos);                            \
        mPos += sizeof(type);                                      \
        return *this;                                              \
    }

NETREAD(int, 6)
NETREAD(short, 5)
NETREAD(signed char, 4)
NETREAD(unsigned int, 2)
NETREAD(unsigned short, 1)
NETREAD(unsigned char, 0)

// ---- mtStreamOutputBuffer --------------------------------------------------

int mtStreamOutputBuffer::sError = -1;

mtStreamOutputBuffer& mtStreamOutputBuffer::Write(const mtString& str) {
    mtString::Rep* r = str.mRep;
    u32 pos = mPos;
    u32 n = r->mLength + 1;
    if (pos + n > mSize) {
        sError = 10;
        return *this;
    }
    memcpy(mBuffer + pos, r->mData, n);
    mPos += n;
    return *this;
}

mtStreamOutputBuffer& mtStreamOutputBuffer::Write(const char* str) {
    u32 pos = mPos;
    u32 n = strlen(str) + 1;
    if (pos + n > mSize) {
        sError = 10;
        return *this;
    }
    memcpy(mBuffer + pos, str, n);
    mPos += n;
    return *this;
}

#define WRITE(type, code)                                          \
    mtStreamOutputBuffer& mtStreamOutputBuffer::Write(type v) {    \
        if (mPos + sizeof(type) > mSize) {                         \
            sError = code;                                         \
            return *this;                                          \
        }                                                          \
        *(type*)(mBuffer + mPos) = v;                              \
        mPos += sizeof(type);                                      \
        return *this;                                              \
    }

WRITE(double, 9)
WRITE(float, 8)
WRITE(int, 6)
WRITE(short, 5)
WRITE(signed char, 4)
WRITE(unsigned int, 2)
WRITE(unsigned short, 1)
WRITE(unsigned char, 0)

void mtStreamOutputBuffer::SetError(int error) {
    sError = error;
}

#ifdef MODULE_SERVER
u32 mtStreamOutputBuffer::Seek(int offset, int whence) {
    u32 pos;
    if (FindPosition(mSize, mPos, offset, whence, pos)) {
        mPos = pos;
    }
    return mPos;
}
#endif

int mtStreamOutputBuffer::Write(const void* data, int size, int offset, int whence) {
    if (!data) {
        return -1;
    }
    if (size < 0) {
        return -1;
    }
    u32 pos;
    u8 ok;
    switch (whence) {
    case 0:
        if (offset < 0 || mSize < (u32)offset) {
            ok = 0;
            break;
        }
        pos = offset;
        ok = 1;
        break;
    case 1:
        if (offset > 0 || mSize < (u32)-offset) {
            ok = 0;
            break;
        }
        pos = mSize + offset;
        ok = 1;
        break;
    case 2:
        pos = mPos + offset;
        if (mSize < pos) {
            ok = 0;
            break;
        }
        ok = 1;
        break;
    default:
        ok = 1;
        break;
    }
    if (!ok) {
        return -1;
    }
    if (mSize < pos + size) {
        size = mSize - pos;
    }
    memcpy(mBuffer + pos, data, size);
    mPos = pos + size;
    return size;
}

u8* mtStreamOutputBuffer::Detach() {
    u8* buffer = mBuffer;
    mBuffer = 0;
    mSize = 0;
    mPos = 0;
    return buffer;
}

void mtStreamOutputBuffer::Attach(u8* buffer, u32 size) {
    if (buffer) {
        mBuffer = buffer;
        mSize = size;
        mPos = 0;
    }
}

mtStreamOutputBuffer::~mtStreamOutputBuffer() {}

mtStreamOutputBuffer::mtStreamOutputBuffer() {
    mBuffer = 0;
    mSize = 0;
    mPos = 0;
}

// ---- mtNetStreamOutputBuffer -----------------------------------------------


#ifndef MODULE_SERVER
#ifndef MODULE_SERVER
mtNetStreamOutputBuffer::~mtNetStreamOutputBuffer() {}
#endif
#endif

mtStreamOutputBuffer& mtNetStreamOutputBuffer::Write(const mtString& str) {
    mtString::Rep* r = str.mRep;
    u32 pos = mPos;
    u32 n = r->mLength + 1;
    if (pos + n > mSize) {
        SetError(10);
        return *this;
    }
    memcpy(mBuffer + pos, r->mData, n);
    mPos += n;
    return *this;
}

mtStreamOutputBuffer& mtNetStreamOutputBuffer::Write(const char* str) {
    u32 n = strlen(str) + 1;
    u32 pos = mPos;
    if (pos + n > mSize) {
        SetError(10);
        return *this;
    }
    memcpy(mBuffer + pos, str, n);
    mPos += n;
    return *this;
}

mtStreamOutputBuffer& mtNetStreamOutputBuffer::Write(double v) {
    u32 pos = mPos;
    if (pos + 8 > mSize) {
        SetError(9);
        return *this;
    }
    u32* w = (u32*)&v;
    *(u32*)(mBuffer + pos) = w[0];
    mPos += 4;
    *(u32*)(mBuffer + mPos) = w[1];
    mPos += 4;
    return *this;
}

mtStreamOutputBuffer& mtNetStreamOutputBuffer::Write(float v) {
    u32 pos = mPos;
    if (pos + 4 > mSize) {
        SetError(8);
        return *this;
    }
    *(u32*)(mBuffer + pos) = *(u32*)&v;
    mPos += 4;
    return *this;
}

#define NETWRITE(type, code)                                         \
    mtStreamOutputBuffer& mtNetStreamOutputBuffer::Write(type v) {   \
        if (mPos + sizeof(type) > mSize) {                           \
            SetError(code);                                          \
            return *this;                                            \
        }                                                            \
        *(type*)(mBuffer + mPos) = v;                                \
        mPos += sizeof(type);                                        \
        return *this;                                                \
    }

NETWRITE(int, 6)
NETWRITE(short, 5)
NETWRITE(signed char, 4)
NETWRITE(unsigned int, 2)
NETWRITE(unsigned short, 1)
NETWRITE(unsigned char, 0)

#ifndef MODULE_SERVER
// ---- the cipher modules ----------------------------------------------------
#include "shared/mtCipherModule.inc"
#include "shared/mpsCipherManager.inc"
#else
// ---- mtIntervalTimer --------------------------------------------------------
#include "shared/mtIntervalTimer.inc"
#endif

// ---- mpsCommunicationModule ------------------------------------------------
#include "shared/mpsCommunicationModule.inc"

// ---- the network ------------------------------------------------------------
#pragma readonly_strings on
#include "shared/mpsNetwork.inc"
#pragma readonly_strings reset

// ---- the ping manager and messages ------------------------------------------
#include "shared/mpsPing.inc"

#ifdef MODULE_SERVER
// ---- the server's messages, ciphers and auth -------------------------------
#include "shared/mpsServer.inc"
#include "shared/mpsCipherManager.inc"
#include "shared/mpsServer2.inc"
#include "shared/mtCipherModule.inc"
#include "shared/mpsAuth.inc"
#endif
