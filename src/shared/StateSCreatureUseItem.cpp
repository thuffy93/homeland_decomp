// Using an item from the bag. Placeholder names.
#include "game/StateS.h"

void EndTechnique(SCreature* owner); // alone 0xAC8D0 (placeholder)

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    static ScriptValue Make(int raw);
};
int ScriptRawOf(void* p);

class StateSCreatureUseItem : public StateSCreatureDoAction {
public:
    StateSCreatureUseItem(SCreature* owner, u16 slot, int kind, u16 target, u16 b, int c);
    StateSCreatureUseItem(SCreature* owner, u16 slot, u16 a, u16 b);
    virtual int GetId();
    virtual bool IsBlocked(SCreature* owner);
    virtual void Act(SCreature* owner);
    virtual void Finish(SCreature* owner);

    /* 0x1C */ u16 mSlot;
    /* 0x1E */ u16 mItem;
    /* 0x20 */ int mKind;
    /* 0x24 */ u16 mPlace;
    /* 0x26 */ u16 mPointedId;
    /* 0x28 */ int mChoice;
};

StateSCreatureUseItem::StateSCreatureUseItem(SCreature* owner, u16 slot, int kind, u16 target, u16 b, int c) {
    mSlot = slot;
    if (kind >= 0x1F) {
        HANG();
    }
    mKind = kind;
    mPlace = 0xFFFF;
    mPointedId = b;
    mChoice = c;
    if (kind == 2 || kind == 1) {
        target = owner->mId;
    }
    mKey.mActorId = owner->mId;
    mKey.mTargetId = target;
    mKey.mKind = 2;
    SItem* item = owner->GetBag()->Find(mSlot);
    mKey.mArg = item ? item->mId : 0;
}

StateSCreatureUseItem::StateSCreatureUseItem(SCreature* owner, u16 slot, u16 a, u16 b) {
    mSlot = slot;
    mKind = -1;
    mPlace = a;
    mPointedId = b;
    mKey.mActorId = owner->mId;
    mKey.mTargetId = 0xFFFF;
}

bool StateSCreatureUseItem::IsBlocked(SCreature* owner) {
    if (StateSCreatureDoAction::IsBlocked(owner)) {
        return 1;
    }
    if (owner->mParams.mSlots[0xB] != 0x21) {
        return 1;
    }
    SBag* bag = owner->GetBag();
    if (!bag) {
        return 1;
    }
    SItem* item = bag->Find(mSlot);
    if (item == 0) {
        return 1;
    }
    return item->CanUse(owner, &mKind, mKey.mTargetId, &mMsgMode) == 0;
}

void StateSCreatureUseItem::Act(SCreature* owner) {
    SBag* bag = owner->GetBag();
    if (!bag) {
        HANG();
    }
    SItem* item = bag->Find(mSlot);
    mItem = item->mId;
    if (mItem == 0x98) {
        SCreature* target = owner->mZone->Find(mKey.mTargetId);
        if (target && (int)target->mModelId == 0x242) {
            ScriptValue args[1];
            args[0] = ScriptValue::Make(ScriptRawOf((u8*)owner + 0x60));
            owner->mZone->CallScript("onPlayerUseGarlicToDrakuro", 1, args, 1);
            return;
        }
    }
    SPlayer* player = ToPlayer(owner);
    if (item->mFlags & 0x80) {
        if (item->UseSpecial(player, mPlace, &mTimer)) {
            bag->Discard(mSlot);
        }
    } else {
        FaceTarget(owner);
        u16 slot = mSlot;
        if (item->Use(player, &mKind, mKey.mTargetId, &mTimer)) {
            bag->Discard(slot);
        }
        if (mItem == 0x15A) {
            delete item;
        }
    }
}

void StateSCreatureUseItem::Finish(SCreature* owner) {
    u16 b = mPointedId;
    u16 a = mPlace;
    u16 slot = mSlot;
    SBag* bag = owner->GetBag();
    if (!bag) {
        HANG();
    }
    SItem* item = bag->Find(slot);
    if (item && item->Finish(owner, mChoice)) {
        bag->Discard(slot);
    }
    owner->Act(mKey.mTargetId, &mKey.mKind);
    item = bag->Find(slot);
    if (item && (item->mFlags & 0x80)) {
        if (!owner->CanGuard() && !owner->V70()) {
            item->FinishSpecial(owner, b, a);
        }
    } else {
        EndTechnique(owner);
    }
}

int StateSCreatureUseItem::GetId() {
    return 7;
}
