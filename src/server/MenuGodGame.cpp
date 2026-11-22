// The god's game menu (server): a ring of the game items (the settings, the
// world comment, the log, and starting, ending or saving the game by the
// mode), and the yes/no questions they ask. The items' methods are in
// MIRingGameComment.cpp. Names are placeholders.
// NONMATCHING: AskKick (74%) and __sinit (87%): scheduling and registers;
// .data: ours keeps weak MenuRing/MenuItemRing vtables the original's link
// dropped.
#include "types.h"
static const u8 sFrameHidden[1] = {0x40};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"
#include "game/main/Menu.h"

#define HANG() while (true) {}

extern "C" {
int sprintf(char* buf, const char* format, ...);
void fn_80012418(void* frame);
void* fn_4_A0FB8(void* mem);        // the game menu's panel (a 0x18-byte frame)
u8 fn_4_33750(SCreature* c);        // kicks a player (placeholder)
void fn_4_64E48(int a);
void fn_4_99890(GodState* s, const char* text); // shows a message (MenuRing)
}
extern const char* const lbl_4_rodata_263B4[]; // "Kick %s?"
extern const char* const lbl_4_rodata_263B0[]; // the kick failed
extern int lbl_4_bss_53FAC;

// The game items (MIRingGameComment.cpp).
class MIRingGameComment : public MenuItemRing {
public:
    MIRingGameComment() {}
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};
class MIRingGameKick : public MenuItemRing {
public:
    MIRingGameKick() : mOn(0) {}
    virtual void Update(void* user, Menu* menu);

    /* 0x8 */ s8 mOn;
};
class MIRingGameConfig : public MIRingGameKick {
public:
    MIRingGameConfig() {}
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};
class MIRingGameLog : public MenuItemRing {
public:
    MIRingGameLog() {}
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};
class MIRingGameWorldClearLobbyExit : public MenuItemRing {
public:
    MIRingGameWorldClearLobbyExit() {}
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};
class MIRingGameStart : public MenuItemRing {
public:
    MIRingGameStart() {}
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};
class MIRingGameExit : public MenuItemRing {
public:
    MIRingGameExit() {}
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu);
};
class MIRingGameSave : public MenuItemRing {
public:
    MIRingGameSave() {}
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu);
};

// The world comment being edited (MIRingGameComment.cpp).
struct GodCommentEdit {
    GodCommentEdit() {
        mTitle = 0;
        mInput = 0;
    }

    /* 0x00 */ FrameText* mInput;
    /* 0x04 */ FrameText* mTitle;
    /* 0x08 */ u8 mComment[0x80];
};

class MenuGodGame : public MenuRing {
public:
    MenuGodGame(const MenuPoint& center, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
                const MenuPoint& offset, const char* caption);
    virtual ~MenuGodGame();
    virtual void Update();

    /* 0x10 */ Frame* mPanel;
    /* 0x14 */ SCreature* mKick; // the player asked about
};

// A menu point built in place.
struct Pt : public MenuPoint {
    Pt(u16 px, u16 py) {
        x = px;
        y = py;
    }
};

static MenuLayout sLayout = {{0}, 0, 136.0f};

GodCommentEdit gGodCommentEdit;
MIRingGameSave gGameSave;
MIRingGameExit gGameExit;
MIRingGameStart gGameStart;
MIRingGameWorldClearLobbyExit gGameLobbyExit;
MIRingGameLog gGameLog;
MIRingGameConfig gGameConfig;
MIRingGameComment gGameComment;
MenuGodGame* gGodGameMenu;
static char sKickQuestion[0x100];

MenuGodGame* OpenGodGameMenu(int mode) {
    if (gGodGameMenu != 0) {
        return gGodGameMenu;
    }
    if (mode == 0) {
        HANG();
    }
    for (int i = 0; i < 8; i++) {
        sLayout.mItems[i] = 0;
    }
    sLayout.mItems[4] = &gGameLog;
    switch (mode) {
    case 2:
        sLayout.mItems[2] = &gGameStart;
        break;
    case 1:
        sLayout.mItems[2] = &gGameExit;
        sLayout.mItems[6] = &gGameSave;
        break;
    case 3:
        sLayout.mItems[2] = &gGameLobbyExit;
        break;
    }
    sLayout.mItems[0] = &gGameConfig;
    sLayout.mItems[1] = &gGameComment;
    gGameConfig.mOn = 0;
    fn_80029D18(0x14);
    MenuGodGame* m = new MenuGodGame(Pt(0x140, 0xF0), (MenuStack*)gActingList.m1BC, &sLayout, 4, 1, Pt(0, 0), "");
    gGodGameMenu = m;
    m->mKick = 0;
    return m;
}

MenuGodGame::MenuGodGame(const MenuPoint& center, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
                         const MenuPoint& offset, const char* caption)
    : MenuRing(center, 0, stack, layout, dir, flag, offset, caption) {
    if (gGodGameMenu != 0) {
        HANG();
    }
    void* mem = Frame::operator new(0x18);
    if (mem != 0) {
        mem = fn_4_A0FB8(mem);
    }
    mPanel = (Frame*)mem;
}

MenuGodGame::~MenuGodGame() {
    gGodGameMenu = 0;
    mKick = 0;
    mPanel->mFlags |= sFrameHidden[0];
}

void MenuGodGame::Update() {
    Menu::Update();
}

int OnSave(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        gActingList.SaveNow();
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnExit(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        gActingList.StartShutdown();
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnRestart(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        gActingList.StartRestart();
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnStart(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1:
        if (lbl_4_bss_53FAC == 3) {
            fn_4_64E48(0);
        }
        gGodGameMenu->Close();
        return 1;
    case 2:
        return 1;
    default:
        return 1;
    }
}

int OnKick(void* user, int choice, MenuRingYesNo* menu);

void AskKick(void* user, SCreature* c) {
    sprintf(sKickQuestion, lbl_4_rodata_263B4[0], c->GetName());
    gGodGameMenu->mKick = c;
    MenuRingYesNo* m =
        new MenuRingYesNo(Pt(0x140, 0xF0), user, gGodGameMenu->mStack, OnKick, 1, 0, Pt(0, 0), sKickQuestion);
    fn_80012418(m->mFrame);
}

int OnKick(void* user, int choice, MenuRingYesNo* menu) {
    switch (choice) {
    case 1: {
        SCreature* c = gGodGameMenu->mKick;
        if (c != 0) {
            if (c->mZone != 0 && !c->mFlags48 && ((SAccountPlayer*)c)->m4EC != 0) {
                if (c->mType == 0x8011) {
                    if (!fn_4_33750(c)) {
                        fn_4_99890((GodState*)gActingList.mState, lbl_4_rodata_263B0[0]);
                    }
                } else {
                    fn_4_99890((GodState*)gActingList.mState, lbl_4_rodata_263B0[0]);
                }
            } else {
                fn_4_99890((GodState*)gActingList.mState, lbl_4_rodata_263B0[0]);
            }
        } else {
            fn_4_99890((GodState*)gActingList.mState, lbl_4_rodata_263B0[0]);
        }
        gGodGameMenu->Close();
        return 1;
    }
    case 2:
        return 1;
    default:
        return 1;
    }
}
