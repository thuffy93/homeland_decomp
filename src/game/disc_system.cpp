// main.dol 0x8002327C-0x80024208: the disc system. Reads are queued as
// DiscLoad requests in a ring of 255 (sQueue) and run one after another from
// the DVD callback; the files are numbered: below 0x3C0F they are pieces of
// "all.bin" (lbl_800E52D4 has their offsets), above it the four RELs by name.
// Also the frame loops that wait for the disc, and the drive error messages.
// The unit's data (the file tables, the zone file ranges lbl_800E2EF8 and
// texts and images other units use by their lbl_ names) is generated into
// disc_system_data.inc. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/main/DiscLoad.h"

#define HANG() while (true) {}

struct DVDFileInfo {
    u8 _0[0x3C];
};
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);

void DiscInit();
int DiscOpen(const char* fileName, DVDFileInfo* fileInfo);
int DiscClose(DVDFileInfo* fileInfo);
u32 DiscGetLength(DVDFileInfo* fileInfo);
int DiscReadAsync(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, DVDCallback callback);
int DiscCancelAll();
s32 DiscGetDriveStatus();
struct DVDDiskID;
DVDDiskID* DiscGetID();
void InvalidateCaches();
void EndFrame();

extern "C" {
typedef s64 OSTime;
OSTime OSGetTime(void);
int OSGetResetButtonState(void);
int strncmp(const char* a, const char* b, u32 n);
void ResetMessageBox(void);
u8 IsHeapBusy(void);
void SetLoadingScreenStyle(int a);
void UpdateScreenLayers(void);
void TickLoadingScreen(void);
void UpdateMessageBox(void);
void DrawScreenLayersGroup0(void);
void DrawLoadingScreen(void);
void DrawMessageBox(void);
void ShowMessageBox(const char* msg, int a, int b, int c);
void CloseMessageBox(int a, int b);
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
extern s8 lbl_804D70B0;
extern const char* lbl_804D95DC; // the drive error messages
extern const char* lbl_804D95E0;
extern const char* lbl_804D95E4;
extern const char* lbl_804D95E8;
}

#include "game/disc_system_data.inc"

#define NUM_PACKED 0x3C0F
#define kFileOffsets lbl_800E52D4
#define kNamedFiles ((const char* const*)lbl_8016C460)
#define kPackName lbl_804D5BC0


extern "C" {
DiscLoad* lbl_804D78B0; // the request being read
int lbl_804D78B4;       // the requests finished
u32 lbl_804D78B8;       // when the reads began (high and low words)
u32 lbl_804D78BC;
s8 lbl_804D78C0;        // reads may start
s8 lbl_804D78C1;        // reads are going on
s8 lbl_804D78C2;        // the wait loops may run
s8 lbl_804D78C3;        // set while nothing is loading (no size limit)
s8 lbl_804D78C4;        // the reset button was pressed
s8 lbl_804D78C5;        // watch the drive status
u8 lbl_804D78C6;        // the reads started this frame
}
#define sCurrent lbl_804D78B0

#pragma push
#pragma dont_inline on
static DiscQueue sQueue;
#pragma pop

extern "C" {
void EndDiscReads(void);
u32 DiscFileSize(int file);
u32 DiscFileSizeAligned(int file);
u32 DiscNamedFileSizeAligned(const char* name);
void DiscReadDoneCallback(s32 result, DVDFileInfo* fileInfo);
u8 UpdateDiscReads(void);
u8 ShowDiscDriveError(s32 status);
u8 AreDiscReadsDone(void);
u8 IsDiscDriveFatal(void);
}

extern "C" void InitDiscSystem(void) {
    lbl_804D78C0 = 1;
    lbl_804D78C1 = 0;
    lbl_804D78C2 = 1;
    lbl_804D78C3 = 1;
    lbl_804D78C5 = 1;
    sCurrent = 0;
    lbl_804D78BC = 0;
    lbl_804D78B8 = 0;
    DiscInit();
    ResetMessageBox();
}

