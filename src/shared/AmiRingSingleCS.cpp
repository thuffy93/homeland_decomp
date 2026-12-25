// The player's command ring items (client and alone; CMyPlayer_2's rings use them):
// status, techniques, items, joining hands, chat, asking (the creature or
// place the HUD points at), going home or retreating, and the singles'
// command. Placeholder names.
// NONMATCHING: AmiRingStatus::IsEnabled (92.9%) and AmiRingChat::IsEnabled (88.9%) return CanShow's
// and CanStartTalk's result without narrowing it (no clrlwi), as if the callee returned int. But with
// CanShow as int its own code and GetLabel stop matching, CanStartTalk as int fails the gate, and
// IsEnabled alone as u8 or bool breaks most of the other items (measured over the whole build).
// What does work: MenuItemRing::IsEnabled as bool together with CanGoHome, CanSaveHere, CanStartTalk,
// CCreature::VD0 and the bodies' result locals. Then every item is exact and both units match; it
// changes shared headers.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/AmiRingSingleCS.h"
#endif
#include "game/StateCCP.h"
#include "game/RelMenu.h"
#include "game/RelMenuItemRing.h"
#include "game/NetMsg.h"
#include "game/Camera.h"
#include "game/Condition.h"
#include "game/common.h"

extern "C" {
void PlaceRingCaption(void* frame);
void OpenBackpack(void* player);  // opens the backpack (CMyPlayer_2.cpp)
void fn_3_2E050(void* player);  // joins hands
void fn_3_2E2E4(void* player);  // the singles' command
void fn_3_301B4(void* player);  // goes home
extern int lbl_804D6DA4;        // online
extern s8 lbl_3_bss_5B78A;
extern u8 lbl_3_data_1452C;
extern const char* const lbl_3_rodata_26DF8; // the labels
extern const char* const lbl_3_rodata_26DFC;
extern const char* const lbl_3_rodata_26E00;
extern const char* const lbl_3_rodata_26E04;
extern const char* const lbl_3_rodata_26E08;
extern const char* const lbl_3_rodata_26E0C;
extern const char* const lbl_3_rodata_26E10;
extern const char* const lbl_3_rodata_26E14;
extern const char* const lbl_3_rodata_26E18;
extern const char* const lbl_3_rodata_26E1C;
extern const char* const lbl_3_rodata_26E20;
extern const char* const lbl_3_rodata_26E24;
extern const char* const lbl_3_rodata_26E28;
extern const char* const lbl_3_rodata_26E2C;
#ifdef MODULE_ALONE
u8 fn_2_74B84(int area);  // the area is a field (no going home)
extern const char* const lbl_2_rodata_3A95C;
extern const char* const lbl_2_rodata_3A960;
extern const char* const lbl_2_rodata_3A964;
struct CModeGame;
CModeGame* CurrentGameMode();
void GameModeEnd(CModeGame* mode, int next, int save);
#endif
}

class MenuRingYesNo : public Menu {
public:
    MenuRingYesNo(const MenuPoint& center, void* user, MenuStack* stack,
                  int (*callback)(void* user, int choice, MenuRingYesNo* menu), u8 flag, u8 swap,
                  const MenuPoint& offset, const char* caption);

    /* 0x10 */ u8 m10[4];
};

static char sNone[4] = "";

static inline CControllablePlayer* P(void* user) {
    return (CControllablePlayer*)user;
}
static inline u8 F8(void* user, int offset) {
    return ((u8*)user)[offset];
}
// The player's state allows a plain command (not down, not bound).
static inline int CanAct(void* user) {
    Condition* c = &P(user)->mCondition;
    int ok = 0;
    if (!((s8*)user)[0x49] && c->mSlots[2] != 3 && c->mSlots[0xB] == 0x21 && !c->IsActionLocked()) {
        ok = 1;
    }
    return ok;
}

class AmiRingStatus : public MenuItemRing {
public:
    AmiRingStatus();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
    bool CanShow(void* user) const;
};

AmiRingStatus::AmiRingStatus() : MenuItemRing(0x40) {}

const char* AmiRingStatus::GetLabel(void* user) const {
    if (!lbl_804D6DA4) {
        return lbl_3_rodata_26DF8;
    }
    if (CanShow(user)) {
        return lbl_3_rodata_26DF8;
    }
    return lbl_3_rodata_26DFC;
}

int AmiRingStatus::IsEnabled(void* user) {
    return !lbl_804D6DA4 ? CanShow(user) : true;
}

int AmiRingStatus::Run(void* user, Menu* menu) const {
    P(user)->V11C();
    return 0;
}

