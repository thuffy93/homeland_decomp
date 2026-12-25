// main.dol 0x80027FC0-0x80028354: MemoryCardStateNetConfigLoad, reading the
// network settings file from the memory card.
#include "game/main/MemoryCard.h"

extern "C" {
// The game heap (heaps.cpp).
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
// memory_card.cpp: the card driver.
extern int lbl_804D79D8; // the last asynchronous result
void UnmountMemoryCard(void);
void GetCardFileStatus(int fileNo, void* stat);
void BeginCardFileReadByNo(u16 fileNo, int offset, u32 length, void* buffer);
int ReadSaveFile(void);
void BeginCardResultReport(int result);
int ReportCardResult(int a);
int FindNetConfigFile(void); // the settings file's number, or -1
}

// The part of CARDStat used here (dolphin/card.h).
struct CardStat {
    /* 0x00 */ char fileName[0x20];
    /* 0x20 */ u32 length;
    /* 0x24 */ u8 _24[0x6C - 0x24];
};

// The last result, with -124 counted as success.
static inline int LastResult() {
    return lbl_804D79D8 == -0x7C ? 0 : lbl_804D79D8;
}

MemoryCardStateNetConfigLoad::MemoryCardStateNetConfigLoad(int chan, Callback callback) {
    mCallback = callback;
    mStep = 0;
    BeginMemoryCardMount(chan);
    mData = 0;
}

MemoryCardStateNetConfigLoad::~MemoryCardStateNetConfigLoad() {
    if (mData) {
        GameHeapFree(mData);
    }
}

void MemoryCardStateNetConfigLoad::Update() {
    switch (mStep) {
    case 0: {
        int result = MountMemoryCard();
        if (result == 0) {
            int fileNo = FindNetConfigFile();
            if (fileNo == -1) {
                mStep = 3;
            } else {
                CardStat stat;
                GetCardFileStatus(fileNo, &stat);
                mData = GameHeapAlloc(4, stat.length);
                mSize = stat.length;
                BeginCardFileReadByNo(fileNo, 0, stat.length, mData);
                mStep = 1;
            }
        } else {
            Finish(result);
        }
        break;
    }
    case 1:
        Finish(ReadSaveFile());
        break;
    case 2:
        UnmountMemoryCard();
        if (ReportCardResult(0) == -1) {
            break;
        }
        switch (LastResult()) {
        case 0:
            mCallback(LastResult(), mData, mSize);
            break;
        default:
            mCallback(LastResult(), 0, 0);
            break;
        }
        delete this;
        break;
    case 3:
        UnmountMemoryCard();
        mCallback(-0x7D, 0, 0);
        delete this;
        break;
    }
}

void MemoryCardStateNetConfigLoad::Finish(int result) {
    if (result != -1) {
        mStep = 2;
        BeginCardResultReport(result);
    }
}
