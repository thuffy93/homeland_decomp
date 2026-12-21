// ItemList (client, alone and server): the items of a bag over a slot
// block: added, removed, found, counted and sorted. Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#include "game/ItemList.h"
#include "game/Item.h"
#include "game/common.h"

extern "C" void qsort(void* base, u32 count, u32 size, int (*compare)(const void*, const void*));

void Host1FF0(void* p) {
    ItemList* list = (ItemList*)p;
    list->mItems = 0;
    list->mMax = 0;
    list->mCount = 0;
}

void Host2004(void* p, int items, s8 max) {
    ItemList* list = (ItemList*)p;
    list->mItems = (Item**)items;
    list->mMax = max;
    ItemListClear(list);
}

void ItemListClear(ItemList* list) {
    int n = list->mMax;
    list->mCount = 0;
    Item** item = list->mItems;
    while (--n >= 0) {
        *item++ = 0;
    }
}

Item* ItemAt(const ItemList* list, int index) {
    if ((u32)index >= list->mCount) {
        return 0;
    }
    return list->mItems[index];
}

extern "C" Item* ValuableAt(const ItemList* list, int n) {
    u32 k = 0;
    for (int i = 0; i < list->mCount; i++) {
        Item* item = list->mItems[i];
        if (item->mFlags & 0x80) {
            if (n == k) {
                return item;
            }
            k++;
        }
    }
    return 0;
}

#ifndef MODULE_CLIENT
u8 ListHas(void* p, void* item) {
    ItemList* list = (ItemList*)p;
    Item** items = list->mItems;
    int n = list->mCount;
    while (--n >= 0) {
        if (*items == item) {
            return 1;
        }
        items++;
    }
    return 0;
}
#endif

int ItemListAdd(ItemList* list, Item* item) {
    if (list->mMax == list->mCount) {
        // Both ways 0 (the original tests the item's bit 5 for nothing).
        return ((item->mFlags >> 5) & 1) ? 0 : 0;
    }
    list->mItems[list->mCount] = item;
    list->mCount++;
    return 1;
}

Item* ItemListRemoveAt(ItemList* list, u32 index) {
    if (index >= list->mCount) {
        return 0;
    }
    Item* item = list->mItems[index];
    ItemListErase(list, index);
    return item;
}

Item* ItemListRemove(ItemList* list, Item* item) {
    int index = ItemListIndexOf(list, item);
    if (index >= 0) {
        return ItemListRemoveAt(list, index);
    }
    return 0;
}

int ItemListIndexOf(const ItemList* list, Item* item) {
    int i = list->mCount;
    while (--i >= 0) {
        if (list->mItems[i] == item) {
            return i;
        }
    }
    return -1;
}

#ifndef MODULE_SERVER
extern "C" int ValuableIndexOf(const ItemList* list, Item* item) {
    int i = ValuableCount(list);
    while (--i >= 0) {
        if (item == ValuableAt(list, i)) {
            return i;
        }
    }
    return -1;
}
#endif

int ListIndexOf(void* p, int id, int from) {
    ItemList* list = (ItemList*)p;
    Item** items = list->mItems;
    for (int i = from; i < list->mCount; i++) {
        if (id == items[i]->mId) {
            return i;
        }
    }
    return -1;
}

void ItemListErase(ItemList* list, int index) {
    int i;
    for (i = index + 1; i < list->mCount; i++) {
        list->mItems[i - 1] = list->mItems[i];
    }
    list->mItems[i - 1] = 0;
    list->mCount--;
}

#ifndef MODULE_CLIENT
int ItemListCountId(const ItemList* list, int id) {
    int n = 0;
    for (int i = 0; i < list->mCount; i++) {
        if (id == list->mItems[i]->mId) {
            n++;
        }
    }
    return n;
}
#endif

#ifndef MODULE_SERVER
extern "C" int ValuableCount(const ItemList* list) {
    int n = 0;
    for (int i = 0; i < list->mCount; i++) {
        if (list->mItems[i]->mFlags & 0x80) {
            n++;
        }
    }
    return n;
}

int ItemListFree(const ItemList* list) {
    return list->mMax - list->mCount;
}
#endif

// The iterator's item (CBackpack.cpp's ItemArrayIter).
struct ItemArrayIter {
    Item* Get();
};

Item* ItemIterGet(ItemArrayIter* it) {
    return it->Get();
}

// An item with its sort key and place.
struct SortEntry {
    Item* mItem;
    u32 mKey;
    u8 mIndex;
};

static int CompareSortEntries(const void* pa, const void* pb);

// NONMATCHING (73%): the original reloads list->mItems and list->mCount in
// both loops and uses no CTR loop, as ItemListErase does; MWCC only hoists
// them here because the parameter is const (a cast to a non-const local
// doesn't help). With a non-const ItemList* parameter (the placeholder
// symbol, header and three caller declarations renamed to
// SortItems__FP8ItemList) and `Item* item = list->mItems[i];` stored as a
// separate statement, it scores 99.87% in all three modules; the one miss
// is (key + 4) << 16 built through r0 where the original reuses the key's
// register. Not landed: it changes a shared signature (2026-12-20).
void SortItems(const ItemList* list) {
    SortEntry entries[14];
    int i;
    for (i = 0; i < list->mCount; i++) {
        Item* item = entries[i].mItem = list->mItems[i];
        entries[i].mIndex = i;
        int kind = item->mKind;
        int key;
        if (kind == 1) {
            key = 0;
        } else {
            key = item->mId;
            if (key == 0x92) {
                key = 1;
            } else if (key == 0xB7) {
                key = 2;
            } else if (key == 0x91) {
                key = 3;
            } else if (key == 0xA3) {
                key = 4;
            } else {
                key = (key + 4) << 16;
                if (kind == 4 && !(item->mState & 1)) {
                    key++;
                }
            }
        }
        entries[i].mKey = key;
    }
    qsort(entries, list->mCount, sizeof(SortEntry), CompareSortEntries);
    for (i = 0; i < list->mCount; i++) {
        list->mItems[i] = entries[i].mItem;
    }
}

static int CompareSortEntries(const void* pa, const void* pb) {
    const SortEntry* a = (const SortEntry*)pa;
    const SortEntry* b = (const SortEntry*)pb;
    if (a->mKey < b->mKey) {
        return -1;
    }
    if (a->mKey > b->mKey) {
        return 1;
    }
    if (a->mIndex < b->mIndex) {
        return -1;
    }
    return a->mIndex > b->mIndex;
}

#ifndef MODULE_SERVER
// Moves an item to the second slot (after the money).
void ItemListMoveToSecond(ItemList* list, Item* item) {
    int i = ItemListIndexOf(list, item);
    if (i != -1) {
        for (; i >= 2; i--) {
            list->mItems[i] = list->mItems[i - 1];
        }
        list->mItems[1] = item;
    }
}
#endif

// The iterator's item, defined after its callers.
Item* ItemArrayIter::Get() {
    return **(Item***)((u8*)this + 0x10);
}
