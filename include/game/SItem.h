#ifndef GAME_SITEM_H
#define GAME_SITEM_H

#include "types.h"
#include "game/Item.h"

class SCreature;
class SPlayer;
class Phenomenon;
struct PhenomenonResult;
struct TechniqueMsg;
class SAccountPlayer;

struct SBackpack; // below: what the items' V2C/V30 get

// Sends an item use's results to the clients (SItem.cpp; placeholder).
void SendItemResult(SCreature* user, int a, u16 target, u16 netId, int id, TechniqueMsg* msg);

// The technique an item starts when used, or 0 (Item.cpp; placeholder).
int ItemTechnique(int id); // fn_2_1814
int ItemSubtype(int item); // (as in StateCC.h)

// An item held by a host creature (SItem.cpp). Allocated from the item
// pool (gIdObjects, SItemManager.cpp). The hierarchy (RTTI): Item > SItem >
// SToolItem (> SToolZoneJumpOut > SBondItem, SMoneyItem, ...) and SItem >
// SEquipment (> SWeapon, SShield, SNecklace). Destructors are out of line
// in every class. Placeholder names.
struct SItem : public Item {
    SItem(u8 kind, int id); // registers the item (mNetId)
    static void* operator new(u32 size);
    static void operator delete(void* p);

    // A weapon's effect after a hit (SWeapon.cpp; placeholder).
    void OnHit(SCreature* owner, SCreature* target, PhenomenonResult* result); // fn_2_113BE8

    // Whether the user can use it now (SItem.cpp; placeholder).
    u8 CanUseImpl(SCreature* user, u16 target, int* msg);
    // The 0x80-flag items' use and finish (SItem.cpp; placeholders).
    bool UseSpecial(SCreature* user, u16 arg, s16* time);
    // Runs the player's or the target's script event (onItemNetIDUsed,
    // onUseEventItemNetID); true when it started.
    bool FinishSpecial(SCreature* user, u16 a, u16 b);
    // Applies the item to the technique's targets (SItem.cpp; placeholder).
    void ApplyToTargets(SCreature* user, int* arg, u16 target, TechniqueMsg* msg);
    // Sends the use's results to the clients (SendItemResult).
    void SendResult(SCreature* user, u16 target, TechniqueMsg* msg, int a);
    // Applies the item to the target and sends the results (placeholder).
    void UseAndSend(SCreature* user, int* arg, u16 target, int a); // fn_2_10F0E0

    // Item: /* 0x0 */ mNetId, /* 0x2 */ mId, /* 0x4 */ mKind (1 money,
    // 2 tool, 3 bond), /* 0x5 */ mState, /* 0x6 */ mFlags (0x80: used
    // through UseSpecial), /* 0x8 */ unk8, /* 0xC */ vtable.

    virtual ~SItem(); // slot 0x10
    // Uses the item; nonzero when it is used up (placeholder names).
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time); // slot 0x14 (SItem: hangs)
    virtual u8 CanUse(SCreature* user, int* arg, u16 target, int* msg) { // slot 0x18
        return CanUseImpl(user, target, msg);
    }
    virtual u8 Finish(SCreature* user, int arg); // slot 0x1C (SItem: 0)
    virtual int V20() const;                     // slot 0x20 (a lookup by mId)
    // Applies MakePhenomenon's phenomenon to the target and adds the result.
    virtual void ApplyTo(SCreature* user, SCreature* target, TechniqueMsg* msg); // slot 0x24
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);    // slot 0x28 (SItem: none)
    virtual void V2C(SBackpack* bag); // slot 0x2C (SItem: nothing)
    virtual void V30(SBackpack* bag); // slot 0x30 (SItem: nothing)
};

// A host creature's backpack (SBackpack.cpp): the bag item, holding up to
// 14 items in a list over its slot block. The host code also sees it as
// SBag (SCreature.h). Placeholder names.
struct SBackpack : public SItem {
    SBackpack(SPlayer* owner);
    virtual ~SBackpack();

    // Its item list (an ItemList, ItemList.h; kept opaque here because
    // some host sources declare their own ItemList).
    struct List {
        /* 0x0 */ SItem** mItems;
        /* 0x4 */ u8 mMax;
        /* 0x5 */ u8 mCount;
    };

    /* 0x10 */ SItem* mSlots[14];
    /* 0x48 */ SCreature* mOwner;
    /* 0x4C */ List mList;
};

