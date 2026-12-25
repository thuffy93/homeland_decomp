// main.dol 0x80019FA8-0x8001A1A4: SerLoaderDisk, a buffered loader over a
// whole disc file read into a heap block.
#include "game/main/SerLoader.h"

// The disc file system (disc_system.cpp).
extern "C" {
void BeginDiscReads(void);                                     // locks the disc
u32 DiscFileSizeAligned(int file);                                  // file size
void QueueDiscRead(int file, void* dst, u32 offset, int arg); // reads a file
void WaitDiscReads(void);                                     // unlocks the disc
void* GameHeapAlloc(int heap, u32 size);                      // heap alloc
}

SerLoaderDisk::SerLoaderDisk(int file, u32 arg, int heap) : SerLoaderBuffered(0, arg) {
    BeginDiscReads();
    mSize = DiscFileSizeAligned(file);
    mData = GameHeapAlloc(heap, mSize);
    if (mData == 0) {
        while (true) {}
    }
    QueueDiscRead(file, mData, 0, heap);
    WaitDiscReads();
    mBuffer = (u8*)mData;
}

SerLoaderDisk::~SerLoaderDisk() {
    if (mData != 0) {
        GameHeapFree(mData);
        mData = 0;
    }
}
