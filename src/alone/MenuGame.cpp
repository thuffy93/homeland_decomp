// The game menu (alone): the ring of the config menu, the message log,
// going home (or retreating), saving and saving before quitting. Saving
// asks first, and is refused while a fellow is in danger or a creature is
// near. Placeholder names. (The client's is src/client/MenuGame.cpp.)
#include "types.h"
#include "game/common.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"

class CCreature;
class SCreature;
class CControllablePlayer;
class CMyPlayer;
struct Camera;

u8 HostA0280(); // saving is possible (Host0A00F8.cpp)
extern "C" {
void OpenConfigMenu(MenuStack* stack);                   // the config menu (MenuConfig's alone copy)
bool CanGoHome();                                     // whether the player may go home (AmiRingSingleCS.cpp)
int AskGoHome(void* player, Menu* menu, u8 retreat); // goes home (AmiRingSingleCS.cpp)
u8 IsNoSaveArea(int map);                              // the map forbids saving
void GameModeQuit();
void ShowSystemMessage(void* log, const char* text, int a); // adds a line to the message log (main.dol)
void PlaceRingCaption(void* frame);
void MoveRingCaption(void* frame, int x, int y);          // moves a frame
void CloseAllMenus(MenuStack* stack);
void StoreSystemSave(void (*done)(int result));
extern int gNotFirstPlay;     // 0: the first-play adventure, 1: every other scene
extern int gScene;     // the current scene number
extern void* gSystemMessageFrame;   // the message log
extern const char* gMsgNoHistory; // the texts (main.dol)
extern const char* gMsgMenuSave;
extern const char* gMsgMenuQuit;
extern const char* gMsgMenuHistory;
extern const char* gMsgMenuSettings;
extern const char* gMsgAskSave;
extern const char* gMsgAskSaveTwoPlayers;
extern const char* gMsgAskSaveAndExit;
extern const char* gMsgAskQuitUnsaved;
extern const char* gMsgCannotQuitHere;
extern const char* gMsgAskSaveAndGoHome;
extern const char* gMsgAskSaveAndGoHomeTwoPlayers;
extern const char* gMsgNoSaveNearMonsters;
extern const char* const gMsgRetreatLabel; // "retreat"
}
extern "C" void CurrentGameMode();
extern CCreature* gLocalPlayer;
extern CCreature* gSubPlayer;
extern Camera gCamera;
void OpenChargeSheet(int count, MenuStack* stack, ChargeSheet* sheet);
SCreature* FirstAccountPlayer();
SCreature* FellowOf(SCreature* c);
f32 CreatureDistance(CCreature* a, CCreature* b);
CMyPlayer* ToMyPlayer(CControllablePlayer* p);
void StartSave(void (*done)(int));
void SetModeUpdateType(u8 type);

