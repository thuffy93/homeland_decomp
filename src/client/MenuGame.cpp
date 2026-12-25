// The game menu (client): a ring of the config menu, the message log and
// going home (or retreating), which asks first and saves when it can.
// Also emits MenuRing's inline destructor. Placeholder names.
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
void OpenOnlineConfigMenu(MenuStack* stack, void* user, int (*done)(int result)); // saves
void OpenConfigMenu(MenuStack* stack); // the config menu (MenuConfig.cpp)
bool CanGoHome();                   // whether the player may go home (AmiRingSingleCS.cpp)
int AskGoHome(void* player, Menu* menu, u8 retreat); // goes home (AmiRingSingleCS.cpp)
void ShowSystemMessage(void* log, const char* text, int a); // adds a line to the message log (main.dol)
void PlaceRingCaption(void* frame);
extern int gNotFirstPlay;
extern int gScene;
extern int gLobbyTimerState; // saving is off
extern void* gSystemMessageFrame;  // the message log (main.dol)
extern const char* gMsgNoHistory; // the texts (main.dol)
extern const char* gMsgMenuLogOut;
extern const char* gMsgMenuHistory;
extern const char* gMsgMenuSettings;
extern const char* gMsgAskReturnToRoom[]; // the return question
extern const char* const gMsgRetreatLabel; // "retreat"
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
    virtual const char* GetLabel(void* user) const { return gMsgMenuSettings; }
    virtual int Run(void* user, Menu* menu) const {
        OpenConfigMenu(menu->mStack);
        return 0;
    }
};

class MIRingGameLog : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) const { return gMsgMenuHistory; }
    virtual int Run(void* user, Menu* menu) const {
        int n = gSysMsgSheet.mHead;
        if (n == 0) {
            ShowSystemMessage(gSystemMessageFrame, gMsgNoHistory, 0);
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
        bool enabled;
        if (mRetreat) {
            enabled = IsEnabled(user);
        } else {
            mRetreat = 1;
            enabled = IsEnabled(user);
            mRetreat = 0;
        }
        if (enabled) {
            PlayerPad pad = *(PlayerPad*)((u8*)StackOf(user) + 0x7C);
            u8 pressed = IsPadUsable(&pad) ? (gPads[pad.mPort].mButtons >> 6) & 1 : 0;
            if (pressed) {
                PlaySystemSound(4);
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
    virtual const char* GetLabel(void* user) const { return mRetreat ? gMsgRetreatLabel : gMsgMenuLogOut; }
    virtual bool IsEnabled(void* user) {
        if (mRetreat) {
            return 1;
        }
        return 1;
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mRetreat) {
            return AskGoHome(user, menu, 0);
        } else {
            MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), OnReturnAsked, 1, 0,
                                                 Point(0, 0), gMsgAskReturnToRoom[0]);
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

extern "C" MenuGame* OpenGameMenu() {
    if (sMenu) {
        return 0;
    }
    sClosing = 0;
    if (gNotFirstPlay && gScene != 11) {
        sLayout.mItems[2] = &sReturnHome;
        sLayout.mItems[6] = &sLog;
    }
    sLayout.mItems[0] = &sConfig;
    CCreature* p = gLocalPlayer;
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
        if (gLobbyTimerState == 0) {
            OpenOnlineConfigMenu(menu->mStack, user, OnSaved);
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
