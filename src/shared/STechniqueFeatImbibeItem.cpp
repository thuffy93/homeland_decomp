// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// An item's healing amount (Item.cpp; placeholder name).
#ifdef MODULE_SERVER
#define ItemHealAmount GetItemHealAmount
#else
#define ItemHealAmount GetItemHealAmount
#endif
extern "C" int ItemHealAmount(int item);

// An account player's creature type, as an enum: compared as an int, it
// gives the original's "addis r0, r3, 0; cmplwi r0, 0x8011".
enum { kAccountType = 0x8011 };

// An item's stat bonuses (the item table, checked).
struct ItemStats {
    /* 0x00 */ u8 unk0[6];
    /* 0x06 */ s16 mAttack;  // weapons (subtype 0)
    /* 0x08 */ s16 mDefense; // armour (subtype 1)
    /* 0x0A */ u8 unkA[6];
    /* 0x10 */ s16 mPow;     // accessories (subtype 2); meaning not yet known
    /* 0x12 */ u8 unk12[6];
};
static inline ItemStats* ItemEntry(int item) {
    if (item < 1 || item > 0x75) {
        HANG();
    }
    return &((ItemStats*)(gItemTable - 1))[item];
}

// Consumes an item of the owner's bag for its effect (an account player's
// feat).
class STechniqueFeatImbibeItem : public STechnique {
public:
    STechniqueFeatImbibeItem(TechniqueParam& param);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ u16 mSlot; // the bag slot
};

Phenomenon* MakeImbibe(SCreature* owner, int item);

STechniqueFeatImbibeItem::STechniqueFeatImbibeItem(TechniqueParam& param) : STechnique(param) {
    mSlot = param.mModel;
    if (mSlot == 0xFFFF) {
        HANG();
    }
}

u8 STechniqueFeatImbibeItem::CanUse(SCreature* owner, int arg) {
    if (!CanUseImpl(owner, arg, 0)) {
        return 0;
    }
    SBag* bag = owner->GetBag();
    if (!bag) {
        HANG();
    }
    SItem* item = bag->Find(mSlot);
    if (!item) {
        return 0;
    }
    Phenomenon* phenomenon = MakeImbibe(owner, item->mId);
    if (!phenomenon) {
        return 0;
    }
    delete phenomenon;
    return 1;
}

void STechniqueFeatImbibeItem::Execute(SCreature* owner, s16* time) {
    if ((int)owner->mType != kAccountType) {
        HANG();
    }
    if (mTarget != owner->mId) {
        HANG();
    }
    SBag* bag = owner->GetBag();
    if (!bag) {
        HANG();
    }
    SItem* item = bag->Find(mSlot);
    if (!item) {
        HANG();
    }
    TechniqueMsg msg;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    PhenomenonImbibeItem imbibe(item->mId);
    owner->Receive(&imbibe, &result, owner);
    msg.Add(&result);
    Phenomenon* phenomenon = MakeImbibe(owner, item->mId);
    owner->Receive(phenomenon, &result, owner);
    msg.Add(&result);
    delete phenomenon;
    bag->Discard(mSlot);
    Send(owner, &msg);
    *time = VariantB(0xB, owner->mModelId);
}

Phenomenon* MakeImbibe(SCreature* owner, int item) {
    int amount;
    int category = ItemCategory(item);
    if (category == 2) {
        s16 hp = ItemHealAmount(item);
        if (hp >= 0) {
            return new PhenomenonHealHp(hp, VariantB(0xB, owner->mModelId));
        }
    } else if (category == 4) {
        switch (ItemSubtype(item)) {
        case 0:
            amount = ItemEntry(item)->mAttack;
            if (amount >= 0) {
                return new PhenomenonTemporaryAddStr(amount, 0x708);
            }
            break;
        case 1:
            amount = ItemEntry(item)->mDefense;
            if (amount >= 0) {
                return new PhenomenonTemporaryAddAgi(amount, 0x708);
            }
            break;
        case 2: {
            int pow = ItemEntry(item)->mPow;
            // (a copy the original keeps)
            s32 heal = pow;
            if (pow >= 0) {
                return new PhenomenonHealPow(heal);
            }
            break;
        }
        }
    }
    return 0;
}
