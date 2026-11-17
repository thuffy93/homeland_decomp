// Using an item (alone and client): the motion depends on the item; items
// of category 4 show a weapon (subtype 0) or a shield (subtype 1) on the
// user. Base of the special item uses (UseItemBigBrave*).
// NONMATCHING: the constructor (99.8%): register naming in the technique-class
// lookup.
#include "game/StateCC.h"
#include "game/Effect.h"

static const ActionParam sUseItemParam = {6, 0};
static const EffectSpec sWeaponSpec = {0x62F, 0, 0, 1.0f, 4, 0, 1, 0, 0x101, 0};
static EffectSpec sShieldSpec = {0x62F, 0, 0, 1.0f, 4, 0, 1, 0, 0x101, 0};

class MotionStateCCUseItem : public MotionStateCCAction {
public:
    MotionStateCCUseItem(int item, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    static void ShowWeapon(CCreature* owner);
    static void ShowShield(CCreature* owner, s16 start);

    /* 0x3F0 */ int mItem;
};

MotionStateCCUseItem::MotionStateCCUseItem(int item, const ActionTargetList* targets)
    : MotionStateCCAction(targets, &sUseItemParam, 0xE1, 0) {
    mItem = item;
    mParam.a = 2;
    mParam.b = mItem;
    if (ItemCategory(mItem) == 4) {
        switch (ItemSubtype(mItem)) {
        case 0:
            mMotion = 0x9A;
            break;
        case 1:
            mMotion = 0x9B;
            break;
        default:
            HANG();
        }
    } else {
        switch (mItem) {
        case 0x8D:
        case 0x8E:
        case 0x8F:
        case 0x90:
            mMotion = 0x93;
            break;
        case 0x79:
            mMotion = 0x94;
            break;
        case 0xB7:
            mMotion = 0x9C;
            break;
        default:
            mMotion = 0x8D;
            break;
        }
    }
    if ((u32)(GetTechniqueClass(gItemKind[mItem].mTechniqueClass).mFlags & 3) == 1) {
        mMode = 1;
    }
}

void MotionStateCCUseItem::Enter(CCreature* owner) {
    switch (ItemSubtype(mItem)) {
    case 0:
        ShowWeapon(owner);
        break;
    case 1:
        ShowShield(owner, 0);
        break;
    }
    FaceTarget(owner);
    ApplyTargets(owner);
}

void MotionStateCCUseItem::ShowWeapon(CCreature* owner) {
    EffectSpec spec = sWeaponSpec;
    DropIfDead(new (4) EffectCCrWeapon(&spec, owner));
}

void MotionStateCCUseItem::ShowShield(CCreature* owner, s16 start) {
    sShieldSpec.unk4 = start;
    DropIfDead(new (4) EffectCCrShield(&sShieldSpec, owner));
}

int MotionStateCCUseItem::GetId() {
    return 0x22;
}
