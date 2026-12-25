// main.dol 0x80026FA8-0x80027274: MemoryCardStateRemove, deleting a file
// from the memory card.
#include "game/main/MemoryCard.h"

extern "C" {
char* strcpy(char* dst, const char* src);
s32 CARDDelete(s32 chan, const char* fileName);
}

MemoryCardStateRemove::MemoryCardStateRemove(int chan, const char* fileName, Callback callback) {
    strcpy(mFileName, fileName);
    mCallback = callback;
    if (!gMemoryCardEnabled) {
        return;
    }
    mStep = 0;
    BeginMemoryCardMount(chan);
}

void MemoryCardStateRemove::Update() {
    if (!gMemoryCardEnabled) {
        mCallback(0);
        delete this;
        return;
    }
    switch (mStep) {
    case 0:
        int result = MountMemoryCard();
        if (result == -1) {
            return;
        }
        if (result == 0) {
            Remove();
        } else {
            mCallback(result);
        }
        delete this;
        break;
    }
}

void MemoryCardStateRemove::Remove() {
    int result;
    if (FindSaveFileNo(mFileName) >= 0) {
        result = CARDDelete(gCardChannel, mFileName);
    } else {
        result = -4;
    }
    mCallback(result);
}
