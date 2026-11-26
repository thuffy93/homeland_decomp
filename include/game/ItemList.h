#ifndef GAME_ITEMLIST_H
#define GAME_ITEMLIST_H

// A list of items over a slot block (client unk_001D74, alone unk_001FF0,
// server unk_001A04; src/shared/ItemList.cpp). Placeholder names; the
// void* ones are the host lane's.

#include "types.h"

class Item;
struct ItemArrayIter;

struct ItemList {
    /* 0x0 */ Item** mItems;
    /* 0x4 */ u8 mMax;
    /* 0x5 */ u8 mCount;
};

void Host1FF0(void* list);                          // empty
void Host2004(void* list, int items, s8 max);       // over a slot block
void ItemListClear(ItemList* list);
Item* ItemAt(const ItemList* list, int index);      // 0 past the end
extern "C" Item* ValuableAt(const ItemList* list, int n); // the nth valuable
u8 ListHas(void* list, void* item);                 // not in the client
int ItemListAdd(ItemList* list, Item* item);        // 0 when full
Item* ItemListRemoveAt(ItemList* list, u32 index);
Item* ItemListRemove(ItemList* list, Item* item);
int ItemListIndexOf(const ItemList* list, Item* item); // -1: not there
extern "C" int ValuableIndexOf(const ItemList* list, Item* item);
int ListIndexOf(void* list, int id, int from);      // the first item of an ID
void ItemListErase(ItemList* list, int index);
int ItemListCountId(const ItemList* list, int id);  // not in the client
extern "C" int ValuableCount(const ItemList* list);
int ItemListFree(const ItemList* list);             // the free slots
Item* ItemIterGet(ItemArrayIter* it);
void SortItems(const ItemList* list);               // money first, then by kind
void ItemListMoveToSecond(ItemList* list, Item* item);

#endif
