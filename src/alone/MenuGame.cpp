// The game menu (alone): the ring of the config menu, the message log,
// going home (or retreating), saving and saving before quitting. Saving
// asks first, and is refused while a fellow is in danger or a creature is
// near. Placeholder names. (The client's is src/client/MenuGame.cpp.)
// NONMATCHING: three Run methods and AskQuitGame are register misses.
// - MIRingGameSave/SaveAndExit/ReturnHome::Run: the original keeps the
//   operator new result in m's register (mr. r28,r3; the caption ternary then
//   uses r3; mr r3,r28 before the ctor). Ours coalesces it with r3 (cmplwi,
//   then the caption's lis takes r4). Tried: m declared first or assigned
//   apart, m as Menu*/MenuRing*, caption in a local or an inline, !two, two as
//   int/bool, menu->mStack or a named stack, named Points, a cast callback;
//   rsearch and tricks.py (with Run moved out of the class) found nothing.
// - AskQuitGame: menu and the ok/caption value swap r30/r31 (the original
//   colours ok first). Tried: if/else, a named ok, open-coded SaveOk, a
//   named stack, menu->mStack; rsearch 400 tries.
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

extern "C" {
void fn_2_1BF14(MenuStack* stack);                   // the config menu (unk_072470's alone copy)
u8 CanGoHome();                                     // whether the player may go home (AmiRingSingleCS.cpp)
int fn_2_54894(void* player, Menu* menu, u8 retreat); // goes home (AmiRingSingleCS.cpp)
u8 fn_2_A0280();                                     // saving is possible
u8 fn_2_74B84(int map);                              // the map forbids saving
void GameModeQuit();
void fn_8000C728(void* log, const char* text, int a); // adds a line to the message log (main.dol)
void PlaceRingCaption(void* frame);
void MoveRingCaption(void* frame, int x, int y);          // moves a frame
void CloseAllMenus(MenuStack* stack);
void fn_80006350(void (*done)(int result));
extern int lbl_804D6DA4;     // online
extern int lbl_804D6D48;     // the mode
extern void* lbl_804D6FB8;   // the message log
extern const char* lbl_804D96A4; // the texts (main.dol)
extern const char* lbl_804D96AC;
extern const char* lbl_804D96B0;
extern const char* lbl_804D96C0;
extern const char* lbl_804D96C4;
extern const char* lbl_804D96CC;
extern const char* lbl_804D96D0;
extern const char* lbl_804D96D4;
extern const char* lbl_804D96D8;
extern const char* lbl_804D96DC;
extern const char* lbl_804D96E0;
extern const char* lbl_804D96E4;
extern const char* lbl_804D96EC;
extern const char* const lbl_2_rodata_3A958; // "retreat"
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
u8 CanSaveHere(CControllablePlayer* p);
int fn_2_80D98(void* user, int choice, MenuRingYesNo* menu);
void fn_2_80DF8(Menu* menu, void (*done)(int result));
void fn_2_80E38(int result);
int fn_2_80E64(void* user, int choice, MenuRingYesNo* menu);
void fn_2_80F24(int result);
void AskQuitGame(Menu* menu);
int fn_2_81024(void* user, int choice, MenuRingYesNo* menu);
int fn_2_81080(void* user, int choice, MenuRingYesNo* menu);
void fn_2_810D8(Menu* menu);
void fn_2_81100(int result);
}

// Whether a second player is on (the asking window moves up).
static inline u8 TwoPlayers() {
    u8 two = 0;
    if (!lbl_804D6DA4 && gSubPlayer) {
        two = 1;
    }
    return two;
}

// Whether saving is safe now (and allowed here).
static inline u8 SaveOk(u8 report) {
    u8 ok = 0;
    if (IsSafeToSave(report) && CanSaveHere(0)) {
        ok = 1;
    }
    return ok;
}

class MIRingGameConfig : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) { return lbl_804D96C4; }
    virtual int Run(void* user, Menu* menu) const {
        fn_2_1BF14(menu->mStack);
        return 0;
    }
};

class MIRingGameLog : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) { return lbl_804D96C0; }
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

// Retreating (going home at once) or the item's own action; X switches.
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

class MIRingGameReturnHome : public MIRingGameRetreat {
public:
    virtual const char* GetLabel(void* user) { return mRetreat ? lbl_2_rodata_3A958 : lbl_804D96B0; }
    virtual int IsEnabled(void* user) {
        if (mRetreat) {
            return 1;
        }
        return ((int (*)(CControllablePlayer*))CanSaveHere)((CControllablePlayer*)user); // (read as an int)
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mRetreat) {
            return fn_2_54894(user, menu, 0);
        }
        if (!SaveOk(1)) {
            fn_8000C728(lbl_804D6FB8, lbl_804D96DC, 0);
            return 3;
        }
        u8 two = TwoPlayers();
        MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), fn_2_81080, 1, 0, Point(0, 0),
                                             two ? lbl_804D96E4 : lbl_804D96E0);
        PlaceRingCaption(m->mFrame);
        if (two) {
            MoveRingCaption(m->mFrame, 0, -0x14);
        }
        return 0;
    }
};

