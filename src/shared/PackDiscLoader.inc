// Shared by start, alone and client; each src/<module>/PackDiscLoader.cpp
// includes this file.
#include "game/PackDiscLoader.h"

// {first file, file count} for every file group on the disc.
struct FileGroup {
    u16 first;
    u16 count;
};

extern "C" {
extern const FileGroup gZoneFileRanges[];
extern int gFinishedDiscReads;
u8 AreDiscReadsDone(void); // disc ready
void BeginDiscReads(void);
void QueueDiscRead(int file, int, u32, u32);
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
    if (!AreDiscReadsDone()) {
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
    if (AreDiscReadsDone()) {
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
        const FileGroup* g = &gZoneFileRanges[group];
        if (!AreDiscReadsDone()) {
            HANG();
        }
        BeginDiscReads();
        gFinishedDiscReads = 0;
        for (int i = 0; i < g->count; i++) {
            QueueDiscRead(g->first + i, 0, mPack->params[mIndex].a, mPack->params[mIndex].b);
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
        const FileGroup* g = &gZoneFileRanges[group];
        if (ShouldLoad(group, index)) {
            total += g->count;
        }
    }
    return total;
}
