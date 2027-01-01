// CItemManager (client and alone): the item pool (gItemPool, 16 cells of
// 0x20 bytes), making an item of the right class for an item ID, and
// finding an item by network ID. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CItemManager.h"
#endif
#include "game/Item.h"
#include "game/ObjArray.h"
#include "game/common.h"

extern "C" void* GetCellArrayEntry(CellArray* array, int index); // the cell's object (main.dol)

class CEquipment : public CItem {
public:
    CEquipment(u16 netId, int id);
};

class CBackpack : public CItem {
public:
    CBackpack(u16 netId, int index);

    /* 0x14 */ u8 unk14[0xC]; // mBagIndex and its item list (CBackpack.cpp): 0x20 bytes in all
};

TObjArray<CItem> gItemPool;

extern "C" void DeleteAllItems();

extern "C" void CreateItemPool() {
    gItemPool.Create(2, 0x20, 0x10, (int)"CItemManager");
}

extern "C" void DestroyItemPool() {
    DeleteAllItems();
    gItemPool.Release();
}

// Deletes every item.
extern "C" void DeleteAllItems() {
    int i = gItemPool.mCount;
    while (i-- != 0) {
        if (gItemPool.mUsed[i]) {
            CItem* item = (CItem*)GetCellArrayEntry(&gItemPool, i);
            delete item;
        }
    }
}

// Makes an item of the class its ID needs.
extern "C" CItem* MakeItemForId(u16 netId, int id) {
    CItem* item = 0;
    if (id == 0x76) {
        item = new CBackpack(netId, 0);
    } else if (id == 0x77) {
        item = new CMoneyItem(netId, id);
    } else if (id >= 1 && id <= 0x75) {
        item = new CEquipment(netId, id);
    } else if (id >= 0x77 && id <= 0x171) {
        item = new CToolItem(netId, id);
    }
    return item;
}

// The item at an item-pool iterator.
static inline CItem* ItemAt(CellArray::Iterator& it) {
    return (CItem*)it.Get();
}

CItem* FindItem(u16 id) {
    CellArray::Iterator it(&gItemPool);
    while (!it.IsEnd()) {
        CItem* item = ItemAt(it);
        it.Next();
        if (id == item->mNetId) {
            return item;
        }
    }
    return 0;
}
