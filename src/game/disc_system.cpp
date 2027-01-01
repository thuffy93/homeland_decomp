// main.dol 0x8002327C-0x80024208: the disc system. Reads are queued as
// DiscLoad requests in a ring of 255 (sQueue) and run one after another from
// the DVD callback; the files are numbered: below 0x3C0F they are pieces of
// "all.bin" (lbl_800E52D4 has their offsets), above it the four RELs by name.
// Also the frame loops that wait for the disc, and the drive error messages.
// The unit's data (the file tables, the zone file ranges gZoneFileRanges and
// texts and images other units use by their lbl_ names) is generated into
// disc_system_data.inc. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/R3Text.h"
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
extern s8 gMessageBoxShown;
extern const char* gMsgDiscCoverOpen; // the drive error messages
extern const char* gMsgInsertGameDisc;
extern const char* gMsgDiscReadError;
extern const char* gMsgDiscFatalError;
}

#include "game/disc_system_data.inc"

#define NUM_PACKED 0x3C0F
#define kFileOffsets lbl_800E52D4
#define kNamedFiles ((const char* const*)lbl_8016C460)
#define kPackName lbl_804D5BC0


extern "C" {
DiscLoad* gCurrentDiscLoad; // the request being read
int gFinishedDiscReads;       // the requests finished
u32 gDiscReadsStartTimeHigh;       // when the reads began (high and low words)
u32 gDiscReadsStartTimeLow;
s8 gDiscReadChaining;        // reads may start
s8 gDiscReadsActive;        // reads are going on
s8 gDiscWaitAllowed;        // the wait loops may run
s8 gDiscReadsUnthrottled;        // set while nothing is loading (no size limit)
s8 gResetPressedInDiscWait;        // the reset button was pressed
s8 gWatchDriveStatus;        // watch the drive status
u8 gDiscReadsChainedThisFrame;        // the reads started this frame
}
#define sCurrent gCurrentDiscLoad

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
    gDiscReadChaining = 1;
    gDiscReadsActive = 0;
    gDiscWaitAllowed = 1;
    gDiscReadsUnthrottled = 1;
    gWatchDriveStatus = 1;
    sCurrent = 0;
    gDiscReadsStartTimeLow = 0;
    gDiscReadsStartTimeHigh = 0;
    DiscInit();
    ResetMessageBox();
}

extern "C" void BeginDiscReads(void) {
    if (gDiscReadsActive) {
        HANG();
    }
    gDiscReadsActive = 1;
    OSTime t = OSGetTime();
    gDiscReadsStartTimeLow = (u32)t;
    gDiscReadsStartTimeHigh = (u32)(t >> 32);
    gDiscReadsChainedThisFrame = 0;
    sQueue.Clear();
}

extern "C" void EndDiscReads(void) {
    gDiscReadsActive = 0;
    gDiscReadsStartTimeLow = 0;
    gDiscReadsStartTimeHigh = 0;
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
    if (!IsHeapBusy() && gDiscReadChaining) {
        DiscLoad* next = sQueue.PeekNext();
        if (next) {
            if (!gDiscReadsUnthrottled) {
                if (next->GetLoadSize() > 0x19000) {
                    return;
                }
                if (gDiscReadsChainedThisFrame > 8) {
                    return;
                }
            }
            if (next->mState == 1) {
                sCurrent = next;
                if ((u8)next->Start()) {
                    sQueue.AdvanceRead();
                    gDiscReadsChainedThisFrame++;
                }
            }
        }
    }
}

static inline u8 Reading() {
    return gDiscReadsActive != 0;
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
    if (!gDiscWaitAllowed) {
        HANG();
    }
    do {
        if (OSGetResetButtonState()) {
            gResetPressedInDiscWait = 1;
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
    if (!gDiscWaitAllowed) {
        HANG();
    }
    do {
        if (OSGetResetButtonState()) {
            gResetPressedInDiscWait = 1;
        }
        UpdateDiscReads();
        if (gMessageBoxShown) {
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
    if (gWatchDriveStatus) {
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
    gDiscReadsChainedThisFrame = 0;
    gDiscReadChaining = 0;
    d = sQueue.PeekHead();
    if (d && d->mState == 1) {
        sCurrent = d;
        if ((u8)d->Start()) {
            sQueue.ResetRead();
        }
    }
    gDiscReadChaining = 1;
    return 1;
}

// Shows the drive's error, if any.
extern "C" u8 ShowDiscDriveError(s32 status) {
    switch (status) {
    case 5:
        ShowMessageBox(gMsgDiscCoverOpen, 1, 0, 0);
        return 0;
    case 4:
    case 6:
        ShowMessageBox(gMsgInsertGameDisc, 1, 0, 0);
        return 0;
    case 11:
        ShowMessageBox(gMsgDiscReadError, 1, 0, 0);
        return 0;
    case -1:
        ShowMessageBox(gMsgDiscFatalError, 1, 0, 0);
        return 0;
    default:
        if (gMessageBoxShown) {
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
        gDiscReadChaining = 0;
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
        gDiscReadChaining = 1;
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
    return ((u32)OSGetTime() - gDiscReadsStartTimeLow) / (*(u32*)0x800000F8 / 4);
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
    gFinishedDiscReads++;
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
