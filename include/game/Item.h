#ifndef GAME_ITEM_H
#define GAME_ITEM_H

#include "types.h"
#include "game/main/CellArray.h"

class CCreature;

extern const char* gItemNames[]; // by item ID (Item.cpp)

// An item (Item.cpp). Data is declared before the virtuals, so the vtable
// pointer lands at +0xC. Placeholder names.
class Item {
public:
    Item(int id); // fn_3_1500: flags from gItemKind

    /* 0x0 */ u16 mNetId;
    /* 0x2 */ u16 mId;
    /* 0x4 */ u8 mKind; // 1 money, 2 tool, 4 ...
    /* 0x5 */ u8 mState;
    /* 0x6 */ u16 mFlags;
    /* 0x8 */ int unk8;
    /* 0xC */ // vtable
    virtual const char* GetName(); // slot 0x08
    virtual u8 IsFlag0() const;    // slot 0x0C: mFlags & 1
    // No destructor: CItem's virtual destructor is the next slot (0x10).
};

// What CItem::CanUse is asked about. Placeholder.
struct ItemUse {
    int mKind;
};

// A pooled item (CItem.cpp): allocated from a cell array, with its pool
// index at +0x10.
class CItem : public Item {
public:
    CItem(u16 netId, int id);
    virtual ~CItem();
    virtual u8 CanUse(const ItemUse* use) const; // slot 0x14
    static void* operator new(u32 size);
    static void operator delete(void* p);

    /* 0x10 */ u16 mIndex;
};

// A tool item (CToolItem.cpp).
class CToolItem : public CItem {
public:
    CToolItem(u16 netId, int id);
    virtual ~CToolItem();
    static void ShowGot(int id, CCreature* creature, CCreature* from); // from: unused (0 when none)
};

// Money (CMoneyItem.cpp): the amount (0-99999) and the amount shown,
// which catches up after a delay.
class CMoneyItem : public CToolItem {
public:
    CMoneyItem(u16 netId, int id);
    virtual ~CMoneyItem();
    virtual const char* GetName();
    void SetAmount(int amount);
    void Set(int amount, s16 delay);
    int GetAmount();
    void Tick();

    /* 0x14 */ int mAmount;
    /* 0x18 */ int mShown;
    /* 0x1C */ s16 mDelay;
};

#endif
