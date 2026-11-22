#ifndef GAME_GODGAMEMENU_H
#define GAME_GODGAMEMENU_H
// The god's game menu (server MenuGodGame.cpp) and its items
// (MIRingGameComment.cpp). Placeholder names. Include game/main/Menu.h first.
#include "types.h"

class SCreature;
class FrameText;

// The world's record as the creation menu keeps it (main.dol 0x8017C690;
// SSocketMS.h's MsWorldRecord, here with a constructor: the original copies
// it member by member).
struct WorldComment {
    WorldComment() {}

    /* 0x00 */ s16 mLocation;
    /* 0x02 */ char mPassword[0x11];
    /* 0x13 */ char mComment[0x65];
    /* 0x78 */ int mStartDelay;
    /* 0x7C */ u8 mRepeat;
};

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
    /* 0x08 */ WorldComment mComment;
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

extern GodCommentEdit gGodCommentEdit;
extern MenuGodGame* gGodGameMenu;

MenuGodGame* OpenGodGameMenu(int mode);
int OnSave(void* user, int choice, MenuRingYesNo* menu);
int OnExit(void* user, int choice, MenuRingYesNo* menu);
int OnRestart(void* user, int choice, MenuRingYesNo* menu);
int OnStart(void* user, int choice, MenuRingYesNo* menu);
void AskKick(void* user, SCreature* c);

// A menu point built in place.
struct Pt : public MenuPoint {
    Pt(u16 px, u16 py) {
        x = px;
        y = py;
    }
};

#endif
