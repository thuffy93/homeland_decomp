// Small wrappers around the host's world code (alone HostWrappers1447D4, server
// HostWrappers1447D4): forwarders, a 4-flag test and field reads. The callees are
// not decompiled yet; all names are placeholders.
#include "types.h"

#define HANG() while (true) {}

struct HostObj {
    u8 unk0[0x98];
    void* mZone;
};

struct HostEntry {
    u32 mZone;
    u16 mPoint;
    u32 mName;
};

struct FlagSet {
    s8 mBytes[4];

    u8 Test(u32 i) const {
        if (i >= 4) {
            HANG();
        }
        return (mBytes[i >> 3] & (1 << (i & 7))) != 0;
    }
};

extern FlagSet gHostFlags;
extern u32 gHostValue;

void WorldCallA(void* a);
void WorldCallB(void* p);
void WorldCallC(void* a);
void WorldCallD(void* a);
void WorldCallE(void* a, void* p);
void* WorldLookup(void* a);
int WorldKeyA(void* p);
int WorldKeyB(void* p);
void WorldCallF(int a, int b);
void WorldCallG(void* a);
void WorldCallH(void* a);
HostEntry* WorldEntry();

void WrapA(void* a) {
    WorldCallA(a);
}

void WrapNop() {}

void WrapB(HostObj* obj) {
    void* p = obj->mZone;
    if (!p) {
        HANG();
    }
    WorldCallB(p);
}

void WrapC(void* a) {
    WorldCallC(a);
}

u8 TestHostFlag(u32 i) {
    if (i >= 4) {
        HANG();
    }
    return gHostFlags.Test(i);
}

void WrapD(void* a) {
    WorldCallD(a);
}

void WrapE(void* a, HostObj* obj) {
    void* p = obj->mZone;
    if (!p) {
        HANG();
    }
    WorldCallE(a, p);
}

void WrapF(void* a, void* b) {
    int x = WorldKeyA(WorldLookup(a));
    WorldCallF(x, WorldKeyB(WorldLookup(b)));
}

void WrapG(void* a) {
    WorldCallG(a);
}

void WrapH(void* a) {
    WorldCallH(a);
}

static inline const u32& HostValue() {
    return gHostValue;
}

u32 GetHostValue() {
    return HostValue();
}

u32 GetEntryM0() {
    return WorldEntry()->mZone;
}

u16 GetEntryM4() {
    return WorldEntry()->mPoint;
}

u32 GetEntryM8() {
    return WorldEntry()->mName;
}
