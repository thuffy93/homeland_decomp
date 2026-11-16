// Shared by start, alone and client; each src/<module>/PackDiscLoader.cpp
// includes this file.
#include "game/PackDiscLoader.h"

// {first file, file count} for every file group on the disc.
struct FileGroup {
    u16 first;
    u16 count;
};

extern "C" {
extern const FileGroup lbl_800E2EF8[];
extern int lbl_804D78B4;
u8 fn_80023CDC(void); // disc ready
void fn_800232C8(void);
void fn_80023414(int file, int, u32, u32);
}

#define HANG() while (true) {}

PackDiscLoader::PackDiscLoader(PackInfo* pack) {
    mPack = pack;
    mDone = 0;
}

void PackDiscLoader::Start() {
    if (mPack == NULL) {
        HANG();
    }
    if (!fn_80023CDC()) {
        HANG();
    }
    mIndex = 0;
    mDone = 0;
    CountFiles();
}

void PackDiscLoader::Update() {
    if (mPack == NULL) {
        HANG();
    }
    if (fn_80023CDC()) {
        if (mIndex >= mPack->count) {
            mDone = 1;
            OnFinished();
        } else {
            LoadNext();
        }
    }
}

void PackDiscLoader::OnFinished() {}

void PackDiscLoader::LoadNext() {
    int group = mIndex + mPack->base;
    if (ShouldLoad(group, mIndex)) {
        const FileGroup* g = &lbl_800E2EF8[group];
        if (!fn_80023CDC()) {
            HANG();
        }
        fn_800232C8();
        lbl_804D78B4 = 0;
        for (int i = 0; i < g->count; i++) {
            fn_80023414(g->first + i, 0, mPack->params[mIndex].a, mPack->params[mIndex].b);
        }
    }
    mIndex++;
}

bool PackDiscLoader::ShouldLoad(int group, int index) {
    return true;
}

int PackDiscLoader::CountFiles() {
    PackInfo* pack = mPack;
    if (pack == NULL) {
        HANG();
    }
    int total = 0;
    int index;
    // The index copy in the condition reproduces the original register use.
    for (u32 i = 0; index = i, i < pack->count; i++) {
        int group = pack->base + index;
        const FileGroup* g = &lbl_800E2EF8[group];
        if (ShouldLoad(group, index)) {
            total += g->count;
        }
    }
    return total;
}
