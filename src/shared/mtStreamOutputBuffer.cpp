// The network library's core (client and server): its memory managers, the
// stream buffers the messages are read from and written to, the cipher
// modules (client), the communication module (the session) and its send and
// receive buffers, and the ping manager. Class names are from their RTTI;
// member names are placeholders.
// NONMATCHING: draft.
#include "types.h"
#include "game/mtStream.h"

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

int mtStreamInputBuffer::sError = -1;

void mtStreamInputBuffer::ReadString(void* out) {}

#define READ(type, code)                         \
    void mtStreamInputBuffer::Read(type& out) {  \
        if (mPos + sizeof(type) > mSize) {       \
            sError = code;                       \
            return;                              \
        }                                        \
        out = *(type*)(mBuffer + mPos);          \
        mPos += sizeof(type);                    \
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
