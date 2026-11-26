#ifndef GAME_MTSTREAM_H
#define GAME_MTSTREAM_H

// The network library's core classes (mtStreamOutputBuffer.cpp; the class
// names are from their RTTI, member names are placeholders). Client and
// server share them; the library is built without the game prefix.

#include "types.h"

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
#else
#define mtHeapFree fn_3_A1BD8
#define mtHeapAlloc fn_3_A1C04
#endif
extern "C" {
void mtHeapFree(void* p);
void* mtHeapAlloc(u32 size);
}

// The base of the library's objects: they live in the library heap.
class mtObject_static {
public:
    static void* operator new(u32 size) { return mtHeapAlloc(size); }
    static void operator delete(void* p) { mtHeapFree(p); }
    virtual ~mtObject_static() {}
};

// Reads values from a buffer; a read past the end sets the error to the
// value's type code instead.
class mtStreamInputBuffer : public mtObject_static {
public:
    mtStreamInputBuffer();
    virtual ~mtStreamInputBuffer();
    virtual void Read(unsigned char& out);
    virtual void Read(unsigned short& out);
    virtual void Read(unsigned int& out);
    virtual void Read(signed char& out);
    virtual void Read(short& out);
    virtual void Read(int& out);
    virtual void Read(float& out);
    virtual void Read(double& out);
#ifdef MT_HAVE_STRING
    virtual void Read(mtString& out);
#else
    virtual void ReadString(void* out);
#endif

    void SetError(int error);
    u8* Detach();
    void Attach(u8* buffer, u32 size);

    static int sError;

    /* 0x04 */ u8* mBuffer;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 mPos;
};

#endif
