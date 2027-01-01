// Script builtins on the current account player (alone PlayerItems13FCA4, server
// PlayerItems13FCA4): naming, equipping and unequipping items, and the bag. The
// callees are not decompiled yet; names are placeholders.
#include "types.h"
#include "game/SCreature.h"

extern "C" unsigned long strlen(const char* s);

void* CurrentWorld13C();
SAccountPlayer* WorldAccountPlayer(void* world);             // alone 0xC4B74
int PlayerSetName(SAccountPlayer* player, const char* name); // alone 0xC47BC
SItem* PlayerEquipped(SAccountPlayer* player, int slot);     // alone 0xAAD48
int PlayerCallBBE94(SAccountPlayer* player, u8 a);
int PlayerCallBBFA0(SAccountPlayer* player, u8 a);
int PlayerCallC4ADC(SAccountPlayer* player, int a);
int ItemSubtype(int item);
SItem* MakeItem(int item);                     // alone 0x10FAC8
u8 BagAdd(SBag* bag, SItem* item, int a);      // alone 0x11061C
void BagRemove(SBag* bag, SItem* item);        // alone 0x110798
int BagCall110B48(SBag* bag, int a);

struct PlayerFlags {
    u8 unk0[0x48];
    u8 m48;
};
PlayerFlags* PlayerFlagsC9BB4();

// The bag's item list (as in MenuBackpack.h).
struct ItemList {
    /* 0x0 */ u8 _0[5];
    /* 0x5 */ u8 mCount;
};
SItem* ItemAt(const ItemList* list, int index);

struct BagView {
    /* 0x00 */ u8 unk0[0x4C];
    /* 0x4C */ ItemList mItems;
};

static inline u8 ItemKind(SItem* item) {
    return ((u8*)item)[4];
}

static inline SAccountPlayer* Player() {
    SAccountPlayer* player = WorldAccountPlayer(CurrentWorld13C());
    if (player == 0) {
        while (true) {
        }
    }
    return player;
}

static inline BagView* PlayerBag(SAccountPlayer* player) {
    BagView* bag = (BagView*)player->GetBag();
    if (bag == 0) {
        while (true) {
        }
    }
    return bag;
}

int SetPlayerName(const char* name) {
    if (strlen(name) + 1 > 13) {
        while (true) {
        }
    }
    return PlayerSetName(Player(), name);
}

u16 UnequipSlot(int slot, int flag);

u16 EquipItem(int item, int flag) {
    SAccountPlayer* player = Player();
    u16 removed = UnequipSlot(ItemSubtype(item), 0);
    SItem* it = MakeItem(item);
    if (!BagAdd(player->GetBag(), it, 0)) {
        while (true) {
        }
    }
    if (flag) {
        player->Equip(it, 2);
    } else {
        player->Equip(it, 1);
    }
    return removed;
}

void EquipAllKind4() {
    SAccountPlayer* player = Player();
    BagView* bag = PlayerBag(player);
    int count = bag->mItems.mCount;
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            SItem* it = ItemAt(&bag->mItems, i);
            if (ItemKind(it) == 4) {
                player->Equip(it, 1);
            }
        }
    }
}

u16 UnequipSlot(int slot, int flag) {
    SAccountPlayer* player = Player();
    u16 id = 0;
    SItem* it = PlayerEquipped(player, slot);
    if (it) {
        id = it->mId;
        if (flag) {
            player->Unequip(it, 2);
        } else {
            player->Unequip(it, 1);
        }
        BagRemove(player->GetBag(), it);
    }
    return id;
}

void UnequipAllKind4() {
    SAccountPlayer* player = Player();
    BagView* bag = PlayerBag(player);
    int count = bag->mItems.mCount;
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            SItem* it = ItemAt(&bag->mItems, i);
            if (ItemKind(it) == 4) {
                player->Unequip(it, 1);
            }
        }
    }
}

u8 BagCount() {
    return PlayerBag(Player())->mItems.mCount;
}

static inline u16 TakeItem(BagView* bag, SItem* it) {
    u16 id = it->mId;
    BagRemove((SBag*)bag, it);
    return id;
}

u16 TakeFirstItem() {
    BagView* bag = PlayerBag(Player());
    int count = bag->mItems.mCount;
    if (count == 0) {
        return 0;
    }
    return TakeItem(bag, ItemAt(&bag->mItems, 0));
}

int BagScript110B48() {
    return BagCall110B48((SBag*)PlayerBag(Player()), 0);
}

int PlayerScriptBBE94() {
    return PlayerCallBBE94(Player(), 1);
}

int PlayerScriptBBFA0() {
    return PlayerCallBBFA0(Player(), 1);
}

int PlayerScriptC4ADC(int a) {
    return PlayerCallC4ADC(Player(), a);
}

u8 PlayerFlagBit() {
    return PlayerFlagsC9BB4()->m48 & 1;
}
