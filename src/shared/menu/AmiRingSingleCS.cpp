// The player's command ring items (client and alone; CMyPlayer_2's rings use them):
// status, techniques, items, joining hands, chat, asking (the creature or
// place the HUD points at), going home or retreating, and the singles'
// command. Placeholder names.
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
void OpenConnectRing(void* player);  // joins hands
void OpenSingleCommandRing(void* player);  // the singles' command
void RequestReturnHome(void* player);  // goes home
extern int gNotFirstPlay;        // 0: the first-play adventure, 1: every other scene
extern s8 gPlayerStatusHidden;
extern u8 gPlayerGaugesShown;
extern const char* const gMsgStatusLabel; // the labels
extern const char* const gMsgPointsLabel;
extern const char* const gMsgItemsLabel;
extern const char* const gMsgTechniquesLabel;
extern const char* const gMsgAskLabel;
extern const char* const gMsgOpenLabel;
extern const char* const gMsgExamineLabel;
extern const char* const gMsgReceiveLabel;
extern const char* const gMsgTalkLabel;
extern const char* const gMsgHoldHandsLabel;
extern const char* const gMsgFeelingsLabel;
extern const char* const gMsgRetreatLabel;
extern const char* const gMsgAskRetreatToSafety;
extern const char* const gMsgAskGiveUpAndRetreat;
#ifdef MODULE_ALONE
u8 IsNoSaveArea(int area);  // the area is a field (no going home)
extern const char* const gMsgAskRespawnSafe;
extern const char* const gMsgAskGiveUpToTitle;
extern const char* const gMsgAskRetreatLoseMoney;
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

    /* 0x10 */ u8 mCallback[4];
};

static char sNone[4] = "";

static inline CControllablePlayer* P(void* user) {
    return (CControllablePlayer*)user;
}
static inline u8 F8(void* user, int offset) {
    return ((u8*)user)[offset];
}
// The player's state allows a plain command (not down, not bound).
static inline bool CanAct(void* user) {
    Condition* c = &P(user)->mCondition;
    bool ok = 0;
    if (!((s8*)user)[0x49] && c->mSlots[2] != 3 && c->mSlots[0xB] == 0x21 && !c->IsActionLocked()) {
        ok = 1;
    }
    return ok;
}

class AmiRingStatus : public MenuItemRing {
public:
    AmiRingStatus();
    virtual const char* GetLabel(void* user) const;
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
    bool CanShow(void* user) const;
};

AmiRingStatus::AmiRingStatus() : MenuItemRing(0x40) {}

const char* AmiRingStatus::GetLabel(void* user) const {
    if (!gNotFirstPlay) {
        return gMsgStatusLabel;
    }
    if (CanShow(user)) {
        return gMsgStatusLabel;
    }
    return gMsgPointsLabel;
}

bool AmiRingStatus::IsEnabled(void* user) {
    return !gNotFirstPlay ? CanShow(user) : true;
}

int AmiRingStatus::Run(void* user, Menu* menu) const {
    P(user)->V11C();
    return 0;
}

bool AmiRingStatus::CanShow(void* user) const {
    P(user)->GetCamera();
    return gPlayerStatusHidden == 0;
}