bool AmiRingStatus::CanShow(void* user) const {
    P(user)->GetCamera();
    return lbl_3_bss_5B78A == 0;
}

class AmiRingTechnique : public MenuItemRing {
public:
    AmiRingTechnique();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingTechnique::AmiRingTechnique() : MenuItemRing(0xF00000) {}

const char* AmiRingTechnique::GetLabel(void* user) const {
    if (*(int*)((u8*)user + 0x4B0) == 0) {
        return sNone;
    }
    return lbl_3_rodata_26E04;
}

int AmiRingTechnique::IsEnabled(void* user) {
    if (F8(user, 0x63) == 0x10) {
        return 1;
    }
    if (((Condition*)P(user)->V4C())->IsActionLocked()) {
        return 0;
    }
    return 1;
}

int AmiRingTechnique::Run(void* user, Menu* menu) const {
    P(user)->V120();
    return 0;
}

class AmiRingItemInventory : public MenuItemRing {
public:
    AmiRingItemInventory();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingItemInventory::AmiRingItemInventory() : MenuItemRing(0) {}

const char* AmiRingItemInventory::GetLabel(void* user) const {
    return lbl_3_rodata_26E00;
}

int AmiRingItemInventory::IsEnabled(void* user) {
    Condition* c = &P(user)->mCondition;
    int ok = 0;
    if (c->mSlots[2] != 3 && c->mSlots[0xB] == 0x21 && !c->IsActionLocked()) {
        ok = 1;
    }
    return ok;
}

int AmiRingItemInventory::Run(void* user, Menu* menu) const {
    OpenBackpack(user);
    return 0;
}

class AmiRingConnectHands : public MenuItemRing {
public:
    AmiRingConnectHands();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingConnectHands::AmiRingConnectHands() : MenuItemRing(0x20) {}

const char* AmiRingConnectHands::GetLabel(void* user) const {
    return lbl_3_rodata_26E1C;
}

int AmiRingConnectHands::IsEnabled(void* user) {
    return CanAct(user);
}

int AmiRingConnectHands::Run(void* user, Menu* menu) const {
    fn_3_2E050(user);
    return 0;
}

class AmiRingChat : public MenuItemRing {
public:
    AmiRingChat();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingChat::AmiRingChat() : MenuItemRing(0xF) {}

const char* AmiRingChat::GetLabel(void* user) const {
    return !lbl_804D6DA4 ? sNone : lbl_3_rodata_26E18;
}

int AmiRingChat::IsEnabled(void* user) {
    return P(user)->CanStartTalk();
}

int AmiRingChat::Run(void* user, Menu* menu) const {
    P(user)->StartTalk();
    return 0;
}

class AmiRingAsk : public MenuItemRing {
public:
    AmiRingAsk();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingAsk::AmiRingAsk() : MenuItemRing(0) {}

static inline PlayerHud* HudOf(void* user) {
    return &P(user)->GetData()->mHud;
}

const char* AmiRingAsk::GetLabel(void* user) const {
    CCreature* t = HudOf(user)->Target();
    if (t) {
        if (t->mSunk) {
            return lbl_3_rodata_26E14;
        }
        if (t->mType & 0x80) {
            if (t->mType == 0x4081) {
                return lbl_3_rodata_26E0C;
            }
            return lbl_3_rodata_26E10;
        }
        return lbl_3_rodata_26E08;
    }
    if (*(int*)((u8*)HudOf(user) + 0x10) != 0) {
        return lbl_3_rodata_26E10;
    }
    return lbl_3_rodata_26E08;
}

int AmiRingAsk::IsEnabled(void* user) {
    Condition* c = (Condition*)P(user)->GetStatus();
    if (((s8*)user)[0x49] || c->IsActionLocked() || c->mSlots[2] == 3 || P(user)->V74()) {
        return 0;
    }
    CCreature* t = HudOf(user)->Target();
    if (t) {
        if (t->mSunk) {
            return 1;
        }
        return t->VD0();
    }
    return *(int*)((u8*)HudOf(user) + 0x10) != 0;
}

static inline void WaitMessage(CControllablePlayer* p) {
    ChangeState(p, new (p) StateCCPWaitMessage);
}

int AmiRingAsk::Run(void* user, Menu* menu) const {
    CControllablePlayer* p = P(user);
    CCreature* t = HudOf(p)->Target();
    if (t) {
        if (t->mSunk) {
            u16 to = t->mId;
            u16 id = p->mId;
            if (NetMsgBegin(0x111)) {
                NetMsgWriteU16(id);
                NetMsgWriteU16(to);
                NetMsgEnd();
            }
            WaitMessage(p);
            return 1;
        }
        if ((u8)t->VD0()) {
            u16 to = t->mId;
            u16 id = p->mId;
            if (NetMsgBegin(0x119)) {
                NetMsgWriteU16(id);
                NetMsgWriteU16(to);
                NetMsgEnd();
            }
            WaitMessage(p);
            return 1;
        }
        return 1;
    }
    u8* hud = (u8*)HudOf(p);
    u16 place;
    if (*(int*)(hud + 0x10) == 2) {
        place = *(u16*)(hud + 0x18);
    } else {
        place = 0xFFFF;
    }
    if (place != 0xFFFF) {
        u16 id = p->mId;
        if (NetMsgBegin(0x11A)) {
            NetMsgWriteU16(id);
            NetMsgWriteU16(place);
            NetMsgEnd();
        }
        WaitMessage(p);
        return 1;
    }
    return 0;
}

extern "C" int CanGoHome();
extern "C" int fn_3_39544(void* user, Menu* menu, u8 retreat);

class AmiRingRetreat : public MenuItemRing {
public:
    AmiRingRetreat();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingRetreat::AmiRingRetreat() : MenuItemRing(0) {}

const char* AmiRingRetreat::GetLabel(void* user) const {
    if (((s8*)user)[0x49]) {
        return lbl_3_rodata_26E24;
    }
    return sNone;
}

int AmiRingRetreat::IsEnabled(void* user) {
    return CanGoHome();
}

int AmiRingRetreat::Run(void* user, Menu* menu) const {
    return fn_3_39544(user, menu, 1);
}

// Whether the player may go home from here.
extern "C" int CanGoHome() {
    if (!lbl_3_data_1452C || *(int*)((u8*)&gCamera + CAM_OFS(0x104)) == 0x102) {
        return 0;
    }
    return 1;
}

static int OnGoHome(void* user, int choice, MenuRingYesNo* menu);

// Asks whether to go home (or retreat).
// A menu's stack, read through a call (loaded before the points are built).
static inline MenuStack* MenuStackOf(Menu* menu) { return menu->mStack; }

extern "C" int fn_3_39544(void* user, Menu* menu, u8 retreat) {
#ifdef MODULE_ALONE
    const char* text;
    if (fn_2_74B84(*(int*)((u8*)&gCamera + 0xC0))) {
        text = lbl_2_rodata_3A960;
    } else if (retreat) {
        text = lbl_2_rodata_3A95C;
    } else {
        text = lbl_2_rodata_3A964;
    }
#else
    const char* text = retreat ? lbl_3_rodata_26E28 : lbl_3_rodata_26E2C;
#endif
    MenuRingYesNo* m =
        new MenuRingYesNo(MenuPoint(0x140, 0xF0), user, MenuStackOf(menu), OnGoHome, 1, 0, MenuPoint(0, 0), text);
    PlaceRingCaption(m->mFrame);
    return 0;
}

// (The original saves the player in r31 inside the yes case, not on entry.)
#pragma push
#pragma opt_propagation off
static int OnGoHome(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1: {
        void* player = user;
#ifdef MODULE_ALONE
        if (fn_2_74B84(*(int*)((u8*)&gCamera + 0xC0))) {
            GameModeEnd(CurrentGameMode(), 2, 1);
            return 3;
        }
#endif
        fn_3_301B4(player);
        return 3;
    }
    }
    return 1;
}
#pragma pop

#ifndef MODULE_ALONE
class AmiRingSingleCS : public MenuItemRing {
public:
    AmiRingSingleCS();
    virtual const char* GetLabel(void* user) const;
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingSingleCS::AmiRingSingleCS() : MenuItemRing(0) {}

const char* AmiRingSingleCS::GetLabel(void* user) const {
    return lbl_3_rodata_26E20;
}

int AmiRingSingleCS::IsEnabled(void* user) {
    return CanAct(user);
}

int AmiRingSingleCS::Run(void* user, Menu* menu) const {
    fn_3_2E2E4(user);
    return 0;
}
#endif

AmiRingStatus gMenuPartA;
AmiRingTechnique gMenuPartB;
AmiRingItemInventory gMenuPartC;
AmiRingConnectHands gMenuPartD;
AmiRingChat gMenuPartE;
AmiRingAsk gMenuPartF;
AmiRingRetreat gMenuPartG;
#ifndef MODULE_ALONE
AmiRingSingleCS lbl_3_bss_45FBC;
#endif
