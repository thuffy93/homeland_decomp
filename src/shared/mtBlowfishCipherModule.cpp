// The network library's Blowfish cipher module.
// NONMATCHING: KeySchedule only (99.5%). The S-box unmask loop gets the outer base pointer
// and the inner walking pointer in swapped registers (r4/r3 instead of r3/r4); the rest is exact.
// Tried without effect: j+i*0x400 / (i<<10)+j / pointer-plus-index forms, block-scoped vs
// function-scoped j, swapped loop counters, u32 counters, a [4][0x400] table with
// sBlowfishS[i][j], an inline unmask helper, u8 casts on the constant, declorder.py;
// per-row pointer variables (s[j], *s++, s += 0x400) are worse. 2026-12-23, also without effect:
// the loop or the row in an inline taking the row, a table-pointer local, a reference or pointer
// to the byte, u32 rows viewed as bytes, the loop counters' roles or scopes exchanged; one flat
// loop, a row-pointer inline, u16 counters and counting down are worse. mwcc-debugger does not
// support this compiler version, so no allocation dump.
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

#include "shared/mtBlowfishTables.inc"

static void Decipher(const u32* P, u32* const* S, u32* xl, u32* xr);
static void Encipher(const u32* P, u32* const* S, u32* xl, u32* xr);
static u8 KeySchedule(u32** P, u32*** S, const u8* key, u16 length);

// (The words go through byte-swapped.)
static inline u32 Swap(u32 x) {
    union {
        u32 w;
        u8 b[4];
    } a, b;
    a.w = x;
    b.b[0] = a.b[3];
    b.b[1] = a.b[2];
    b.b[2] = a.b[1];
    b.b[3] = a.b[0];
    return b.w;
}

typedef union {
    u32 w;
    u8 b[4];
} BlowfishWord;

#define BF_F(x) (((S[0][(x).b[0]] + S[1][(x).b[1]]) ^ S[2][(x).b[2]]) + S[3][(x).b[3]])

static void Decipher(const u32* P, u32* const* S, u32* xl, u32* xr);

static void Encipher(const u32* P, u32* const* S, u32* xl, u32* xr);

static u8 KeySchedule(u32** P, u32*** S, const u8* key, u16 length);

static u8 KeySchedule(u32** P, u32*** S, const u8* key, u16 length) {
    int i;
    static u8 sDecoded = 0;
    if (!sDecoded) {
        for (i = 0; i < 0x48; i++) {
            sBlowfishP[i] ^= 0xB2;
        }
        for (i = 0; i < 4; i++) {
            for (int j = 0; j < 0x400; j++) {
                sBlowfishS[i * 0x400 + j] ^= 0xB2;
            }
        }
        sDecoded = 1;
    }
    memcpy(*P, sBlowfishP, 0x48);
    for (i = 0; i < 4; i++) {
        memcpy((*S)[i], sBlowfishS + i * 0x400, 0x400);
    }
    int j = 0;
    BlowfishWord data;
    for (i = 0; i < 18; i++) {
        data.w = 0;
        data.b[0] = key[j];
        data.b[1] = key[(j + 1) % length];
        data.b[2] = key[(j + 2) % length];
        data.b[3] = key[(j + 3) % length];
        (*P)[i] ^= data.w;
        j = (j + 4) % length;
    }
    u32 l = 0;
    u32 r = 0;
    for (i = 0; i < 18; i += 2) {
        Encipher(*P, *S, &l, &r);
        (*P)[i] = l;
        (*P)[i + 1] = r;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x100; j += 2) {
            Encipher(*P, *S, &l, &r);
            (*S)[i][j] = l;
            (*S)[i][j + 1] = r;
        }
    }
    return 1;
}

mtBlowfishCipherModule::mtBlowfishCipherModule() {
    mP = 0;
    mS = 0;
}

mtBlowfishCipherModule::~mtBlowfishCipherModule() {
    if (mP) {
        mtHeapFree(mP);
        mP = 0;
    }
    if (mS) {
        for (int i = 0; i < 4; i++) {
            if (mS[i]) {
                mtHeapFree(mS[i]);
            }
        }
        mtHeapFree(mS);
        mS = 0;
    }
}

void mtBlowfishCipherModule::Reserve(u16 capacity) {
    mtCipherModule::Reserve(capacity);
    mtHeapReserve(0x48);
    mtHeapReserve(0x10);
    for (int i = 0; i < 4; i++) {
        mtHeapReserve(0x400);
    }
}

