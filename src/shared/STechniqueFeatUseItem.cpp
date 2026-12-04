// A monster using the item it holds. Placeholder names.
// NONMATCHING: Execute (99.3%): the monster and the held item swap registers
// (the message writer temporary is allocated before the item).
// Batch 57 tried: all 24 declare-up-front orders of item/monster/
// target/result, with and without `& 0xFFFF` on the held item (no change). A C
// harness could not reproduce the UseKind temporary.
#include "game/STechnique.h"

struct ItemKindInfo {
    u16 mValue;
    u8 mUseKind; // < 0x1F
    u8 unk3;
    u16 mFlags;
};
extern const ItemKindInfo gItemKind[];

SItem* MakeItem(int id);                         // SItemManager.cpp
u8 ItemQueryB(int item);                         // below
SMonster* CreatureCallC7BAC(CCreature* creature); // the creature as a monster (placeholder)
// Tells the clients what came of using an item (alone 0x10F5B8; placeholder).
void SendItemResult(SCreature* owner, int result, u16 a, u16 b, int item, TechniqueMsg* msg);

// The monster's held item (placeholder).
static inline u16& HeldItem(SMonster* monster) {
#ifdef MODULE_SERVER
    return *(u16*)((u8*)monster + 0x496);
#else
    return *(u16*)((u8*)monster + 0x492);
#endif
}

// What an item is used as (< 0x1F; placeholder).
struct UseKind {
    UseKind(int kind) {
        if (kind >= 0x1F) {
            HANG();
        }
        mKind = kind;
    }
    int mKind;
};

STECHNIQUE_CLASS_E(STechniqueFeatUseItem);

STechniqueFeatUseItem::STechniqueFeatUseItem(TechniqueParam& param) : STechnique(0x71, 4, param.mTarget) {}

void STechniqueFeatUseItem::Execute(SCreature* owner, s16* time) {
    int item;
    SMonster* monster = CreatureCallC7BAC(owner->Base());
    SCreature* target = owner->mZone->Find(mTarget);
    owner->OnTechniqueTarget(target);
    item = HeldItem(monster);
    int result;
    if (item != 0) {
        if (ItemQueryB(item)) {
            SItem* it = MakeItem(item);
            if (it) {
                u16 id = monster->mId;
                bool used = it->Use(monster, &UseKind(gItemKind[it->mId].mUseKind).mKind, id, time);
                delete it;
                if (used) {
                    HeldItem(monster) = 0;
                }
                return;
            }
            result = 1;
        } else {
            result = 1;
        }
    } else {
        result = 2;
    }
    TechniqueMsg msg;
    SendItemResult(owner, result, owner->mId, 0xFFFF, item, &msg);
    *time = VariantB(0x14, owner->unk2);
}

// Whether a monster can use an item.
u8 ItemQueryB(int item) {
    u16 items[12] = {0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x80, 0x81, 0x82, 0x8B, 0x8C, 0x98, 0x8A};
    for (int i = 0; i < 12; i++) {
        if (item == items[i]) {
            return 1;
        }
    }
    return 0;
}
