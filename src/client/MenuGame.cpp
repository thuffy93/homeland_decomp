// The game menu (client): a ring of the config menu, the message log and
// going home (or retreating), which asks first and saves when it can.
// Also emits MenuRing's inline destructor. Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#include "game/common.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"

class CCreature;

extern "C" {
void* CurrentGameMode();               // the play mode (placeholder)
void GameModeQuit(void* mode);      // leaves it
void fn_3_72D60(MenuStack* stack, void* user, int (*done)(int result)); // saves
void fn_3_72470(MenuStack* stack); // the config menu (unk_072470.cpp)
u8 CanGoHome();                   // whether the player may go home (AmiRingSingleCS.cpp)
int fn_3_39544(void* player, Menu* menu, u8 retreat); // goes home (AmiRingSingleCS.cpp)
void fn_8000C728(void* log, const char* text, int a); // adds a line to the message log (main.dol)
void PlaceRingCaption(void* frame);
extern int lbl_804D6DA4;
extern int lbl_804D6D48;
extern int lbl_3_bss_5BC14; // saving is off
extern void* lbl_804D6FB8;  // the message log (main.dol)
extern const char* lbl_804D96A4; // the texts (main.dol)
extern const char* lbl_804D96BC;
extern const char* lbl_804D96C0;
extern const char* lbl_804D96C4;
extern const char* lbl_804D96E8[]; // the return question
extern const char* const lbl_3_rodata_26E24; // "retreat"
}
extern CCreature* gLocalPlayer;
void OpenChargeSheet(int count, MenuStack* stack, ChargeSheet* sheet);

// A player's menu stack (CControllablePlayer+0x6E8).
static inline MenuStack* StackOf(void* player) {
    return *(MenuStack**)((u8*)player + 0x6E8);
}

// A menu point built in place (as GodGameMenu.h's).
struct Point : public MenuPoint {
    Point(u16 px, u16 py) {
        x = px;
        y = py;
    }
};

class MIRingGameConfig : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) const { return lbl_804D96C4; }
    virtual int Run(void* user, Menu* menu) const {
        fn_3_72470(menu->mStack);
        return 0;
    }
};

class MIRingGameLog : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) const { return lbl_804D96C0; }
    virtual int Run(void* user, Menu* menu) const {
        int n = gSysMsgSheet.mHead;
        if (n == 0) {
            fn_8000C728(lbl_804D6FB8, lbl_804D96A4, 0);
            return 3;
        }
        OpenChargeSheet(n, menu->mStack, &gSysMsgSheet);
        return 0;
    }
};

// Retreating (going home at once) or going home after asking; X switches.
class MIRingGameRetreat : public MenuItemRing {
public:
    MIRingGameRetreat() : mRetreat(0) {}
    virtual void Update(void* user, Menu* menu) {
        if (!CanGoHome()) {
            mRetreat = 0;
            return;
        }
        int enabled;
        if (mRetreat) {
            enabled = IsEnabled(user);
        } else {
            mRetreat = 1;
            enabled = IsEnabled(user);
            mRetreat = 0;
        }
        if (enabled & 0xFF) {
            PlayerPad pad = *(PlayerPad*)((u8*)StackOf(user) + 0x7C);
            u8 pressed = fn_80022DE0(&pad) ? (lbl_8030A138[pad.mPort].mButtons >> 6) & 1 : 0;
            if (pressed) {
                fn_80029D18(4);
                mRetreat = !mRetreat;
            }
        }
    }

    /* 0x8 */ s8 mRetreat;
};

// A menu's stack, read through a call: the question then loads it before
// building its points.
static inline MenuStack* MenuStackOf(Menu* menu) { return menu->mStack; }

int OnReturnAsked(void* user, int choice, MenuRingYesNo* menu);

class MIRingGameReturnHome : public MIRingGameRetreat {
public:
    virtual const char* GetLabel(void* user) const { return mRetreat ? lbl_3_rodata_26E24 : lbl_804D96BC; }
    virtual int IsEnabled(void* user) {
        if (mRetreat) {
            return 1;
        }
        return 1;
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mRetreat) {
            return fn_3_39544(user, menu, 0);
        } else {
            MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), OnReturnAsked, 1, 0,
                                                 Point(0, 0), lbl_804D96E8[0]);
            PlaceRingCaption(m->mFrame);
        }
        return 0;
    }
};

class MenuGame : public MenuRing {
public:
    MenuGame(const MenuPoint& center, void* user, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
             const MenuPoint& offset, const char* caption);
    virtual ~MenuGame();
    virtual void Update();
};

static MIRingGameReturnHome sReturnHome;
static MIRingGameLog sLog;
static MIRingGameConfig sConfig;
static MenuGame* sMenu;
static u8 sClosing;

static MenuLayout sLayout = {{0, 0, 0, 0, 0, 0, 0, 0}, 0, 136.0f};
static char sNone[4] = "";

extern "C" MenuGame* fn_3_69F90() {
    if (sMenu) {
        return 0;
    }
    sClosing = 0;
    if (lbl_804D6DA4 && lbl_804D6D48 != 11) {
        sLayout.mItems[2] = &sReturnHome;
        sLayout.mItems[6] = &sLog;
    }
    CCreature* p = gLocalPlayer;
    sLayout.mItems[0] = &sConfig;
    sReturnHome.mRetreat = 0;
    sMenu = new MenuGame(Point(0x140, 0xF0), p, StackOf(p), &sLayout, 6, 1, Point(0, 0), sNone);
    return sMenu;
}

MenuGame::MenuGame(const MenuPoint& center, void* user, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
                   const MenuPoint& offset, const char* caption)
    : MenuRing(center, user, stack, layout, dir, flag, offset, caption) {
    if (sMenu) {
        while (true) {
        }
    }
    sClosing = 0;
}

MenuGame::~MenuGame() {
    sMenu = 0;
}

void MenuGame::Update() {
    Menu::Update();
}

static int OnSaved(int result);

int OnReturnAsked(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        if (lbl_3_bss_5BC14 == 0) {
            fn_3_72D60(menu->mStack, user, OnSaved);
        } else {
            GameModeQuit(CurrentGameMode());
        }
        return 1;
    case 2:
        return 3;
    }
    return 1;
}

static int OnSaved(int result) {
    if (!result) {
        GameModeQuit(CurrentGameMode());
    }
    return 3;
}