u8 mtBlowfishCipherModule::Create(u16 capacity) {
    if (!mtCipherModule::Create(capacity)) {
        return 0;
    }
    mP = (u32*)mtHeapAlloc(0x48);
    mS = (u32**)mtHeapAlloc(0x10);
    if (!mP || !mS) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        mS[i] = (u32*)mtHeapAlloc(0x400);
        if (!mS[i]) {
            return 0;
        }
    }
    return 1;
}

u8 mtBlowfishCipherModule::SetKey(const u8* key, u16 length) {
    if (mtCipherModule::SetKey(key, length)) {
        return KeySchedule(&mP, &mS, key, length);
    }
    return 0;
}

static void Encipher(const u32* P, u32* const* S, u32* xl, u32* xr) {
    BlowfishWord l, r;
    l.w = *xl;
    l.w ^= P[0];
    r.w = *xr;
    r.w ^= BF_F(l) ^ P[1];
    l.w ^= BF_F(r) ^ P[2];
    r.w ^= BF_F(l) ^ P[3];
    l.w ^= BF_F(r) ^ P[4];
    r.w ^= BF_F(l) ^ P[5];
    l.w ^= BF_F(r) ^ P[6];
    r.w ^= BF_F(l) ^ P[7];
    l.w ^= BF_F(r) ^ P[8];
    r.w ^= BF_F(l) ^ P[9];
    l.w ^= BF_F(r) ^ P[10];
    r.w ^= BF_F(l) ^ P[11];
    l.w ^= BF_F(r) ^ P[12];
    r.w ^= BF_F(l) ^ P[13];
    l.w ^= BF_F(r) ^ P[14];
    r.w ^= BF_F(l) ^ P[15];
    l.w ^= BF_F(r) ^ P[16];
    r.w ^= P[17];
    *xr = l.w;
    *xl = r.w;
}

u8 mtBlowfishCipherModule::Encrypt(const u8* in, u32 size, u8* out, u32* outSize) {
    if (!out) {
        return 0;
    }
    u32 total;
    u32 blocks;
    if (size & 7) {
        u8* p = out + size;
        blocks = (size >> 3) + 1;
        total = blocks * 8;
        switch (total - size) {
        case 7:
            *p++ = 0;
        case 6:
            *p++ = 0;
        case 5:
            *p++ = 0;
        case 4:
            *p++ = 0;
        case 3:
            *p++ = 0;
        case 2:
            *p++ = 0;
        case 1:
            *p = 0;
        }
    } else {
        blocks = size >> 3;
        total = size;
    }
    if (*outSize < total) {
        return 0;
    }
    memcpy(out, in, size);
    u32* p = (u32*)out;
    for (u32 i = 0; i < blocks; i++) {
        p[0] = Swap(p[0]);
        p[1] = Swap(p[1]);
        Encipher(mP, mS, &p[0], &p[1]);
        p[0] = Swap(p[0]);
        p[1] = Swap(p[1]);
        p += 2;
    }
    *outSize = total;
    return 1;
}

static void Decipher(const u32* P, u32* const* S, u32* xl, u32* xr) {
    BlowfishWord l, r;
    l.w = *xl;
    l.w ^= P[17];
    r.w = *xr;
    r.w ^= BF_F(l) ^ P[16];
    l.w ^= BF_F(r) ^ P[15];
    r.w ^= BF_F(l) ^ P[14];
    l.w ^= BF_F(r) ^ P[13];
    r.w ^= BF_F(l) ^ P[12];
    l.w ^= BF_F(r) ^ P[11];
    r.w ^= BF_F(l) ^ P[10];
    l.w ^= BF_F(r) ^ P[9];
    r.w ^= BF_F(l) ^ P[8];
    l.w ^= BF_F(r) ^ P[7];
    r.w ^= BF_F(l) ^ P[6];
    l.w ^= BF_F(r) ^ P[5];
    r.w ^= BF_F(l) ^ P[4];
    l.w ^= BF_F(r) ^ P[3];
    r.w ^= BF_F(l) ^ P[2];
    l.w ^= BF_F(r) ^ P[1];
    r.w ^= P[0];
    *xl = r.w;
    *xr = l.w;
}

u8 mtBlowfishCipherModule::Decrypt(const u8* in, u32 size, u8* out, u32* outSize) {
    if (!out) {
        return 0;
    }
    if (size & 7) {
        return 0;
    }
    if (*outSize < size) {
        return 0;
    }
    memcpy(out, in, size);
    u32* p = (u32*)out;
    for (u32 i = 0; i < size >> 3; i++) {
        p[0] = Swap(p[0]);
        p[1] = Swap(p[1]);
        Decipher(mP, mS, &p[0], &p[1]);
        p[0] = Swap(p[0]);
        p[1] = Swap(p[1]);
        p += 2;
    }
    *outSize = size;
    return 1;
}

