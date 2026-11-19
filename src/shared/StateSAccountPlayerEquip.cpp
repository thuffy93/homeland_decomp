// An account player equipping or taking off an item. Placeholder names.
#include "game/StateS.h"

StateSAccountPlayerEquip::StateSAccountPlayerEquip(SCreature* owner, u16 slot, u8 equip) {
    mSlot = slot;
    mEquip = equip;
    mKey.mActorId = mKey.mTargetId = owner->mId;
    mKey.mKind = 6;
}

u8 StateSAccountPlayerEquip::IsBlocked(SCreature* owner) {
    if (StateSCreatureDoAction::IsBlocked(owner)) {
        return 1;
    }
    if (owner->mParams.mStatus[0xB] != 0x21) {
        return 1;
    }
    SBag* bag = owner->GetBag();
    if (!bag) {
        return 0;
    }
    SItem* item = bag->Find(mSlot);
    return item == 0;
}

void StateSAccountPlayerEquip::Act(SCreature* owner) {
    SAccountPlayer* player = ToAccountPlayer(owner);
    SBag* bag = owner->GetBag();
    if (!bag) {
        HANG();
    }
    SItem* item = bag->Find(mSlot);
    if (!item) {
        HANG();
    }
    if (mEquip) {
        player->Equip(item, 2);
    } else {
        player->Unequip(item, 2);
    }
    if (mEquip) {
        if (ItemSubtype(item->mId) == 0) {
            mTimer = HostMotionLength(0x8F, player->unk2);
        } else if (ItemSubtype(item->mId) == 1) {
            mTimer = HostMotionLength(0x90, player->unk2);
        } else {
            mTimer = 0;
        }
    } else {
        mTimer = 0;
    }
}

int StateSAccountPlayerEquip::GetId() {
    return 0xE;
}
