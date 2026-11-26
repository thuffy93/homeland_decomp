#ifndef GAME_MTSTREAM_H
#define GAME_MTSTREAM_H

// The network library's core classes (mtStreamOutputBuffer.cpp; the class
// names are from their RTTI, member names are placeholders). Client and
// server share them; the library is built without the game prefix.

#include "types.h"

inline void* operator new(u32, void* p) { return p; }

// A fixed block handed out in order; the sizes the library will need are
// counted first (Reserve) so the block can be sized before Init.
class mtStaticMemoryManager {
public:
    mtStaticMemoryManager();
    virtual ~mtStaticMemoryManager();

    void Free(void* p);
    void* Alloc(u32 size);
    void Release();
    u8* Init(void* mem, u32 size);
    u32 GetSize();
    u8 Unreserve(u32 size);
    void Reserve(u32 size);

    /* 0x04 */ u8 mInitialized;
    /* 0x08 */ u8* mBase;
    /* 0x0C */ u32 mSize;
    /* 0x10 */ u32 mFree;
    /* 0x14 */ u8* mCur;
};

class mtDynamicMemoryManager {
public:
    mtDynamicMemoryManager();
    virtual ~mtDynamicMemoryManager();

    /* 0x04 */ u8 m4;
};

// The library heap (client mpsClientCipherManager.cpp; the server's unit
// before this one).
#ifdef MODULE_SERVER
#define mtHeapFree fn_4_EE1BC
#define mtHeapAlloc fn_4_EE1E8
#define mtHeapReserve fn_4_EE2C4
#else
#define mtHeapFree fn_3_A1BD8
#define mtHeapAlloc fn_3_A1C04
#define mtHeapReserve fn_3_A1CE0
#endif
extern "C" {
void mtHeapFree(void* p);
void* mtHeapAlloc(u32 size);
void mtHeapReserve(u32 size);
}

// The base of the library's objects: they live in the library heap.
class mtObject_static {
public:
    static void* operator new(u32 size) { return mtHeapAlloc(size); }
    static void operator delete(void* p) { mtHeapFree(p); }
    virtual ~mtObject_static() {}
};

// The library's strings: the old MSL basic_string<char> (a shared,
// reference-counted rep), written out by hand for its out-of-line instances.
extern "C" void* fn_80017D84(u32 size); // operator new (main.dol)

class mtString {
public:
    struct Rep {
        Rep(u32 n);
        ~Rep() { operator delete(mData); }
        void Sharable() { mRefs = mRefs != 0 ? mRefs : 1; }

        /* 0x0 */ u32 mLength;
        /* 0x4 */ u32 mCapacity;
        /* 0x8 */ u32 mRefs;  // (0: not shared)
        /* 0xC */ char* mData;
    };
    struct Alloc {
        Alloc() {}
    };
    struct Tag {
        Tag() {}
    };

    mtString(const char* s, u32 n, const Alloc& a = Alloc());
    ~mtString();
    mtString& replace(u32 pos, u32 n1, u32 n2, char c);
    mtString& assign(const mtString& str, u32 pos, u32 n);
    mtString& erase(u32 pos, u32 n);
    void init(const char* begin, const char* end, const Alloc& a, Tag t);
    void resize(u32 n, bool keep);
    void Release() {
        Rep* r = mRep;
        if (r->mRefs == 0) {
            r->Sharable();
        }
        mRep = --r->mRefs == 0 ? r : 0;
        if (mRep) {
            mRep->~Rep();
            operator delete(mRep);
        }
    }

    /* 0x0 */ Rep* mRep;
};

// Reads values from a buffer; a read past the end sets the error to the
// value's type code instead.
class mtStreamInputBuffer : public mtObject_static {
public:
    mtStreamInputBuffer();
    virtual ~mtStreamInputBuffer();
    virtual mtStreamInputBuffer& Read(unsigned char& out);
    virtual mtStreamInputBuffer& Read(unsigned short& out);
    virtual mtStreamInputBuffer& Read(unsigned int& out);
    virtual mtStreamInputBuffer& Read(signed char& out);
    virtual mtStreamInputBuffer& Read(short& out);
    virtual mtStreamInputBuffer& Read(int& out);
    virtual mtStreamInputBuffer& Read(float& out);
    virtual mtStreamInputBuffer& Read(double& out);
    virtual mtStreamInputBuffer& Read(mtString& out);

    void SetError(int error);
    u8* Detach();
    void Attach(u8* buffer, u32 size);

    static int sError;

    /* 0x04 */ u8* mBuffer;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 mPos;
};

// The same for a message (word-wise, unaligned-safe).
class mtNetStreamInputBuffer : public mtStreamInputBuffer {
public:
    virtual ~mtNetStreamInputBuffer();
    virtual mtStreamInputBuffer& Read(unsigned char& out);
    virtual mtStreamInputBuffer& Read(unsigned short& out);
    virtual mtStreamInputBuffer& Read(unsigned int& out);
    virtual mtStreamInputBuffer& Read(signed char& out);
    virtual mtStreamInputBuffer& Read(short& out);
    virtual mtStreamInputBuffer& Read(int& out);
    virtual mtStreamInputBuffer& Read(float& out);
    virtual mtStreamInputBuffer& Read(double& out);
    virtual mtStreamInputBuffer& Read(mtString& out);
};

