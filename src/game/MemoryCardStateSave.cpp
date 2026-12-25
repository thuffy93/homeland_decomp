// main.dol 0x80027274-0x80027654: MemoryCardStateSave, writing the save data
// buffer back to an existing save file (both copies of the slot areas, then
// the system area if it changed).
#include "game/main/MemoryCard.h"

extern "C" {
char* strcpy(char* dst, const char* src);
// system_message_box.cpp: the notice window.
extern const u32 lbl_804D9630;
void ShowMessageBox(u32 msg, int a, int b, int c);
void CloseMessageBox(int a, int b);
void SetLoadingScreenStyle(int a);
// memory_card.cpp: the card driver.
extern int lbl_804D79D8; // the last asynchronous result
void ClearMemoryCardOp(void);
void UnmountMemoryCard(void);
void BeginSaveFileWrite(const char* fileName, int offset, u32 length, void* buffer);
int WriteSaveFile(void);
void BeginCardResultReport(int result);
int ReportCardResult(int a);
// save_buffer.cpp: the save data buffer.
extern u8 lbl_8031CF80[];
extern s8 lbl_804D79F4; // the system area changed
void StoreSaveChecksum(void* p, u32 size);
}

// The last result, with -124 counted as success.
static inline int LastResult() {
    return lbl_804D79D8 == -0x7C ? 0 : lbl_804D79D8;
}

MemoryCardStateSave::MemoryCardStateSave(int chan, const char* fileName, Callback callback) {
    strcpy(mFileName, fileName);
    mCallback = callback;
    mStep = 0;
    SetLoadingScreenStyle(1);
    BeginMemoryCardMount(chan);
    ShowMessageBox(lbl_804D9630, 2, 0, 0);
}

MemoryCardStateSave::~MemoryCardStateSave() {
    CloseMessageBox(2, 1);
}

void MemoryCardStateSave::Update() {
    switch (mStep) {
    case 0: {
        int result = MountMemoryCard();
        if (result == 0) {
            u8* slots = lbl_8031CF80 + 0x6000;
            StoreSaveChecksum(slots, 0x1A000);
            BeginSaveFileWrite(mFileName, 0x6000, 0x1A000, slots);
            mStep = 1;
        } else {
            Finish(result);
        }
        break;
    }
    case 1: {
        int result = WriteSaveFile();
        if (result == 0) {
            BeginSaveFileWrite(mFileName, 0x20000, 0x1A000, lbl_8031CF80 + 0x6000);
            mStep = 2;
        } else {
            Finish(result);
        }
        break;
    }
    case 2: {
        int result = WriteSaveFile();
        if (result == 0 && lbl_804D79F4) {
            StoreSaveChecksum(lbl_8031CF80, 0x6000);
            BeginSaveFileWrite(mFileName, 0, 0x6000, lbl_8031CF80);
            mStep = 3;
        } else {
            Finish(result);
        }
        break;
    }
    case 3:
        Finish(WriteSaveFile());
        break;
    case 4:
        if (ReportCardResult(1) != 0) {
            break;
        }
        ClearMemoryCardOp();
        mCallback(LastResult());
        delete this;
        break;
    }
}

void MemoryCardStateSave::Finish(int result) {
    if (result != -1) {
        UnmountMemoryCard();
        mStep = 4;
        BeginCardResultReport(result);
    }
}
