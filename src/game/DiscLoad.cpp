// main.dol 0x800241D8-0x80024600: DiscLoad (the class name from its RTTI), one
// queued file read of the disc system (disc_system.cpp), allocated from its own
// pool. The unit opens with the constructor of disc_system.cpp's request ring
// (DiscQueue), which that unit's __sinit calls out of line. Method and member
// names are guesses.

extern "C" {
// disc_system.cpp: the disc system.
void* AllocDiscLoad(unsigned long size); // the request pool
void PopFinishedDiscLoad(void);
void* PeekDiscQueue(void);
u8 AreDiscReadsDone(void);
void EndDiscReads(void);
u32 DiscFileSize(int file);
u32 DiscFileSizeAligned(int file);
int StartDiscFileRead(int file, void* buffer, void* request);
int StartDiscPartRead(int file, void* buffer, void* request, u32 size, u32 offset);
extern int gFinishedDiscReads;
// heaps.cpp: the game heap.
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
extern u8 gHeapAllocFromTail;
// AMemManager.cpp: decompression.
void* DecompressComp(void* data, u32 size);
}

#include "game/main/DiscLoad.h"

DiscQueue::DiscQueue() {
    Clear();
}

void* DiscLoad::operator new(unsigned long size) {
    return AllocDiscLoad(size);
}

void DiscLoad::operator delete(void* p) {
    if (PeekDiscQueue() != p) {
        while (true) {
        }
    }
    PopFinishedDiscLoad();
    if (AreDiscReadsDone()) {
        EndDiscReads();
    }
}

DiscLoad::DiscLoad(int file, void* buffer, Callback callback, u8 heap) {
    Init(file, buffer, callback, heap);
    mSize = 0;
    mOffset = 0;
}

DiscLoad::DiscLoad(int file, void* buffer, Callback callback, u8 heap, u32 size, u32 offset) {
    Init(file, buffer, callback, heap);
    mSize = size;
    mOffset = offset;
}

DiscLoad::~DiscLoad() {
    mState = 0;
    mBuffer = 0;
    mC = 0;
}

u32 DiscLoad::GetFileSize() {
    return DiscFileSize(mFile);
}

u32 DiscLoad::GetLoadSize() {
    if (mSize == 0) {
        return DiscFileSizeAligned(mFile);
    }
    return mSize;
}

int DiscLoad::Start() {
    int result = 0;
    mState = 2;
    if (mBuffer == 0) {
        if (mHeap == 3) {
            gHeapAllocFromTail = 1;
        }
        mBuffer = GameHeapAlloc(mHeap, GetLoadSize());
        if (mHeap == 3) {
            gHeapAllocFromTail = 0;
        }
    }
    if (mBuffer) {
        if (mSize == 0) {
            result = StartDiscFileRead(mFile, mBuffer, mRequest);
        } else {
            result = StartDiscPartRead(mFile, mBuffer, mRequest, mSize, mOffset);
        }
    }
    return result;
}

void DiscLoad::Decompress() {
    void* data = DecompressComp(mBuffer, GetFileSize());
    if (data != mBuffer) {
        GameHeapFree(mBuffer);
    }
    mBuffer = data;
}

void DiscLoad::Finish() {
    if (mCallback) {
        mCallback(mFile, gFinishedDiscReads, mBuffer);
    }
    mCallback = 0;
}

void DiscLoad::Release() {
    mC = 0;
    mBuffer = 0;
    mCallback = 0;
}