class MIRingGameSaveAndExit : public MIRingGameRetreat {
public:
    virtual const char* GetLabel(void* user) { return mRetreat ? lbl_2_rodata_3A958 : lbl_804D96B0; }
    virtual int IsEnabled(void* user) {
        if (mRetreat) {
            return 1;
        }
        return ((int (*)(CControllablePlayer*))CanSaveHere)((CControllablePlayer*)user); // (read as an int)
    }
    virtual int Run(void* user, Menu* menu) const {
        if (mRetreat) {
            return fn_2_54894(user, menu, 0);
        }
        if (SaveOk(1)) {
            AskQuitGame(menu);
            return 0;
        }
        u8 two = TwoPlayers();
        MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), fn_2_80E64, 1, 1, Point(0, 0),
                                             two ? lbl_804D96D0 : lbl_804D96CC);
        PlaceRingCaption(m->mFrame);
        if (two) {
            MoveRingCaption(m->mFrame, 0, -0x14);
        }
        return 0;
    }
};

class MIRingGameSave : public MenuItemRing {
public:
    virtual const char* GetLabel(void* user) { return lbl_804D96AC; }
    virtual int IsEnabled(void* user) { return ((int (*)(CControllablePlayer*))CanSaveHere)((CControllablePlayer*)user); }
    virtual int Run(void* user, Menu* menu) const {
        if (SaveOk(1)) {
            u8 two = TwoPlayers();
            MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), user, MenuStackOf(menu), fn_2_80D98, 1, 1, Point(0, 0),
                                                 two ? lbl_804D96D0 : lbl_804D96CC);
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

extern "C" MenuGame* fn_2_808EC() {
    if (sMenu) {
        return 0;
    }
    sQuit = 0;
    int dir;
    if (!lbl_804D6DA4) {
        sLayout.mItems[2] = &sReturnHome;
        dir = 6;
        sLayout.mItems[6] = &sSave;
    } else {
        if (lbl_804D6D48 == 11) {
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

// Whether saving is safe: no fellow in danger, no creature near.
extern "C" u8 IsSafeToSave(u8 report) {
    u8 ok = 1;
    const char* why = 0;
    SCreature* me = FirstAccountPlayer();
    CreatureIter it = CreatureIter(*(Camera**)((u8*)FirstAccountPlayer() + 0x110));
    while (it.mCur < it.mEnd) {
        CCreature* c = *it.mCur;
        DangerCheck* fellow = (DangerCheck*)FellowOf((SCreature*)c);
        if (fellow && *(void**)((u8*)fellow + 0x500) && fellow->V6C()) {
            ok = 0;
            why = lbl_804D96EC;
        }
        if (*(u16*)((u8*)c + 4) & 0x20) {
            if (CreatureDistance((CCreature*)me, c) < 40.0f) {
                ok = 0;
                why = lbl_804D96EC;
            }
        }
        it.Next();
    }
    if (report && why) {
        fn_8000C728(lbl_804D6FB8, why, 0);
    }
    return ok;
}

// Whether saving is allowed here.
extern "C" u8 CanSaveHere(CControllablePlayer* p) {
    if (p && ((u8*)ToMyPlayer(p))[0x5A] == 4) {
        return 0;
    }
    if (!fn_2_A0280() || fn_2_74B84(*(int*)((u8*)&gCamera + 0xC0))) {
        return 0;
    }
    return 1;
}

extern "C" int fn_2_80D98(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        fn_2_80DF8(sMenu, fn_2_80E38);
        return 1;
    case 2:
        return 1;
    }
    return 1;
}

extern "C" void fn_2_80DF8(Menu* menu, void (*done)(int result)) {
    if (lbl_804D6D48 == 11) {
        fn_80006350(done);
    } else {
        StartSave(done);
    }
}

extern "C" void fn_2_80E38(int result) {
    sMenu->Close();
}

extern "C" int fn_2_80E64(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        if (SaveOk(1)) {
            fn_2_80DF8(sMenu, fn_2_80F24);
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

extern "C" void fn_2_80F24(int result) {
    AskQuitGame(sMenu);
}

// Asks whether to quit.
extern "C" void AskQuitGame(Menu* menu) {
    const char* text = SaveOk(0) ? lbl_804D96D4 : lbl_804D96D8;
    MenuRingYesNo* m = new MenuRingYesNo(Point(0x140, 0xF0), 0, MenuStackOf(menu), fn_2_81024, 1, 0, Point(0, 0), text);
    PlaceRingCaption(m->mFrame);
}

extern "C" int fn_2_81024(void* user, int choice, MenuRingYesNo* menu) {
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

extern "C" int fn_2_81080(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        fn_2_810D8(sMenu);
        return 1;
    case 2:
        return 3;
    }
    return 1;
}

extern "C" void fn_2_810D8(Menu* menu) {
    StartSave(fn_2_81100);
}

extern "C" void fn_2_81100(int result) {
    if (!result) {
        sQuit = 1;
        CurrentGameMode();
        GameModeQuit();
    }
    sMenu->Close();
}
