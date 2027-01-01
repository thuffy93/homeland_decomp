// An item that can be equipped (alone and client): equipping it records
// its ID in the owner's slot for its subtype and in the equipment slot
// array.
#include "game/Item.h"
#include "game/StateCCP.h"

int ItemSubtype(int id);

class SlotArray3 {
public:
    void Set(int slot, void* item);
};

class CEquipment : public CItem {
public:
    CEquipment(u16 netId, int id);
    virtual ~CEquipment();
    virtual u8 IsFlag0() const;
    void Equip(CControllablePlayer* owner, u8 on);
};

CEquipment::CEquipment(u16 netId, int id) : CItem(netId, id) {
    mKind = 4;
}

CEquipment::~CEquipment() {}

// The subtype call goes through a tiny inline: its result then goes straight
// to r30, as in the original (the decomp-permuter trick from IndexOf).
static inline int SubtypeOf(int id) {
    return ItemSubtype(id);
}

void CEquipment::Equip(CControllablePlayer* owner, u8 on) {
    int slot = SubtypeOf(mId);
    if (!owner->GetWeapon()) {
        while (true) {
        }
    }
    if (on) {
        static const u8 kEquipped = 1;
        mState |= kEquipped;
        ((u16*)owner->GetWeapon())[slot] = mId;
        if (owner->VB8()) {
            owner->VB8()->Set(slot, this);
        }
    } else {
        mState &= ~1;
        ((u16*)owner->GetWeapon())[slot] = 0;
        if (owner->VB8()) {
            owner->VB8()->Set(slot, 0);
        }
    }
}

u8 CEquipment::IsFlag0() const {
    u8 result = 0;
    if ((mFlags & 1) && (mState & 1)) {
        result = 1;
    }
    return result;
}
