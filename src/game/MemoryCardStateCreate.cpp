// main.dol 0x800267D8-0x80026C24: MemoryCardStateCreate, writing a new save
// file (the system area plus two copies of the slot areas) to the memory
// card.
#include "game/main/MemoryCard.h"

extern "C" {
char* strcpy(char* dst, const char* src);
void* memcpy(void* dst, const void* src, unsigned long n);
// The game heap (heaps.cpp).
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
// system_message_box.cpp: the notice window.
extern const u32 gMsgSaving;
void ShowMessageBox(u32 msg, int a, int b, int c);
void CloseMessageBox(int a, int b);
void SetLoadingScreenStyle(int a);
// memory_card.cpp: the card driver.
extern int gCardResult; // the last asynchronous result
void UnmountMemoryCard(void);
void BeginSaveFileCreate(const char* fileName, int offset, u32 length, void* buffer);
int CreateSaveFile(void);
void BeginCardResultReport(int result);
int ReportCardResult(int a);
// save_buffer.cpp: the save data buffer.
extern u8 gSaveBuffer[];
void StoreSaveChecksum(void* p, u32 size);
}

// The last result, with -124 counted as success.
static inline int LastResult() {
    return gCardResult == -0x7C ? 0 : gCardResult;
}

MemoryCardStateCreate::MemoryCardStateCreate(int chan, const char* fileName, Callback callback) {
    strcpy(mFileName, fileName);
    mCallback = callback;
    if (!gMemoryCardEnabled) {
        return;
    }
    SetLoadingScreenStyle(1);
    BeginMemoryCardMount(chan);
    mStep = 0;
    ShowMessageBox(gMsgSaving, 2, 0, 0);
    mData = 0;
}

MemoryCardStateCreate::~MemoryCardStateCreate() {
    CloseMessageBox(2, 1);
}

void MemoryCardStateCreate::Update() {
    if (!gMemoryCardEnabled) {
        mCallback(0);
        delete this;
        return;
    }
    switch (mStep) {
    case 0: {
        int result = MountMemoryCard();
        if (result == 0) {
            u8* slots = gSaveBuffer + 0x6000;
            StoreSaveChecksum(slots, 0x1A000);
            mData = (u8*)GameHeapAlloc(4, 0x3A000);
            memcpy(mData, gSaveBuffer, 0x6000);
            memcpy(mData + 0x6000, slots, 0x1A000);
            memcpy(mData + 0x20000, slots, 0x1A000);
            BeginSaveFileCreate(mFileName, 0, 0x3A000, mData);
            mStep = 1;
        } else {
            Finish(result);
        }
        break;
    }
    case 1:
        Finish(CreateSaveFile());
        break;
    case 2:
        if (ReportCardResult(1) != 0) {
            break;
        }
        UnmountMemoryCard();
        mCallback(LastResult());
        delete this;
        break;
    }
}

void MemoryCardStateCreate::Finish(int result) {
    if (result != -1) {
        mStep = 2;
        if (mData) {
            GameHeapFree(mData);
        }
        mData = 0;
        BeginCardResultReport(result);
    }
}