extern "C" void BeginDiscReads(void) {
    if (lbl_804D78C1) {
        HANG();
    }
    lbl_804D78C1 = 1;
    OSTime t = OSGetTime();
    lbl_804D78BC = (u32)t;
    lbl_804D78B8 = (u32)(t >> 32);
    lbl_804D78C6 = 0;
    sQueue.Clear();
}

extern "C" void EndDiscReads(void) {
    lbl_804D78C1 = 0;
    lbl_804D78BC = 0;
    lbl_804D78B8 = 0;
}

// A file's size.
extern "C" u32 DiscFileSize(int file) {
    if ((u32)file >= NUM_PACKED) {
        return DiscNamedFileSizeAligned((const char*)lbl_8016C460[file - NUM_PACKED]);
    }
    return kFileOffsets[file + 1] - kFileOffsets[file];
}

// ... rounded up to 32 bytes.
extern "C" u32 DiscFileSizeAligned(int file) {
    return (DiscFileSize(file) + 0x1F) & ~0x1F;
}

extern "C" u32 DiscNamedFileSizeAligned(const char* name) {
    DVDFileInfo info;
    if (!DiscOpen(name, &info)) {
        return 0;
    }
    u32 length = DiscGetLength(&info);
    DiscClose(&info);
    return (length + 0x1F) & ~0x1F;
}

// Queues a read into buffer.
extern "C" int QueueDiscRead(int file, void* buffer, DiscLoad::Callback callback, u8 heap) {
    DiscLoad* d = new DiscLoad(file, buffer, callback, heap);
    return d ? 1 : 0;
}

// Queues a read into a block of heap 1.
extern "C" void* QueueDiscReadHeap1(int file, DiscLoad::Callback callback) {
    void* buffer = GameHeapAlloc(1, DiscFileSizeAligned(file));
    if (buffer) {
        if (!new DiscLoad(file, buffer, callback, 1)) {
            GameHeapFree(buffer);
            buffer = 0;
        }
    }
    return buffer;
}

// Queues a read of size bytes at offset (the whole file if 0), into buffer or
// a block of heap 2.
extern "C" void* QueueDiscReadPartHeap2(int file, DiscLoad::Callback callback, void* buffer, u32 size, u32 offset) {
    void* p = buffer;
    if (!buffer) {
        p = GameHeapAlloc(2, size == 0 ? DiscFileSizeAligned(file) : size);
    }
    if (p) {
        if (!new DiscLoad(file, p, callback, 2, size, offset)) {
            if (!buffer) {
                GameHeapFree(p);
            }
            p = 0;
        }
    }
    return p;
}

// The same into heap 4.
extern "C" void* QueueDiscReadPartHeap4(int file, DiscLoad::Callback callback, void* buffer, u32 size, u32 offset) {
    void* p = buffer;
    if (!buffer) {
        p = GameHeapAlloc(4, size == 0 ? DiscFileSizeAligned(file) : size);
    }
    if (p) {
        if (!new DiscLoad(file, p, callback, 4, size, offset)) {
            if (!buffer) {
                GameHeapFree(p);
            }
            p = 0;
        }
    }
    return p;
}

// Queues a read into a block of heap 3.
extern "C" void* QueueDiscReadHeap3(int file, DiscLoad::Callback callback) {
    void* buffer = GameHeapAlloc(3, DiscFileSizeAligned(file));
    if (buffer) {
        if (!new DiscLoad(file, buffer, callback, 3)) {
            GameHeapFree(buffer);
            buffer = 0;
        }
    }
    return buffer;
}

// The DVD callback: the read is done; start the next one.
extern "C" void DiscReadDoneCallback(s32 result, DVDFileInfo* fileInfo) {
    if (sCurrent) {
        sCurrent->mState = 4;
    }
    if (!IsHeapBusy() && lbl_804D78C0) {
        DiscLoad* next = sQueue.PeekNext();
        if (next) {
            if (!lbl_804D78C3) {
                if (next->GetLoadSize() > 0x19000) {
                    return;
                }
                if (lbl_804D78C6 > 8) {
                    return;
                }
            }
            if (next->mState == 1) {
                sCurrent = next;
                if ((u8)next->Start()) {
                    sQueue.AdvanceRead();
                    lbl_804D78C6++;
                }
            }
        }
    }
}

