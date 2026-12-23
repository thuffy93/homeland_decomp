// SBackpack (server and alone): a host player's bag, an item holding up to
// 14 items in a list over its slot block. The host code reaches it as SBag
// (SCreature.h) through the Bag* functions: adding, taking and removing
// items (each told to the clients), the money item, and saving/loading the
// contents with what is equipped. Placeholder names.
// NONMATCHING: the server's BagAdd (99.45): 0x237's four saved fields get other registers.
// Plain locals in the sender (state, id, net ID, owner) make it 99.73 there but break the
// alone copy; by-value, reference and int getters and one more inline level change nothing.
#include "types.h"
#include "game/SCreature.h"
#include "game/SItem.h"
#include "game/ItemList.h"
#include "game/HostMsg.h"

#include "game/main/mpsStream.h"

#ifdef MODULE_ALONE
#endif

// Walks an item array, forwards or backwards (CBackpack.cpp).
struct ItemArrayIter {
    ItemArrayIter(SItem** items, int count, int reverse);
    u8 IsEnd();
    void Next();

    SItem** mBegin;
    SItem** mEnd;
    int mCount;
    int mReverse;
    SItem** mCur;
};

extern "C" SItem* fn_8001983C(void* objects, u16 id); // object by ID (main.dol)
extern u8 gIdObjects[];                              // the item pool (SItemManager.cpp)
extern s8 gItemNotice;                               // SItemManager.cpp
void HostSendEscaped(SPlayer* player);               // unk_0A3084.cpp
SItem* MakeItem(int id);                             // SItemManager.cpp
SItem* PlayerEquipped(SAccountPlayer* player, int slot);

u8 BagAdd(SBag* bag, SItem* item, int notify);
u8 BagRemove(SBag* bag, SItem* item);
u8 BagTake(SBag* bag, SItem* item);

static inline ItemList* ListOf(SBag* bag) {
    return (ItemList*)&((SBackpack*)bag)->mList;
}
static inline SPlayer* OwnerOf(SBag* bag) {
    return (SPlayer*)((SBackpack*)bag)->mOwner;
}

static inline const u16& IdOf(const SPlayer* player) {
    return player->mId;
}
static inline const u16& NetIdOf(const SItem* item) {
    return item->mNetId;
}

SBackpack::SBackpack(SPlayer* owner) : SItem(5, 0x76) {
    Host1FF0(&mList);
    Host2004(&mList, (int)mSlots, 14);
    mOwner = (SCreature*)owner;
}

SBackpack::~SBackpack() {
    ItemArrayIter it = ItemArrayIter(mList.mItems, mList.mCount, 1);
    while (!it.IsEnd()) {
        SItem* item = (SItem*)ItemIterGet(&it);
        ItemListRemove((ItemList*)&mList, item);
        item->V30(this);
        delete item;
        it.Next();
    }
}

// Adds an item (telling the clients when notify is set); 0 when full.
static inline void SendBagAdded(u16 ownerId, u16 netId, u16 id, u8 state) {
    if (BeginHostMsg(0x237)) {
        HostWriteU16(ownerId);
        HostWriteU16(netId);
        HostWriteU16(id);
        HostWriteU8(state);
        EndHostMsg();
    }
}
u8 BagAdd(SBag* bag, SItem* item, int notify) {
    u8 added = ItemListAdd(ListOf(bag), item);
    if (added) {
    if ((u8)notify) {
        HostSendEscaped(OwnerOf(bag));
        SendBagAdded(OwnerOf(bag)->mId, item->mNetId, item->mId, item->mState);
        item->V2C((SBackpack*)bag);
    }
    return 1;
    }
    return 0;
}

// Adds a new item of an ID.
u8 BagDuplicate(SBag* bag, int id) {
    SItem* item = MakeItem(id);
    if (item) {
        u8 added = BagAdd(bag, item, 1);
        if (!added) {
            delete item;
        }
        return added;
    }
    return 0;
}

static inline void SendBagRemoved(u16 ownerId, u16 netId) {
    if (BeginHostMsg(0x238)) {
        HostWriteU16(ownerId);
        HostWriteU16(netId);
        HostWriteS8(1);
        EndHostMsg();
    }
}

// Takes an item out of the list; returns its net ID.
static inline u16 DropItem(SBag* bag, SItem* item) {
    u16 netId = NetIdOf(item);
    item->V30((SBackpack*)bag);
    ItemListRemove(ListOf(bag), item);
    return netId;
}

// Takes an item out and deletes it, telling the clients.
#pragma push
#pragma opt_common_subs off
u8 BagRemove(SBag* bag, SItem* item) {
    if (item && ListHas(ListOf(bag), item)) {
        u16 netId = DropItem(bag, item);
        delete item;
        HostSendEscaped(OwnerOf(bag));
        SendBagRemoved(IdOf(OwnerOf(bag)), netId);
        return 1;
    }
    return 0;
}
#pragma pop

// Takes an item out without deleting it, telling the clients.
#pragma push
#pragma opt_common_subs off
u8 BagTake(SBag* bag, SItem* item) {
    if (item && ListHas(ListOf(bag), item)) {
        u16 netId = DropItem(bag, item);
        HostSendEscaped(OwnerOf(bag));
        SendBagRemoved(IdOf(OwnerOf(bag)), netId);
        return 1;
    }
    return 0;
}
#pragma pop

