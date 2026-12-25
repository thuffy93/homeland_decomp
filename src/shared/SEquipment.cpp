// Equipment: items worn in one of the owner's equipment slots (weapon,
// shield, necklace; the slot is the item's subtype). Placeholder names.
#include "game/SCreature.h"
#include "game/STechnique.h"

SEquipment::SEquipment(int id) : SItem(4, id) {
    if (id < 1) {
        HANG();
    }
    if (id > 0x75) {
        HANG();
    }
}

SEquipment::~SEquipment() {}

bool SEquipment::Use(SCreature* user, int* arg, u16 target, s16* time) {
    user->Base()->AddPower(-(s16)V20());
    int technique = ItemTechnique(mId);
    if (technique) {
        u8 buf[TECHNIQUE_BUF];
        STechnique* t = CreateTechnique(technique, *arg, target, 0, buf, sizeof(buf));
        if (t) {
            t->Execute(user, time);
            t->Started(user);
        }
    } else {
        UseAndSend(user, arg, target, 0);
        switch (ItemSubtype(mId)) {
        case 0:
            *time = VariantB(0x9A, user->mModelId);
            break;
        case 1:
            *time = VariantB(0x9B, user->mModelId);
            break;
        case 2:
            *time = 0x1E;
            break;
        }
    }
    return 0;
}

u8 SEquipment::CanUse(SCreature* user, int* arg, u16 target, int* msg) {
    if (!(mState & kEquipped)) {
        return false;
    }
    return SItem::CanUse(user, arg, target, msg) != 0;
}

Phenomenon* SEquipment::MakePhenomenon(SCreature* user, SCreature* target) {
    return 0;
}

void SEquipment::OnEquip(SCreature* owner, u8 on, bool notify) {
    if (owner->GetWeapon() == 0) {
        HANG();
    }
    int slot = ItemSubtype(mId);
    if (on) {
        mState |= kEquipped;
        (&owner->GetWeapon()->mItem)[slot] = mId;
    } else {
        mState &= ~kEquipped;
        (&owner->GetWeapon()->mItem)[slot] = 0;
    }
}

void SEquipment::V30(SBackpack* bag) {
    if (mState & kEquipped) {
        ((SAccountPlayer*)bag->mOwner)->Unequip(this, 2);
    }
}
