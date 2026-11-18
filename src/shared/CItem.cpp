// Pooled items (alone and client).
// NONMATCHING: the constructor and CanUse differ only in prologue/epilogue
// scheduling (one load placed before/after the LR save or restore).
#include "game/Item.h"

extern "C" u16 fn_800197F8(CellArray* pool, void* p); // the cell's ID (main.dol), placeholder

extern CellArray gItemPool; // the item pool (unk_05B558.cpp)

CItem::CItem(u16 netId, int id) : Item(id) {
    mIndex = fn_800197F8(&gItemPool, this);
    mNetId = netId;
    mKind = 0;
    mState = 0;
}

CItem::~CItem() {}

void* CItem::operator new(u32 size) {
    return gItemPool.Alloc(size);
}

void CItem::operator delete(void* p) {
    CellArray* pool = &gItemPool;
    pool->Free(pool->IndexOf(p));
}

u8 CItem::CanUse(const ItemUse* use) {
    u8 state = mState;
    if (state & 2) {
        return 0;
    }
    switch (use->mKind) {
    case 0:
        return IsFlag0();
    case 2:
        if (mKind == 4 && !(state & 1)) {
            return 1;
        }
        return 0;
    case 3:
        if (mKind == 4 && (state & 1)) {
            return 1;
        }
        return 0;
    case 4:
        return (mFlags >> 2) & 1;
    case 5:
    case 6:
        return (mFlags >> 4) & 1;
    case 1:
        return (mFlags >> 6) & 1;
    case 0xFF:
        return 0;
    default:
        while (true) {
        }
    }
}