static inline u8 Reading() {
    return lbl_804D78C1 != 0;
}

// Starts reading a whole file.
extern "C" int StartDiscFileRead(int file, void* buffer, DVDFileInfo* info) {
    SetLoadingScreenStyle(0);
    s32 offset = 0;
    DiscFileSizeAligned(file);
    if (Reading() != 1) {
        HANG();
    }
    if (sQueue.Count() == 0) {
        HANG();
    }
    if ((u32)file >= NUM_PACKED) {
        if (!DiscOpen((const char*)lbl_8016C460[file - NUM_PACKED], info)) {
            HANG();
        }
    } else {
        offset = kFileOffsets[file];
        if (!DiscOpen(kPackName, info)) {
            HANG();
        }
    }
    if (DiscReadAsync(info, buffer, DiscFileSizeAligned(file), offset, DiscReadDoneCallback) < 0) {
        HANG();
    }
    return 1;
}

// Starts reading size bytes at offset of a file.
extern "C" int StartDiscPartRead(int file, void* buffer, DVDFileInfo* info, s32 size, s32 offset) {
    SetLoadingScreenStyle(0);
    if (Reading() != 1) {
        HANG();
    }
    if (sQueue.Count() == 0) {
        HANG();
    }
    if ((u32)file >= NUM_PACKED) {
        if (!DiscOpen((const char*)lbl_8016C460[file - NUM_PACKED], info)) {
            HANG();
        }
    } else {
        offset += kFileOffsets[file];
        if (!DiscOpen(kPackName, info)) {
            HANG();
        }
    }
    if (DiscReadAsync(info, buffer, size, offset, DiscReadDoneCallback) < 0) {
        HANG();
    }
    return 1;
}

// Runs frames until the reads are done.
extern "C" void WaitDiscReads(void) {
    if (!lbl_804D78C2) {
        HANG();
    }
    do {
        if (OSGetResetButtonState()) {
            lbl_804D78C4 = 1;
        }
        UpdateDiscReads();
        UpdateScreenLayers();
        TickLoadingScreen();
        UpdateMessageBox();
        InvalidateCaches();
        DrawScreenLayersGroup0();
        DrawLoadingScreen();
        DrawMessageBox();
        EndFrame();
    } while (!AreDiscReadsDone());
}

// The same, drawing only while the system frames run.
extern "C" void WaitDiscReadsSystemDraw(void) {
    if (!lbl_804D78C2) {
        HANG();
    }
    do {
        if (OSGetResetButtonState()) {
            lbl_804D78C4 = 1;
        }
        UpdateDiscReads();
        if (lbl_804D70B0) {
            UpdateScreenLayers();
            UpdateMessageBox();
            InvalidateCaches();
            DrawScreenLayersGroup0();
            DrawMessageBox();
            EndFrame();
        }
    } while (!AreDiscReadsDone());
}

// The frame update: finishes the reads that are done and starts the next.
extern "C" u8 UpdateDiscReads(void) {
    if (lbl_804D78C5) {
        ShowDiscDriveError(DiscGetDriveStatus());
    }
    if (AreDiscReadsDone()) {
        return 1;
    }
    if (IsDiscDriveFatal()) {
        return 0;
    }
    DiscLoad* d;
    for (;;) {
        d = sQueue.PeekHead();
        if (!d || d->mState != 4) {
            break;
        }
        d->Decompress();
        d->Finish();
        delete d;
    }
    lbl_804D78C6 = 0;
    lbl_804D78C0 = 0;
    d = sQueue.PeekHead();
    if (d && d->mState == 1) {
        sCurrent = d;
        if ((u8)d->Start()) {
            sQueue.ResetRead();
        }
    }
    lbl_804D78C0 = 1;
    return 1;
}

