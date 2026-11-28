// The network library's network-order input stream.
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

// ---- mtNetStreamInputBuffer ------------------------------------------------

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

NETREAD(unsigned char, 0)

NETREAD(unsigned short, 1)

NETREAD(unsigned int, 2)

NETREAD(signed char, 4)

NETREAD(short, 5)

NETREAD(int, 6)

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

#if !defined(MODULE_SERVER) && !defined(MODULE_SERVER)
mtNetStreamInputBuffer::~mtNetStreamInputBuffer() {}
#endif