// A walk over the creatures in an area (ObjectIters00B71C.cpp).
struct CreatureIter {
    CreatureIter(Camera* area);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

// The CCreature virtual asked here (slot 0x6C: in danger).
class DangerCheck {
public:
    u8 unk0[0x54];
    // slots 0x08-0x68 (unused here)
    virtual void S08(); virtual void S0C(); virtual void S10(); virtual void S14(); virtual void S18();
    virtual void S1C(); virtual void S20(); virtual void S24(); virtual void S28(); virtual void S2C();
    virtual void S30(); virtual void S34(); virtual void S38(); virtual void S3C(); virtual void S40();
    virtual void S44(); virtual void S48(); virtual void S4C(); virtual void S50(); virtual void S54();
    virtual void S58(); virtual void S5C(); virtual void S60(); virtual void S64(); virtual void S68();
    virtual u8 V6C();
};

// A player's menu stack (CControllablePlayer+0x6E8).
// A menu's stack, read through a call: the questions then load it before
// building their points.
static inline MenuStack* MenuStackOf(Menu* menu) { return menu->mStack; }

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

class MenuGame : public MenuRing {
public:
    MenuGame(const MenuPoint& center, void* user, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
             const MenuPoint& offset, const char* caption);
    virtual ~MenuGame();
    virtual void Update();
};

extern "C" {
u8 IsSafeToSave(u8 report);
bool CanSaveHere(CControllablePlayer* p);
int OnSaveGameAnswer(void* user, int choice, MenuRingYesNo* menu);
void SaveFromGameMenu(Menu* menu, void (*done)(int result));
void CloseGameMenuAfterSave(int result);
int OnSaveBeforeQuitAnswer(void* user, int choice, MenuRingYesNo* menu);
void AskQuitAfterSave(int result);
void AskQuitGame(Menu* menu);
int OnQuitGameAnswer(void* user, int choice, MenuRingYesNo* menu);
int OnSaveAndQuitAnswer(void* user, int choice, MenuRingYesNo* menu);
void SaveAndQuitGame(Menu* menu);
void QuitGameAfterSave(int result);
}

// Whether a second player is on (the asking window moves up).
static inline u8 TwoPlayers() {
    u8 two = 0;
    if (!gNotFirstPlay && gSubPlayer) {
        two = 1;
    }
    return two;
}

// Whether saving is safe now (and allowed here).
static inline u8 SaveOk(u8 report) {
    bool ok = 0;
    if (IsSafeToSave(report) && CanSaveHere(0)) {
        ok = 1;
    }
    return ok;
}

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

// Retreating (going home at once) or the item's own action; X switches.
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

class MIRingGameReturnHome : public MIRingGameRetreat {
public:
    virtual const char* GetLabel(void* user) const { return mRetreat ? gMsgRetreatLabel : gMsgMenuQuit; }
    virtual bool IsEnabled(void* user) {
        if (mRetreat) {
            return 1;
        }
        return CanSaveHere((CControllablePlayer*)user);
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mRetreat) {
            return AskGoHome(user, menu, 0);
        }
        if (!SaveOk(1)) {
            ShowSystemMessage(gSystemMessageFrame, gMsgCannotQuitHere, 0);
            return 3;
        }
        u8 two = TwoPlayers();
        MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), OnSaveAndQuitAnswer, 1, 0, Point(0, 0),
                                             two ? gMsgAskSaveAndGoHomeTwoPlayers : gMsgAskSaveAndGoHome);
        PlaceRingCaption(m->mFrame);
        if (two) {
            MoveRingCaption(m->mFrame, 0, -0x14);
        }
        return 0;
    }
};

class MIRingGameSaveAndExit : public MIRingGameRetreat {
public:
    virtual const char* GetLabel(void* user) const { return mRetreat ? gMsgRetreatLabel : gMsgMenuQuit; }
    virtual bool IsEnabled(void* user) {
        if (mRetreat) {
            return 1;
        }
        return CanSaveHere((CControllablePlayer*)user);
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mRetreat) {
            return AskGoHome(user, menu, 0);
        }
        if (SaveOk(1)) {
            AskQuitGame(menu);
            return 0;
        }
        u8 two = TwoPlayers();
        MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), OnSaveBeforeQuitAnswer, 1, 1, Point(0, 0),
                                             two ? gMsgAskSaveTwoPlayers : gMsgAskSave);
        PlaceRingCaption(m->mFrame);
        if (two) {
            MoveRingCaption(m->mFrame, 0, -0x14);
        }
        return 0;
    }
};

class MIRingGameSave : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) const { return gMsgMenuSave; }
    virtual bool IsEnabled(void* user) { return CanSaveHere((CControllablePlayer*)user); }
    virtual int Run(void* user, Menu* menu) const {
        if (SaveOk(1)) {
            u8 two = TwoPlayers();
            MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), OnSaveGameAnswer, 1, 1, Point(0, 0),
                                                 two ? gMsgAskSaveTwoPlayers : gMsgAskSave);
            PlaceRingCaption(m->mFrame);
            if (two) {
                MoveRingCaption(m->mFrame, 0, -0x14);
            }
            return 0;
        }
        return 1;
    }
};

static MIRingGameSave sSave;
static MIRingGameSaveAndExit sSaveAndExit;
static MIRingGameReturnHome sReturnHome;
static MIRingGameLog sLog;
static MIRingGameConfig sConfig;
static MenuGame* sMenu;
static u8 sQuit;

static MenuLayout sLayout = {{0, 0, 0, 0, 0, 0, 0, 0}, 0, 136.0f};
static char sNone[4] = "";

extern "C" MenuGame* OpenGameMenu() {
    if (sMenu) {
        return 0;
    }
    sQuit = 0;
    int dir;
    if (!gNotFirstPlay) {
        sLayout.mItems[2] = &sReturnHome;
        dir = 6;
        sLayout.mItems[6] = &sSave;
    } else {
        if (gScene == 11) {
            sLayout.mItems[2] = &sSaveAndExit;
            sLayout.mItems[6] = &sSave;
        } else {
            sLayout.mItems[2] = &sReturnHome;
            sLayout.mItems[6] = &sLog;
        }
        dir = 6;
    }
    sLayout.mItems[0] = &sConfig;
    sSaveAndExit.mRetreat = 0;
    sReturnHome.mRetreat = 0;
    CCreature* p = gLocalPlayer;
    sMenu = new MenuGame(Point(0x140, 0xF0), p, StackOf(p), &sLayout, dir, 1, Point(0, 0), sNone);
    return sMenu;
}