// Shows the drive's error, if any.
extern "C" u8 ShowDiscDriveError(s32 status) {
    switch (status) {
    case 5:
        ShowMessageBox(lbl_804D95DC, 1, 0, 0);
        return 0;
    case 4:
    case 6:
        ShowMessageBox(lbl_804D95E0, 1, 0, 0);
        return 0;
    case 11:
        ShowMessageBox(lbl_804D95E4, 1, 0, 0);
        return 0;
    case -1:
        ShowMessageBox(lbl_804D95E8, 1, 0, 0);
        return 0;
    default:
        if (lbl_804D70B0) {
            CloseMessageBox(1, 1);
        }
        return 1;
    }
}

// Whether the reads are all done.
extern "C" u8 AreDiscReadsDone(void) {
    if (sQueue.Count() == 0) {
        EndDiscReads();
        return 1;
    }
    return 0;
}

// Cancels every read.
extern "C" void CancelDiscReads(void) {
    if (sQueue.Count() != 0) {
        lbl_804D78C0 = 0;
        for (;;) {
            DiscLoad* d = sQueue.PeekHead();
            if (!d) {
                break;
            }
            d->Release();
            delete d;
        }
        if (DiscCancelAll()) {
            HANG();
        }
        lbl_804D78C0 = 1;
    }
}

extern "C" u8 IsDiscDriveFatal(void) {
    return DiscGetDriveStatus() == -1;
}

// Whether the drive is in an error state.
extern "C" u8 IsDiscDriveError(void) {
    switch (DiscGetDriveStatus()) {
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        return 1;
    case 0:
    case 1:
    case 7:
    case 8:
        return 0;
    default:
        return 0;
    }
}

// The time since the reads began, in seconds (OS timer ticks over the
// timer clock, bus clock / 4); 0 once they are done.
extern "C" u32 DiscReadElapsedTime(void) {
    if (AreDiscReadsDone()) {
        return 0;
    }
    return ((u32)OSGetTime() - lbl_804D78BC) / (*(u32*)0x800000F8 / 4);
}

// Whether the disc is the game's (its game and maker codes).
extern "C" bool IsGameDisc(const char* maker, const char* game) {
    const char* id = (const char*)DiscGetID();
    if (strncmp(id, game, 4) != 0) {
        return 0;
    }
    return !strncmp(id + 4, maker, 2);
}

extern "C" void* AllocDiscLoad(unsigned long size) {
    return sQueue.Alloc();
}

extern "C" void PopFinishedDiscLoad(void) {
    lbl_804D78B4++;
    sQueue.PopHead();
}

extern "C" void* PeekDiscQueue(void) {
    return sQueue.PeekHead();
}

DiscLoad* DiscQueue::Alloc() {
    u32 i = mTail;
    if (mUsed[i] == 1) {
        return 0;
    }
    mTail++;
    if (mTail >= 255) {
        mTail = 0;
    }
    mUsed[i] = 1;
    return Item(i);
}

DiscLoad* DiscQueue::PeekHead() {
    u32 i = mHead;
    if (mUsed[i] != 1) {
        return 0;
    }
    return Item(i);
}

void DiscQueue::ResetRead() {
    mRead = mHead;
}

DiscLoad* DiscQueue::PeekNext() {
    u32 i = mRead;
    i++;
    if (i >= 255) {
        i = 0;
    }
    if (!mUsed[i]) {
        return 0;
    }
    return Item(i);
}

void DiscQueue::AdvanceRead() {
    mRead++;
    if (mRead >= 255) {
        mRead = 0;
    }
}

void DiscQueue::PopHead() {
    if (mHead >= 255) {
        HANG();
    }
    mUsed[mHead] = 0;
    mHead++;
    if (mHead >= 255) {
        mHead = 0;
    }
}

void DiscQueue::Clear() {
    int i = 255;
    while (i--) {
        mUsed[i] = 0;
    }
    mHead = 0;
    mTail = 0;
    mRead = 0;
}

u32 DiscQueue::Count() {
    u32 head = mHead;
    u32 tail = mTail;
    if (head == tail) {
        return mUsed[head] == 1 ? 255 : 0;
    }
    if (head < tail) {
        return tail - head;
    }
    return tail + (255 - head);
}
