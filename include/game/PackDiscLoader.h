#ifndef GAME_PACKDISCLOADER_H
#define GAME_PACKDISCLOADER_H

#include "types.h"

// One pack: a run of entries in the global file-group table, each loaded
// with its own pair of load parameters.
struct PackInfo {
    struct Param {
        u32 a;
        u32 b;
    };

    /* 0x0 */ int base;    // first index into the file-group table
    /* 0x4 */ u32 count;   // number of groups
    /* 0x8 */ Param* params;
};

// Loads the file groups of a PackInfo from disc, one group per Update.
// Data members are declared before the virtuals, so the vptr lands at 0x8.
class PackDiscLoader {
public:
    /* 0x0 */ PackInfo* mPack;
    /* 0x4 */ s16 mIndex;
    /* 0x6 */ s8 mDone;
    /* 0x8 */ // vtable

    PackDiscLoader(PackInfo* pack);
    virtual ~PackDiscLoader() {}
    virtual void Start();
    virtual void Update();
    virtual u8 IsDone() { return mDone != 0; }
    virtual void LoadNext();
    virtual void OnFinished();
    virtual bool ShouldLoad(int group, int index);

    int CountFiles();
};

#endif
