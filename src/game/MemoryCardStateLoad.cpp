// main.dol 0x80027654-0x80027B98: MemoryCardStateLoad, reading a save file
// into the save data buffer and handing one slot to the callback.
#include "game/main/MemoryCard.h"
#include "game/ManualMsgRecver.h"

extern "C" {
char* strcpy(char* dst, const char* src);
int strcmp(const char* a, const char* b);
// memory_card.cpp: the card driver.
extern int gCardResult; // the last asynchronous result
extern const char kSaveVersion[]; // the game name in the system area
void UnmountMemoryCard(void);
void BeginSaveFileRead(const char* fileName, int offset, u32 length, void* buffer);
int ReadSaveFile(void);
void BeginCardResultReport(int result);
int ReportCardResult(int a);
u8 IsSaveChecksumValid(void* p, u32 size); // the checksum is good
// save_buffer.cpp: the save data buffer.
extern u8 gSaveBuffer[];
}
u8* SaveGetSlot(int slot);

// The last result, with -124 counted as success.
static inline int LastResult() {
    return gCardResult == -0x7C ? 0 : gCardResult;
}

MemoryCardStateLoad::MemoryCardStateLoad(int chan, const char* fileName, int slot,
                                         Callback callback) {
    strcpy(mFileName, fileName);
    mSlot = slot;
    mCallback = callback;
    if (!gMemoryCardEnabled) {
        return;
    }
    mStep = 0;
    BeginMemoryCardMount(chan);
}

void MemoryCardStateLoad::Update() {
    if (!gMemoryCardEnabled) {
        {
            u8* slot = SaveGetSlot(mSlot);
            MemReader reader(slot, -1);
            mCallback(0, &reader);
        }
        delete this;
        return;
    }
    switch (mStep) {
    case 0: {
        int result = MountMemoryCard();
        if (result == 0) {
            if (FindSaveFileNo(mFileName) == -1) {
                result = -4;
            } else {
                BeginSaveFileRead(mFileName, 0, 0x6000, gSaveBuffer);
                mStep = 1;
                break;
            }
        }
        Finish(result);
        break;
    }
    case 1: {
        int result = ReadSaveFile();
        if (result == 0) {
            if (!IsSaveChecksumValid(gSaveBuffer, 0x6000)) {
                result = -0x7E;
            } else if (strcmp((char*)gSaveBuffer + 0x5840, kSaveVersion) != 0) {
                result = -0x7F;
            } else {
                BeginSaveFileRead(mFileName, 0x6000, 0x1A000, gSaveBuffer + 0x6000);
                mStep = 2;
                break;
            }
        }
        Finish(result);
        break;
    }
    case 2: {
        int result = ReadSaveFile();
        if (result == 0) {
            u8* slots = gSaveBuffer + 0x6000;
            if (IsSaveChecksumValid(slots, 0x1A000)) {
                mStep = 4;
            } else {
                BeginSaveFileRead(mFileName, 0x20000, 0x1A000, slots);
                mStep = 3;
            }
            break;
        }
        Finish(result);
        break;
    }
    case 3: {
        int result = ReadSaveFile();
        if (result == 0) {
            if (!IsSaveChecksumValid(gSaveBuffer + 0x6000, 0x1A000)) {
                result = -0x7E;
            } else {
                result = -0x7C;
            }
        }
        Finish(result);
        break;
    }
    case 4:
        UnmountMemoryCard();
        if (ReportCardResult(0) == -1) {
            break;
        }
        switch (LastResult()) {
        case 0:
        case -0x7C:
        case -0x7E:
        case -0x7F: {
            u8* slot = SaveGetSlot(mSlot);
            MemReader reader(slot, -1);
            mCallback(LastResult(), &reader);
            break;
        }
        default:
            mCallback(LastResult(), 0);
            break;
        }
        delete this;
        break;
    }
}

void MemoryCardStateLoad::Finish(int result) {
    if (result != -1) {
        mStep = 4;
        BeginCardResultReport(result);
    }
}
