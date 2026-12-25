// STechniqueFeatSearchTreasure and the PhenomenonGeneric result it sends
// (the unit is named after the phenomenon's RTTI string). Placeholder names.
#include "game/STechnique.h"
#include "game/TargetFilter.h"

// Looks for treasure: in the treasure map, the result says so; elsewhere
// it marks the hidden items around the owner.
class STechniqueFeatSearchTreasure : public STechnique {
public:
    STechniqueFeatSearchTreasure(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
};

// A hidden item on the ground (type 0x8081; placeholder).
struct SHiddenItem {
    /* 0x000 */ u8 unk0[4];
    /* 0x004 */ u16 mType;
    /* 0x006 */ u8 unk6[0x492 - 6];
    /* 0x492 */ u8 mHidden;
};

static inline SHiddenItem* AsHiddenItem(CCreature* c) {
    return ((SHiddenItem*)c)->mType == 0x8081 ? (SHiddenItem*)c : 0;
}

STechniqueFeatSearchTreasure::STechniqueFeatSearchTreasure(TechniqueParam& param) : STechnique(0x22, 0, param.mTarget) {}

void STechniqueFeatSearchTreasure::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    if (owner->mZone->MapId() == 0xBC) {
        PhenomenonGeneric phenomenon(mId, 0);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        owner->Receive(&phenomenon, &result, owner);
        msg.Add(&result);
    } else {
        u8 count = 0;
        for (CreatureIter it = AreaCreatures((Camera*)owner->mZone); it.mCur < it.mEnd; it.Next()) {
            SHiddenItem* item = AsHiddenItem(*it.mCur);
            if (item && item->mHidden) {
                if (count >= 30) {
                    break;
                }
                ApplyTo(owner, (SCreature*)item, &msg);
                count++;
            }
        }
    }
    Send(owner, &msg);
    *time = VariantB(0x15, owner->mModelId);
}

void STechniqueFeatSearchTreasure::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    PhenomenonDummy phenomenon;
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    target->Receive(&phenomenon, &result, owner);
    msg->Add(&result);
}