// Deletes the items used through UseSpecial (flag 0x80).
extern "C" void DeleteUsedSpecialItems(SBag* bag) {
    gItemNotice = 1;
    ItemArrayIter it = ItemArrayIter((SItem**)ListOf(bag)->mItems, ListOf(bag)->mCount, 1);
    while (!it.IsEnd()) {
        SItem* item = (SItem*)ItemIterGet(&it);
        if (item->mFlags & 0x80) {
            BagTake(bag, item);
            delete item;
        }
        it.Next();
    }
    gItemNotice = 0;
}

void SBag::Discard(u16 id) {
    BagRemove(this, fn_8001983C(gIdObjects, id));
}

// Removes the first item of an ID.
extern "C" u8 RemoveBagItemById(SBag* bag, int id) {
    ItemArrayIter it = ItemArrayIter((SItem**)ListOf(bag)->mItems, ListOf(bag)->mCount, 1);
    while (!it.IsEnd()) {
        SItem* item = (SItem*)ItemIterGet(&it);
        if (id == item->mId) {
            return BagRemove(bag, item);
        }
        it.Next();
    }
    return 0;
}

// Deletes everything but money (telling the clients when notify is set).
#pragma push
#pragma opt_common_subs off
#pragma push
#pragma opt_loop_invariants off
void BagCall110B48(SBag* bag, int notify) {
    ItemArrayIter it = ItemArrayIter((SItem**)ListOf(bag)->mItems, ListOf(bag)->mCount, 1);
    while (!it.IsEnd()) {
        SItem* item = (SItem*)ItemIterGet(&it);
        if (item->mKind != 1) {
            ItemListRemove(ListOf(bag), item);
            item->V30((SBackpack*)bag);
            delete item;
        }
        it.Next();
    }
    if ((u8)notify) {
        SPlayer* owner = OwnerOf(bag);
        if (owner->mType == 0x8011) {
            HostSendEscaped(owner);
            u16 ownerId = OwnerOf(bag)->mId;
            if (BeginHostMsg(0x239)) {
                HostWriteU16(ownerId);
                EndHostMsg();
            }
        }
    }
}
#pragma pop
#pragma pop

SItem* SBag::Find(u16 id) {
    SItem* item = fn_8001983C(gIdObjects, id);
    if (item && ListHas(&((SBackpack*)this)->mList, item)) {
        return item;
    }
    return 0;
}

// The first item used through UseSpecial, if any.
u32 BagHasRoom(SBag* bag) {
    ItemArrayIter it = ItemArrayIter((SItem**)ListOf(bag)->mItems, ListOf(bag)->mCount, 0);
    while (!it.IsEnd()) {
        SItem* item = (SItem*)ItemIterGet(&it);
        if (item->mFlags & 0x80) {
            return (u32)item;
        }
        it.Next();
    }
    return 0;
}

// The money item (made when there is none).
#pragma push
#pragma opt_common_subs off
extern "C" SItem* BagMoneyItem(SBag* bag) {
    int index = ListIndexOf(ListOf(bag), 0x77, 0);
    if (index != -1) {
        return (SItem*)ItemAt(ListOf(bag), index);
    }
    SItem* money = MakeItem(0x77);
    BagAdd(bag, money, 0);
    return money;
}
#pragma pop

// Saves the contents (ID and, for money, the amount) and the equipped slots.
#pragma push
#pragma opt_loop_invariants off
extern "C" void WriteBagItems(SBag* bag, mpsStream* out) {
    for (int i = 0; i < 14; i++) {
        SItem* item = (SItem*)ItemAt(ListOf(bag), i);
        if (item) {
            out->WriteS16(item->mId);
            switch (item->mId) {
            case 0x77:
                out->WriteU32(((SMoneyItem*)item)->mAmount);
                break;
            default:
                out->WriteU32(0);
                break;
            }
        } else {
            out->WriteS16(0);
            out->WriteU32(0);
        }
    }
    for (int i = 0; i < 3; i++) {
        SItem* item = PlayerEquipped((SAccountPlayer*)OwnerOf(bag), i);
        if (item) {
            out->WriteU32(ItemListIndexOf(ListOf(bag), item));
        } else {
            out->WriteU32(-1);
        }
    }
}
#pragma pop

// Loads what WriteBagItems saved.
#pragma push
#pragma opt_loop_invariants off
extern "C" void ReadBagItems(SBag* bag, mpsStream* in) {
    for (int i = 0; i < 14; i++) {
        u16 id;
        u32 amount;
        in->ReadU16(&id);
        in->ReadU32(&amount);
        if (id != 0) {
            switch (id) {
            case 0x77:
                ((SMoneyItem*)BagMoneyItem(bag))->SetAmount(amount);
                break;
            default: {
                SItem* item = MakeItem(id);
                if (!item) {
                    item = MakeItem(0x7A);
                    while (true) {
                    }
                }
                if (!item) {
                    while (true) {
                    }
                }
                BagAdd(bag, item, 0);
                break;
            }
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        u32 index;
        in->ReadU32(&index);
        if ((int)index != -1) {
            SItem* item = (SItem*)ItemAt(ListOf(bag), index);
            ((SAccountPlayer*)OwnerOf(bag))->Equip(item, 0);
        }
    }
}
#pragma pop