// Usable tools (SToolItem.cpp).
struct SToolItem : public SItem {
    SToolItem(int id);
    virtual ~SToolItem();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 Finish(SCreature* user, int arg);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
    virtual void V2C(SBackpack* bag);
    virtual void V30(SBackpack* bag);
    // The user's motion (0x8D; some tools 0x8E on others).
    int UseMotion(bool onSelf);

    /* 0x10 */ u16 m10;
    /* 0x12 */ u8 unk12[2];
};

// The zone jump-out tool (SToolZoneJumpOut.cpp).
struct SToolZoneJumpOut : public SToolItem {
    SToolZoneJumpOut(int id);
    virtual ~SToolZoneJumpOut();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 Finish(SCreature* user, int arg);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
    // The user's motion (hides SToolItem's).
    int UseMotion(bool onSelf);

    /* 0x14 */ u16 mTarget;
};

// A bond (SBondItem.cpp): a zone jump-out of kind 3.
struct SBondItem : public SToolZoneJumpOut {
    SBondItem(int id);
    virtual ~SBondItem();
};

// The golem eggs (SToolGolemEgg.cpp, SToolGolemEggAce.cpp; the constructors
// are inline, in SItemManager.cpp).
struct SToolGolemEgg : public SToolItem {
    SToolGolemEgg(int id) : SToolItem(id) {}
    virtual ~SToolGolemEgg();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 Finish(SCreature* user, int arg);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
};

struct SToolGolemEggAce : public SToolItem {
    SToolGolemEggAce(int id) : SToolItem(id) {}
    virtual ~SToolGolemEggAce();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 Finish(SCreature* user, int arg);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
};

// The boomerang (SToolBoomerang.cpp).
struct SToolBoomerang : public SToolItem {
    SToolBoomerang(int id);
    virtual ~SToolBoomerang();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 Finish(SCreature* user, int arg);
};

// Money (SMoneyItem.cpp): an amount of 0-99999.
struct SMoneyItem : public SToolItem {
    SMoneyItem(int id);
    virtual ~SMoneyItem();
    // Sets the amount, clamped; returns what did not fit (negative: below 0).
    int SetAmount(int amount);
    int AddAmount(int amount);

    /* 0x14 */ int mAmount;
};

// Equipment (SEquipment.cpp).
struct SEquipment : public SItem {
    static const u8 kEquipped = 1; // mState
    SEquipment(int id);
    virtual ~SEquipment();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 CanUse(SCreature* user, int* arg, u16 target, int* msg);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
    virtual void V30(SBackpack* bag);
    // Equips (on) or unequips the item on the owner; notify: tell the
    // clients (placeholder).
    virtual void OnEquip(SCreature* owner, u8 on, bool notify); // slot 0x34
};

// Weapons (SWeapon.cpp).
struct SWeapon : public SEquipment {
    static const u8 kRandomVsSentinels = 4; // PhenomenonDamage::mDamageFlags
    SWeapon(int id);
    virtual ~SWeapon();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual u8 CanUse(SCreature* user, int* arg, u16 target, int* msg);
    virtual u8 Finish(SCreature* user, int arg);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
    virtual void OnEquip(SCreature* owner, u8 on, bool notify);
    // The damage of an attack with the weapon (SPlayer.cpp; placeholder).
    struct PhenomenonDamage* MakeDamage(SCreature* user, s16 amount, u8 crit, s16 power, u8 flags);
    // Sends the owner's charge to the clients (placeholder).
    void SendCharge(SCreature* owner);

    /* 0x10 */ s8 mDevilForm; // the devil sword is in its devil form
};

// Shields (SShield.cpp).
struct SShield : public SEquipment {
    SShield(int id);
    virtual ~SShield();
    virtual bool Use(SCreature* user, int* arg, u16 target, s16* time);
    virtual Phenomenon* MakePhenomenon(SCreature* user, SCreature* target);
    virtual void OnEquip(SCreature* owner, u8 on, bool notify);
    // The shield's effect when the owner guards an attack (placeholder).
    void OnGuard(SCreature* owner, SCreature* attacker, s16 power, int a, int damage);
};

// The necklace slot (SNecklace.cpp).
struct SNecklace : public SEquipment {
    SNecklace(int id);
    virtual ~SNecklace();
    virtual void OnEquip(SCreature* owner, u8 on, bool notify);
};

#endif