class AmiRingTechnique : public MenuItemRing {
public:
    AmiRingTechnique();
    virtual const char* GetLabel(void* user) const;
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingTechnique::AmiRingTechnique() : MenuItemRing(0xF00000) {}

const char* AmiRingTechnique::GetLabel(void* user) const {
    if (*(int*)((u8*)user + 0x4B0) == 0) {
        return sNone;
    }
    return gMsgTechniquesLabel;
}

bool AmiRingTechnique::IsEnabled(void* user) {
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
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingItemInventory::AmiRingItemInventory() : MenuItemRing(0) {}

const char* AmiRingItemInventory::GetLabel(void* user) const {
    return gMsgItemsLabel;
}

bool AmiRingItemInventory::IsEnabled(void* user) {
    Condition* c = &P(user)->mCondition;
    bool ok = 0;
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
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingConnectHands::AmiRingConnectHands() : MenuItemRing(0x20) {}

const char* AmiRingConnectHands::GetLabel(void* user) const {
    return gMsgHoldHandsLabel;
}

bool AmiRingConnectHands::IsEnabled(void* user) {
    return CanAct(user);
}

int AmiRingConnectHands::Run(void* user, Menu* menu) const {
    OpenConnectRing(user);
    return 0;
}

class AmiRingChat : public MenuItemRing {
public:
    AmiRingChat();
    virtual const char* GetLabel(void* user) const;
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingChat::AmiRingChat() : MenuItemRing(0xF) {}

const char* AmiRingChat::GetLabel(void* user) const {
    return !gNotFirstPlay ? sNone : gMsgTalkLabel;
}

bool AmiRingChat::IsEnabled(void* user) {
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
    virtual bool IsEnabled(void* user);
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
            return gMsgReceiveLabel;
        }
        if (t->mType & 0x80) {
            if (t->mType == 0x4081) {
                return gMsgOpenLabel;
            }
            return gMsgExamineLabel;
        }
        return gMsgAskLabel;
    }
    if (*(int*)((u8*)HudOf(user) + 0x10) != 0) {
        return gMsgExamineLabel;
    }
    return gMsgAskLabel;
}

bool AmiRingAsk::IsEnabled(void* user) {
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
    return *(void**)((u8*)HudOf(user) + 0x10);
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

extern "C" bool CanGoHome();
extern "C" int AskGoHome(void* user, Menu* menu, u8 retreat);

class AmiRingRetreat : public MenuItemRing {
public:
    AmiRingRetreat();
    virtual const char* GetLabel(void* user) const;
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingRetreat::AmiRingRetreat() : MenuItemRing(0) {}

const char* AmiRingRetreat::GetLabel(void* user) const {
    if (((s8*)user)[0x49]) {
        return gMsgRetreatLabel;
    }
    return sNone;
}

bool AmiRingRetreat::IsEnabled(void* user) {
    return CanGoHome();
}

int AmiRingRetreat::Run(void* user, Menu* menu) const {
    return AskGoHome(user, menu, 1);
}

// Whether the player may go home from here.
extern "C" bool CanGoHome() {
    if (!gPlayerGaugesShown || *(int*)((u8*)&gCamera + CAM_OFS(0x104)) == 0x102) {
        return 0;
    }
    return 1;
}

static int OnGoHome(void* user, int choice, MenuRingYesNo* menu);

// Asks whether to go home (or retreat).
// A menu's stack, read through a call (loaded before the points are built).
static inline MenuStack* MenuStackOf(Menu* menu) { return menu->mStack; }

extern "C" int AskGoHome(void* user, Menu* menu, u8 retreat) {
#ifdef MODULE_ALONE
    const char* text;
    if (IsNoSaveArea(*(int*)((u8*)&gCamera + 0xC0))) {
        text = gMsgAskGiveUpToTitle;
    } else if (retreat) {
        text = gMsgAskRespawnSafe;
    } else {
        text = gMsgAskRetreatLoseMoney;
    }
#else
    const char* text = retreat ? gMsgAskRetreatToSafety : gMsgAskGiveUpAndRetreat;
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
        if (IsNoSaveArea(*(int*)((u8*)&gCamera + 0xC0))) {
            GameModeEnd(CurrentGameMode(), 2, 1);
            return 3;
        }
#endif
        RequestReturnHome(player);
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
    virtual bool IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

AmiRingSingleCS::AmiRingSingleCS() : MenuItemRing(0) {}

const char* AmiRingSingleCS::GetLabel(void* user) const {
    return gMsgFeelingsLabel;
}

bool AmiRingSingleCS::IsEnabled(void* user) {
    return CanAct(user);
}

int AmiRingSingleCS::Run(void* user, Menu* menu) const {
    OpenSingleCommandRing(user);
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
AmiRingSingleCS gAmiRingSingleCS;
#endif
