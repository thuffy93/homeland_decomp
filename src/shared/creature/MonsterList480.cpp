// A monster's 2-bit mark per player (SMonster+0x480; alone MonsterList480,
// server MonsterList480). Placeholder names.
#include "types.h"
#include "game/common.h"

#ifndef HANG
#define HANG() while (true) {}
#endif

#ifdef MODULE_SERVER
#define MARK_PLAYERS 0x23
#else
#define MARK_PLAYERS 0x12
#endif

struct MonsterList480 {
    MonsterList480();
    void Set(int i, int mark);
    int Get(int i);
    void Clear();

    u8 mBits[(MARK_PLAYERS * 2 + 7) / 8];
};

MonsterList480::MonsterList480() {
    for (u32 i = 0; i < MARK_PLAYERS; i++) {
        Set(i, 0);
    }
}

void MonsterList480::Set(int i, int mark) {
    int bit = i * 2;
    int byte = bit / 8;
    int shift = bit % 8;
    if (byte >= (int)sizeof(mBits)) {
        HANG();
    }
    mBits[byte] &= ~(3 << shift);
    mBits[byte] |= mark << shift;
}

int MonsterList480::Get(int i) {
    int bit = i * 2;
    int byte = bit / 8;
    int shift = bit % 8;
    if (byte >= (int)sizeof(mBits)) {
        HANG();
    }
    return (mBits[byte] >> shift) & 3;
}

void MonsterList480::Clear() {
    for (u32 i = 0; i < MARK_PLAYERS; i++) {
        Set(i, 0);
    }
}
