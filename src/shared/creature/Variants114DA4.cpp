// Picks a creature's variant of an entry by its class: each entry lists its
// variants; one tagged with the class wins, else one tagged 0xFF, else the
// first (alone Variants114DA4, server Variants114DA4). Names are placeholders.
#include "types.h"
#include "game/VariantTables.h"

extern const u8 gCreatureKindTable[];

int PickVariant(int id, int kind) {
    if (id >= 0xE0) {
        while (true) {
        }
    }
    if (kind == 0) {
        while (true) {
        }
    }
    u8 cls = gCreatureKindTable[kind];
    const VariantList* list = &gVariantLists[id];
    if (list->mCount == 1) {
        return list->mStart;
    }
    for (int i = 0; i < list->mCount; i++) {
        if (cls == gVariants[list->mStart + i].mClass) {
            return list->mStart + i;
        }
    }
    for (int i = 0; i < list->mCount; i++) {
        if (gVariants[list->mStart + i].mClass == 0xFF) {
            return list->mStart + i;
        }
    }
    return list->mStart;
}

const Variant* GetVariant(int i) {
    if (i >= 0x1B0) {
        while (true) {
        }
    }
    return &gVariants[i];
}

s16 VariantA(int id, int kind) {
    return GetVariant(PickVariant(id, kind))->mFrame;
}

s16 VariantB(int id, int kind) {
    return GetVariant(PickVariant(id, kind))->mLength;
}