MenuGame::MenuGame(const MenuPoint& center, void* user, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
                   const MenuPoint& offset, const char* caption)
    : MenuRing(center, user, stack, layout, dir, flag, offset, caption) {
    if (sMenu) {
        while (true) {
        }
    }
    sQuit = 0;
    SetModeUpdateType(3);
    if (gSubPlayer) {
        CloseAllMenus(StackOf(gSubPlayer));
    }
}

MenuGame::~MenuGame() {
    if (!sQuit) {
        SetModeUpdateType(0);
    } else {
        SetModeUpdateType(6);
    }
    sMenu = 0;
}

void MenuGame::Update() {
    Menu::Update();
}

extern "C" {
// Whether saving is safe: no fellow in danger, no creature near.
u8 IsSafeToSave(u8 report) {
    u8 ok = 1;
    const char* why = 0;
    SCreature* me = FirstAccountPlayer();
    CreatureIter it = CreatureIter(*(Camera**)((u8*)FirstAccountPlayer() + 0x110));
    while (it.mCur < it.mEnd) {
        CCreature* c = *it.mCur;
        DangerCheck* fellow = (DangerCheck*)FellowOf((SCreature*)c);
        if (fellow && *(void**)((u8*)fellow + 0x500) && fellow->V6C()) {
            ok = 0;
            why = gMsgNoSaveNearMonsters;
        }
        if (*(u16*)((u8*)c + 4) & 0x20) {
            if (CreatureDistance((CCreature*)me, c) < 40.0f) {
                ok = 0;
                why = gMsgNoSaveNearMonsters;
            }
        }
        it.Next();
    }
    if (report && why) {
        ShowSystemMessage(gSystemMessageFrame, why, 0);
    }
    return ok;
}

// Whether saving is allowed here.
bool CanSaveHere(CControllablePlayer* p) {
    if (p && ((u8*)ToMyPlayer(p))[0x5A] == 4) {
        return 0;
    }
    if (!HostA0280() || IsNoSaveArea(*(int*)((u8*)&gCamera + 0xC0))) {
        return 0;
    }
    return 1;
}

int OnSaveGameAnswer(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        SaveFromGameMenu(sMenu, CloseGameMenuAfterSave);
        return 1;
    case 2:
        return 1;
    }
    return 1;
}

void SaveFromGameMenu(Menu* menu, void (*done)(int result)) {
    if (gScene == 11) {
        StoreSystemSave(done);
    } else {
        StartSave(done);
    }
}

void CloseGameMenuAfterSave(int result) {
    sMenu->Close();
}

int OnSaveBeforeQuitAnswer(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        if (SaveOk(1)) {
            SaveFromGameMenu(sMenu, AskQuitAfterSave);
            return 0;
        }
        AskQuitGame(sMenu);
        return 0;
    case 2:
        AskQuitGame(sMenu);
        return 0;
    }
    return 1;
}

void AskQuitAfterSave(int result) {
    AskQuitGame(sMenu);
}

// Asks whether to quit.
void AskQuitGame(Menu* menu) {
    const char* text = SaveOk(0) ? gMsgAskSaveAndExit : gMsgAskQuitUnsaved;
    MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), 0, MenuStackOf(menu), OnQuitGameAnswer, 1, 0, Point(0, 0), text);
    PlaceRingCaption(m->mFrame);
}

int OnQuitGameAnswer(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        sQuit = 1;
        CurrentGameMode();
        GameModeQuit();
        return 3;
    case 2:
        return 3;
    }
    return 1;
}

int OnSaveAndQuitAnswer(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        SaveAndQuitGame(sMenu);
        return 1;
    case 2:
        return 3;
    }
    return 1;
}

void SaveAndQuitGame(Menu* menu) {
    StartSave(QuitGameAfterSave);
}

void QuitGameAfterSave(int result) {
    if (!result) {
        sQuit = 1;
        CurrentGameMode();
        GameModeQuit();
    }
    sMenu->Close();
}
}
