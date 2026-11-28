// The network library's cipher module base (a key buffer).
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

// ---- mtCipherModule --------------------------------------------------------

mtCipherModule::mtCipherModule() {
    mKey = 0;
    mCapacity = 0;
    mLength = 0;
}

mtCipherModule::~mtCipherModule() {
    if (mKey) {
        mtHeapFree(mKey);
        mKey = 0;
    }
    mCapacity = 0;
    mLength = 0;
}

void mtCipherModule::Reserve(u16 capacity) {
    if (capacity) {
        mtHeapReserve(capacity);
    }
}

u8 mtCipherModule::Create(u16 capacity) {
    if (!capacity) {
        return 0;
    }
    mKey = (u8*)mtHeapAlloc(capacity);
    if (!mKey) {
        return 0;
    }
    mCapacity = capacity;
    mLength = 0;
    return 1;
}

u8 mtCipherModule::SetKey(const u8* key, u16 length) {
    if (mCapacity < length) {
        return 0;
    }
    memcpy(mKey, key, length);
    for (int i = 0; i < length; i++) {
        mKey[i] ^= 0x17;
    }
    mLength = length;
    return 1;
}

u8 mtCipherModule::GetKey(u8* out, u16* length) {
    if (!mKey || !out || *length < mLength) {
        return 0;
    }
    memcpy(out, mKey, mLength);
    u8* p = out;
    for (int i = 0; i < mLength; i++) {
        *p++ ^= 0x17;
    }
    *length = mLength;
    return 1;
}

