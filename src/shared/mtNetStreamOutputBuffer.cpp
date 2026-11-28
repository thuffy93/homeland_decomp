// The network library's network-order output stream.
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

// ---- mtNetStreamOutputBuffer -----------------------------------------------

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

NETWRITE(unsigned char, 0)

NETWRITE(unsigned short, 1)

NETWRITE(unsigned int, 2)

NETWRITE(signed char, 4)

NETWRITE(short, 5)

NETWRITE(int, 6)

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

#if !defined(MODULE_SERVER) && !defined(MODULE_SERVER)
mtNetStreamOutputBuffer::~mtNetStreamOutputBuffer() {}
#endif

