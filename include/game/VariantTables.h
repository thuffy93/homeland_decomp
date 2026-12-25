#ifndef GAME_VARIANTTABLES_H
#define GAME_VARIANTTABLES_H
#include "types.h"

struct VariantList {
    int mStart;
    s16 mCount;
};

struct Variant {
    u8 mClass; // 0xFF: any class
    u8 unk1;
    s16 mFrame;
    s16 mLength;
};

extern const VariantList gVariantLists[0xE0]; // VariantTables.cpp
extern const Variant gVariants[0x1B0];

#endif
