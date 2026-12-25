// The ring menu for the picked item (client and alone): use it, equip it,
// throw it and so on, the commands chosen for the item; an item-info frame
// beside it for some kinds. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuRingPC.h"
#endif
#include "game/RelMenu.h"
#include "game/RelMenuItemRing.h"
#include "game/FrameEquipStatChange.h"
#include "game/StateCCP.h"
#include "game/Item.h"
#include "game/common.h"

extern "C" {
CItem* PickedItem(const CMyPlayer* p);                                  // the picked item
u8 CanUseItemNow(CMyPlayer* p, const ItemUse* use, CItem* item);           // whether it can be done
int OnItemMenuChoice(CMyPlayer* p, Menu* menu, CItem* item, const int* use);  // does it
extern const char* gPeculiarUseLabels[]; // the command labels (MenuRingPCLabels.cpp)
}

// The kinds a peculiar item may be used as, in order of preference.
static const int sPeculiarKinds[3] = {2, 3, 1};
// The frame's closed flag.
static const u8 sClosed = 0x40;

// A ring menu (main.dol): its layout and the menu.
struct MenuLayout {
    /* 0x00 */ void* mItems[8];
    /* 0x20 */ void* mCallback;
    /* 0x24 */ f32 mRadius;
};
class MenuRing : public Menu {
public:
    MenuRing(const MenuPoint& center, void* user, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
             const MenuPoint& offset, const char* caption);
    virtual ~MenuRing() {}
};

extern char sRingPCNone[4]; // "" (defined after the layout, as in the original)

// What a ring command does to the item (an ItemUse, returned in memory).
struct RingUse {
    RingUse() {}
    RingUse(int kind) : mKind(kind) {}
    RingUse(const RingUse& other) : mKind(other.mKind) {}
    int mKind;
};

// An item command on the ring.
class MIRingPC : public MenuItemRing {
public:
    MIRingPC(int command) : mCommand(command) {}

    virtual const char* GetLabel(void* user) const {
        RingUse use = GetUse(user);
        const int& kind = use.mKind;
        return kind < 7 ? gPeculiarUseLabels[kind] : sRingPCNone;
    }
    virtual bool IsEnabled(void* user) {
        CMyPlayer* p = (CMyPlayer*)user;
        CItem* item = PickedItem(p);
        RingUse use = GetUse(p);
        bool ok = 0;
        if (CanUseItemNow(p, (const ItemUse*)&use, item)) {
            ok = 1;
        }
        return ok;
    }
    virtual int Run(void* user, Menu* menu) const {
        CMyPlayer* p = (CMyPlayer*)user;
        CItem* item = PickedItem(p);
        RingUse use = GetUse(p);
        return OnItemMenuChoice(p, menu, item, &use.mKind);
    }
    // What the command does to the item (5 becomes 6 when the HUD points
    // at a creature that is sunk).
    virtual RingUse GetUse(void* user) const {
        int command = mCommand;
        if (command == 5) {
            CCreature* target = ((CControllablePlayer*)user)->GetData()->mHud.Target();
            if (target && target->mSunk) {
                command = 6;
            }
        }
        return RingUse(command);
    }

    /* 0x8 */ int mCommand;
};

// The command of a peculiar item: the first kind it can be used as.
class MIRingPCPeculiarCommand : public MIRingPC {
public:
    MIRingPCPeculiarCommand() : MIRingPC(0xFF) {}

    virtual RingUse GetUse(void* user) const {
        CItem* item = PickedItem((CMyPlayer*)user);
        for (u32 i = 0; i < 3; i++) {
            RingUse use(sPeculiarKinds[i]);
            if (item->CanUse((const ItemUse*)&use)) {
                return use;
            }
        }
        return RingUse(0xFF);
    }
};

class MenuRingPC : public MenuRing {
public:
    MenuRingPC(const MenuPoint& center, CMyPlayer* p, MenuStack* stack, int dir);
    virtual ~MenuRingPC();

    /* 0x10 */ Frame* mInfo;
};

static MIRingPC sUse(0);
static MIRingPC sEquip(4);
static MIRingPC sThrow(5);
static MIRingPCPeculiarCommand sPeculiar;

static MenuLayout sLayout = {{&sEquip, 0, &sPeculiar, 0, &sUse, 0, &sThrow, 0}, 0, 96.0f};
char sRingPCNone[4] = "";

MenuRingPC::MenuRingPC(const MenuPoint& center, CMyPlayer* p, MenuStack* stack, int dir)
    : MenuRing(center, p, stack, &sLayout, dir, 1, MenuPoint(0, 0), sRingPCNone) {
    CItem* item = PickedItem(p);
    mInfo = 0;
    if ((int)item->mKind == 4) {
        mInfo = new FrameEquipStatChange(0x190, 0xC8, p, item, this);
    }
}

MenuRingPC::~MenuRingPC() {
    if (mInfo) {
        ((u8*)mInfo)[2] |= sClosed;
        mInfo = 0;
    }
}
