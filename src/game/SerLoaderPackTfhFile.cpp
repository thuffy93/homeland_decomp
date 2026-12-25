// main.dol 0x8001A354-0x8001A608: SerLoaderPackTfhFile, a buffered loader
// over one entry of a TFH pack file: the file is read whole, and the entry
// is looked up by id in its table of big-endian offsets.
#include "game/main/SerLoader.h"

// The disc file system (disc_system.cpp).
extern "C" {
void BeginDiscReads(void);                                     // locks the disc
u32 DiscFileSizeAligned(int file);                                  // file size
void QueueDiscRead(int file, void* dst, u32 offset, int arg); // reads a file
void WaitDiscReads(void);                                     // unlocks the disc
void* GameHeapAlloc(int heap, u32 size);                      // heap alloc
}

SerLoaderPackTfhFile::SerLoaderPackTfhFile(int file, u32 id, u32 arg) : SerLoaderBuffered(0, arg) {
    BeginDiscReads();
    mFileSize = DiscFileSizeAligned(file);
    mData = (u8*)GameHeapAlloc(4, mFileSize);
    if (mData == 0) {
        while (true) {}
    }
    QueueDiscRead(file, mData, 0, 4);
    WaitDiscReads();
    u32 count = ReadU32(0);
    u32 pos;
    u32 i = 0;
    pos = 4;
    for (; i < count; i++) {
        u32 entry = ReadU32(pos);
        pos += 4;
        if (id == ReadU32(entry)) {
            mBuffer = mData + entry;
            mSize = ReadU32(pos) - entry;
            return;
        }
    }
    while (true) {}
}

SerLoaderPackTfhFile::~SerLoaderPackTfhFile() {
    if (mData != 0) {
        GameHeapFree(mData);
        mData = 0;
    }
}

u32 SerLoaderPackTfhFile::ReadU32(u32 offset) {
    if (offset + 4 > mFileSize) {
        while (true) {}
    }
    return (mData[offset] << 24) | (mData[offset + 1] << 16) | (mData[offset + 2] << 8) | mData[offset + 3];
}