// Writes values into a buffer.
class mtStreamOutputBuffer : public mtObject_static {
public:
    mtStreamOutputBuffer();
    virtual ~mtStreamOutputBuffer();
    virtual mtStreamOutputBuffer& Write(unsigned char v);
    virtual mtStreamOutputBuffer& Write(unsigned short v);
    virtual mtStreamOutputBuffer& Write(unsigned int v);
    virtual mtStreamOutputBuffer& Write(float v);
    virtual mtStreamOutputBuffer& Write(double v);
    virtual mtStreamOutputBuffer& Write(signed char v);
    virtual mtStreamOutputBuffer& Write(short v);
    virtual mtStreamOutputBuffer& Write(int v);
    virtual mtStreamOutputBuffer& Write(const char* s);
    virtual mtStreamOutputBuffer& Write(const mtString& s);

    void SetError(int error);
    // Copies data in at an offset from the start, end or cursor (whence
    // 0-2); returns the size copied or -1.
    int Write(const void* data, int size, int offset, int whence);
    u8* Detach();
    void Attach(u8* buffer, u32 size);

    static int sError;

    /* 0x04 */ u8* mBuffer;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 mPos;
};

class mtNetStreamOutputBuffer : public mtStreamOutputBuffer {
public:
    virtual ~mtNetStreamOutputBuffer();
    virtual mtStreamOutputBuffer& Write(unsigned char v);
    virtual mtStreamOutputBuffer& Write(unsigned short v);
    virtual mtStreamOutputBuffer& Write(unsigned int v);
    virtual mtStreamOutputBuffer& Write(float v);
    virtual mtStreamOutputBuffer& Write(double v);
    virtual mtStreamOutputBuffer& Write(signed char v);
    virtual mtStreamOutputBuffer& Write(short v);
    virtual mtStreamOutputBuffer& Write(int v);
    virtual mtStreamOutputBuffer& Write(const char* s);
    virtual mtStreamOutputBuffer& Write(const mtString& s);
};

// A cipher holding its key (kept XORed with 0x17).
class mtCipherModule : public mtObject_static {
public:
    mtCipherModule();
    virtual ~mtCipherModule();
    virtual u8 Create(u16 capacity);
    virtual u8 SetKey(const u8* key, u16 length);
    virtual u8 GetKey(u8* out, u16* length);
    virtual u8 Encrypt(const u8* in, u32 size, u8* out, u32* outSize) = 0;
    virtual u8 Decrypt(const u8* in, u32 size, u8* out, u32* outSize) = 0;

    static void Reserve(u16 capacity);

    /* 0x4 */ u8* mKey;
    /* 0x8 */ u16 mCapacity;
    /* 0xA */ u16 mLength;
};

// Blowfish (ECB, each word byte-swapped: the little-endian layout).
class mtBlowfishCipherModule : public mtCipherModule {
public:
    mtBlowfishCipherModule();
    virtual ~mtBlowfishCipherModule();
    virtual u8 Create(u16 capacity);
    virtual u8 SetKey(const u8* key, u16 length);
    virtual u8 Encrypt(const u8* in, u32 size, u8* out, u32* outSize);
    virtual u8 Decrypt(const u8* in, u32 size, u8* out, u32* outSize);

    static void Reserve(u16 capacity);

    /* 0x0C */ u32* mP;   // [18]
    /* 0x10 */ u32** mS;  // [4][256]
};

// A session's ciphers: the handshake key exchange and, after it, each
// message as {u16 checksum, u32 sequence, u16 length, data} encrypted.
class mpsCipherManager : public mtObject_static {
public:
    mpsCipherManager();
    virtual ~mpsCipherManager();
    // Client: our hello (our send key, under the handshake key).
    virtual u8 MakeHello(u8* out, u32* outSize);
    // Server: takes a hello, answers with it and its own key.
    virtual u8 Accept(const u8* in, u32 size, u8* out, u32* outSize);
    // Client: checks the answer, takes the server's key, echoes it.
    virtual u8 Respond(const u8* in, u32 size, u8* out, u32* outSize);
    // Server: checks the echo.
    virtual u8 CheckEcho(const u8* in, u32 size);
    virtual u8 Encrypt(const u8* in, u32 size, u8* out, u32* outSize);
    virtual u8 Decrypt(const u8* in, u32 size, u8* out, u32* outSize);

    u8 Setup(mtCipherModule* key, mtCipherModule* sendKey, mtCipherModule* recvKey, u16 sendLength, u16 recvLength, u32 blockLength);
    static void Reserve(u16 sendLength, u16 recvLength, u32 blockLength);

    u8 SetRecvKey(const u8* data, u16 size) {
        if (mRecvKey->SetKey(data, size)) {
            mRecvSeq = 0;
            return 1;
        }
        return 0;
    }

    /* 0x04 */ mtCipherModule* mKey;     // the handshake key
    /* 0x08 */ mtCipherModule* mSendKey;
    /* 0x0C */ mtCipherModule* mRecvKey;
    /* 0x10 */ u8* mBuffer;
    /* 0x14 */ u32 mBufferSize;
    /* 0x18 */ u8* mKeyBuffer;
    /* 0x1C */ u8* mKeyBuffer2;
    /* 0x20 */ u16 mKeyBufferSize;
    /* 0x24 */ u32 mSendSeq;
    /* 0x28 */ u8 mRekeyPending; // (the send sequence wrapped)
    /* 0x2C */ u32 mRecvSeq;
};

#endif
