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

// The world comment being edited (three separate globals: the original
// addresses them from the .bss base).
extern FrameText* gCommentInput;
extern FrameText* gCommentTitle;
extern WorldComment gCommentRecord;

class MenuGodGame : public MenuRing {
public:
    MenuGodGame(const MenuPoint& center, MenuStack* stack, MenuLayout* layout, int dir, u8 flag,
                const MenuPoint& offset, const char* caption);
    virtual ~MenuGodGame();
    virtual void Update();

    /* 0x10 */ Frame* mPanel;
    /* 0x14 */ SCreature* mKick; // the player asked about
};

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
