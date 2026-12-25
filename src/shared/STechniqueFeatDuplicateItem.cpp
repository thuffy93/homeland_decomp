// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

// Duplicates an item of the owner's bag, paying for it (an account
// player's feat).
class STechniqueFeatDuplicateItem : public STechnique {
public:
    STechniqueFeatDuplicateItem(TechniqueParam& param);
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ u16 mSlot; // the bag slot
};

// An account player's creature type, as an enum: compared as an int, it
// gives the original's "addis r0, r3, 0; cmplwi r0, 0x8011".
enum { kAccountType = 0x8011 };

static Phenomenon* MakeDuplicate(SCreature* owner, u16 item);

STechniqueFeatDuplicateItem::STechniqueFeatDuplicateItem(TechniqueParam& param) : STechnique(param) {
    mSlot = param.mModel;
    if (mSlot == 0xFFFF) {
        HANG();
    }
}

u8 STechniqueFeatDuplicateItem::CanUse(SCreature* owner, int arg) {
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
    Phenomenon* phenomenon = MakeDuplicate(owner, item->mId);
    if (!phenomenon) {
        return 0;
    }
    delete phenomenon;
    return 1;
}

void STechniqueFeatDuplicateItem::Execute(SCreature* owner, s16* time) {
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
    Phenomenon* phenomenon = MakeDuplicate(owner, item->mId);
    owner->Receive(phenomenon, &result, owner);
    if (result.mItem == 0) {
        owner->Base()->AddPower((s16)V1C(owner));
    }
    msg.Add(&result);
    delete phenomenon;
    Send(owner, &msg);
    *time = VariantB(0xB, owner->mModelId);
}

static Phenomenon* MakeDuplicate(SCreature* owner, u16 item) {
    return new PhenomenonDuplicateItem(item);
}
