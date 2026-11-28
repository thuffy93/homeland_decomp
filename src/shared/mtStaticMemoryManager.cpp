// The network library's static memory manager: blocks carved from one
// buffer, each with its size in the word before it.
// NONMATCHING: draft.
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

mtStaticMemoryManager::mtStaticMemoryManager() {
    mInitialized = 0;
    mBase = 0;
    mSize = 0;
    mFree = 0;
    mCur = 0;
}

mtStaticMemoryManager::~mtStaticMemoryManager() {}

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

u32 mtStaticMemoryManager::GetSize() {
    return mSize;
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

void mtStaticMemoryManager::Release() {
    mBase = 0;
    mSize = 0;
    mFree = 0;
    mCur = 0;
    mInitialized = 0;
}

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

void mtStaticMemoryManager::Free(void* p) {}

