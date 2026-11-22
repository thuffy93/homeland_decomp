// The ring menu for the picked item (client and alone): use it, equip it,
// throw it and so on, the commands chosen for the item; an item-info frame
// beside it for some kinds. Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuRingPC.h"
#endif
#include "game/RelMenu.h"
#include "game/RelMenuItemRing.h"
#include "game/RelFrame.h"
#include "game/StateCCP.h"
#include "game/Item.h"
#include "game/common.h"

extern "C" {
CItem* fn_3_2E6F4(CMyPlayer* p);                                         // the picked item
u8 fn_3_2C5B0(CMyPlayer* p, const ItemUse* use, CItem* item);           // whether it can be done
int fn_3_2E758(CMyPlayer* p, Menu* menu, CItem* item, const int* use);  // does it
Frame* fn_3_581C4(void* mem, int x, int y, CMyPlayer* p, CItem* item, Menu* menu); // the item-info frame
extern const char* lbl_3_data_14804[]; // the command labels (unk_05C670.cpp)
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

static char sNone[4] = "";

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

    virtual const char* GetLabel(void* user) {
        RingUse use = GetUse(user);
        int kind = use.mKind;
        return kind < 7 ? lbl_3_data_14804[kind] : sNone;
    }
    virtual int IsEnabled(void* user) {
        CItem* item = fn_3_2E6F4((CMyPlayer*)user);
        RingUse use = GetUse(user);
        int ok = 0;
        if (fn_3_2C5B0((CMyPlayer*)user, (const ItemUse*)&use, item)) {
            ok = 1;
        }
        return ok;
    }
    virtual int Run(void* user, Menu* menu) {
        CItem* item = fn_3_2E6F4((CMyPlayer*)user);
        RingUse use = GetUse(user);
        return fn_3_2E758((CMyPlayer*)user, menu, item, &use.mKind);
    }
    // What the command does to the item (5 becomes 6 when the HUD points
    // at a creature that is sunk).
    virtual RingUse GetUse(void* user) {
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

    virtual RingUse GetUse(void* user) {
        CItem* item = fn_3_2E6F4((CMyPlayer*)user);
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

MenuRingPC::MenuRingPC(const MenuPoint& center, CMyPlayer* p, MenuStack* stack, int dir)
    : MenuRing(center, p, stack, &sLayout, dir, 1, MenuPoint(0, 0), sNone) {
    CItem* item = fn_3_2E6F4(p);
    mInfo = 0;
    if ((int)item->mKind == 4) {
        Frame* info = (Frame*)Frame::operator new(0x24);
        if (info) {
            info = fn_3_581C4(info, 0x190, 0xC8, p, item, this);
        }
        mInfo = info;
    }
}

MenuRingPC::~MenuRingPC() {
    if (mInfo) {
        ((u8*)mInfo)[2] |= sClosed;
        mInfo = 0;
    }
}
