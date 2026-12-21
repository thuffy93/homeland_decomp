// The network library's input stream (reads from a buffer) and the
// out-of-line mtString (old MSL basic_string<char>) members.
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
// The original addresses every string with its own lis/addi pair, even in
// replace, where three distinct strings would make GC/1.3.2 address them
// from one pooled base register.
#pragma pool_data off
// (The terminators written. NONMATCHING: the original has them after the
// vtables, as if created while instantiating a template; MWCC emits these
// in definition order. They look like the constant temporaries MWCC puts in
// .data when a constant is bound to a const char& (one 1-byte object per use
// site, as with a char_traits-style assign(c1, char())): written that way here
// they land between sError and the RTTI, and only inside a class template
// member, instantiated at the end of the TU, do they follow the vtable (checked
// with a test TU). So mtString was probably basic_string<char>; .data scores
// worse with the temporaries alone, so the statics stay.)
#pragma explicit_zero_data on
static char sEos0 = 0;
static char sEos1 = 0;
static char sEos2 = 0;
static char sEos3 = 0;
#pragma explicit_zero_data off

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

// ---- mtStreamInputBuffer ---------------------------------------------------

int mtStreamInputBuffer::sError = -1;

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

// ---- mtString --------------------------------------------------------------


static inline mtString::Rep* NewRep(const u32& n) {
    mtString::Rep* r = (mtString::Rep*)HeapAllocFailed(sizeof(mtString::Rep));
    if (!r) {
        fprintf(stderr, "Memory allocation failure");
        abort();
    }
    new (r) mtString::Rep(n);
    return r;
}

static inline char* NewChars(u32 n) {
    char* p = (char*)HeapAllocFailed(n);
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

// The rep to write to: r itself, or a copy of it (size n) if it is shared.
static inline mtString::Rep* Unshare(mtString::Rep* r, const u32& n, bool keep) {
    if (r->mRefs <= 1) {
        return r;
    }
    mtString::Rep* copy = NewRep(n);
    r->mRefs--;
    if (keep) {
        memcpy(copy->mData, r->mData, Min(n, r->mLength) + 1);
        copy->mLength = r->mLength;
    }
    return copy;
}

// NONMATCHING: the original reloads mCapacity before comparing newCap with it.
// Tried without effect: mCapacity read through an inline at each of its three
// reads (on r or mRep), the reallocation as a Reserve(r, want) inline (want
// by value or reference), a for or do-while doubling loop, cap <<= 1.
void mtString::resize(u32 n, bool keep) {
    if (n > max_size()) {
        fprintf(stderr, "basic_string::length error.  Resizing out of range\n");
        abort();
    }
    if (mRep->mRefs > 1) {
        u32 size = n;
        mRep = Unshare(mRep, size, keep);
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

void mtString::init(const char* begin, const char* end, const Alloc& a, Tag t) {
    Rep* r = (Rep*)HeapAllocFailed(sizeof(Rep));
    if (!r) {
        fprintf(stderr, "Memory allocation failure");
        abort();
    }
    mRep = r;
    u32 n = end - begin;
    new (mRep) Rep(n);
    memcpy(mRep->mData, begin, n);
    mRep->mLength = n;
    mRep->mData[n] = sEos2;
}

mtString::mtString(const char* s, u32 n, const Alloc& a) {
    mRep = 0;
    if (n > max_size()) {
        fprintf(stderr, "string constructor: n > max_size\n");
        abort();
    }
    init(s, s + n, a, Tag());
}

mtString::~mtString() {
    Release();
}

mtString& mtString::erase(u32 pos, u32 n) {
    return replace(pos, n, 0, 0);
}

// NONMATCHING: the original loads mRefs again for the increment after testing
// it. Testing it through an identity inline on the rep
// (static inline u32 Refs(const Rep* r) { return r->mRefs; }, if (Refs(r) != 0))
// makes this exact in both modules; left out as a wrapper. No effect: ++ or +=,
// an AddRef/Grab inline for the increment, the test through str.mRep, == 0
// with the branches swapped, optimizer pragmas. The whole share-or-copy step
// as an inline is worse.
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
            Rep* copy = (Rep*)HeapAllocFailed(sizeof(Rep));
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
    } else if (this == &str) {
        erase(0, pos);
        resize(len, true);
    } else {
        resize(len, false);
        memcpy(mRep->mData, str.mRep->mData + pos, len);
    }
    return *this;
}

// The fill character reaches memset zero-extended (clrlwi, not extsb), and the
// in-place move reads its source through a const char* of its own (the
// original adds pos + n to the data pointer instead of sharing data + pos
// with the destination).
// NONMATCHING: in the copy path's tail memcpy the two mData loads take r7/r6,
// the original r6/r7 (the source is loaded first). Reading the source through
// an identity inline on the rep (static inline char* Chars(Rep* r) { return
// r->mData; }, Chars(mRep) + pos + n) makes this exact in both modules; left out
// as a wrapper. No effect: a named local for the source, destination or count,
// parenthesised or reordered sums, a const char* source, an inline copy helper,
// data()/length() inlines on the string.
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
            memset(r->mData + pos, (unsigned char)c, n2);
        }
        memcpy(r->mData + pos + n2, mRep->mData + pos + n, mRep->mLength - (pos + n));
        r->mData[newLength] = sEos0;
        r->mLength = newLength;
        Release();
        mRep = r;
    } else {
        const char* src = mRep->mData;
        memmove(mRep->mData + pos + n2, src + pos + n, len - (pos + n));
        if (n2) {
            memset(mRep->mData + pos, (unsigned char)c, n2);
        }
        mRep->mData[newLength] = sEos1;
        mRep->mLength = newLength;
    }
    return *this;
}

mtStreamInputBuffer::mtStreamInputBuffer() {
    mBuffer = 0;
    mSize = 0;
    mPos = 0;
}

mtStreamInputBuffer::~mtStreamInputBuffer() {}

void mtStreamInputBuffer::Attach(u8* buffer, u32 size) {
    if (buffer) {
        mBuffer = buffer;
        mSize = size;
        mPos = 0;
    }
}

u8* mtStreamInputBuffer::Detach() {
    u8* buffer = mBuffer;
    mBuffer = 0;
    mSize = 0;
    mPos = 0;
    return buffer;
}

#if defined(MODULE_SERVER)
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

#if defined(MODULE_SERVER)
u32 mtStreamInputBuffer::Seek(int offset, int whence) {
    u32 pos;
    if (FindPosition(mSize, mPos, offset, whence, pos)) {
        mPos = pos;
    }
    return mPos;
}
#endif

void mtStreamInputBuffer::SetError(int error) {
    sError = error;
}

READ(unsigned char, 0)

READ(unsigned short, 1)

READ(unsigned int, 2)

READ(signed char, 4)

READ(short, 5)

READ(int, 6)

READ(float, 8)

READ(double, 9)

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
        if ((int)mBuffer[i] == 0) {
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

