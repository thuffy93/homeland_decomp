// The target picker menu (client and alone): runs the technique targeting
// (TechniqueTargeting.cpp) in the player's data and calls back with the creature
// chosen. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuTargetSelect_Strategy.h"
#endif
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/StateCCP.h"
#include "game/main/Pad.h"
#include "game/common.h"

// The technique targeting at PlayerData+0x820 (TechniqueTargeting.cpp).
struct TechniqueTargeting {
    /* 0x0000 */ u8 unk0[0xA800];
    /* 0xA800 */ CCreature* mTarget;
};

extern "C" {
void StartTechniqueTargeting(TechniqueTargeting* t, CCreature* actor, const int* technique); // starts it
void EndTechniqueTargeting(TechniqueTargeting* t);                                       // ends it
int UpdateTechniqueTargeting(TechniqueTargeting* t, PlayerPad* pad); // a frame: 0 chosen, 1 cancelled
void UnlockPadDirections(PlayerPad* pad);
void HideStackMenus(MenuStack* stack);
void ShowStackMenus(MenuStack* stack);
}

class MenuTargetSelect;

// What the picker calls back. Placeholder names.
struct TargetSelectDesc {
    int (*mOnOk)(void* user, MenuTargetSelect* menu, CCreature* target);
    int (*mOnCancel)(void* user, MenuTargetSelect* menu);
};

class MenuTargetSelect : public Menu {
public:
    class Strategy : public MenuStrategy {
    public:
        Strategy(void* user, const TargetSelectDesc* desc, const int* technique, CControllablePlayer* player,
                 MenuTargetSelect* menu);
        ~Strategy();
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {}

        TechniqueTargeting* Targeting() { return (TechniqueTargeting*)((u8*)mPlayer->GetData() + 0x820); }

        /* 0x08 */ CControllablePlayer* mPlayer;
        /* 0x0C */ MenuTargetSelect* mMenu;
        /* 0x10 */ int (*mOnOk)(void* user, MenuTargetSelect* menu, CCreature* target);
        /* 0x14 */ int (*mOnCancel)(void* user, MenuTargetSelect* menu);
        /* 0x18 */ void* mUser;
    };

    MenuTargetSelect(void* user, MenuStack* stack, const TargetSelectDesc* desc, const int* technique,
                     CControllablePlayer* player);
    virtual ~MenuTargetSelect();

    /* 0x10 */ Strategy mStrategy;
};

MenuTargetSelect::Strategy::Strategy(void* user, const TargetSelectDesc* desc, const int* technique,
                                     CControllablePlayer* player, MenuTargetSelect* menu) {
    mUser = user;
    mPlayer = player;
    mOnOk = desc->mOnOk;
    mOnCancel = desc->mOnCancel;
    mMenu = menu;
    u8* data = (u8*)mPlayer->GetData();
    StartTechniqueTargeting((TechniqueTargeting*)(data + 0x820), mPlayer, technique);
}

MenuTargetSelect::Strategy::~Strategy() {
    EndTechniqueTargeting(Targeting());
}

int MenuTargetSelect::Strategy::Input(int sel, PlayerPad* pad) {
    TechniqueTargeting* t = Targeting();
    UnlockPadDirections(pad);
    switch (UpdateTechniqueTargeting(t, pad)) {
    case 0:
        if (mOnOk && mOnOk(mUser, mMenu, t->mTarget)) {
            PlaySystemSound(0x10);
            return 3;
        }
        break;
    case 1: {
        int result = 1;
        if (mOnCancel && !(result = mOnCancel(mUser, mMenu))) {
            break;
        }
        PlaySystemSound(3);
        return result;
    }
    }
    return 0;
}

MenuTargetSelect::MenuTargetSelect(void* user, MenuStack* stack, const TargetSelectDesc* desc, const int* technique,
                                   CControllablePlayer* player)
    : Menu(stack), mStrategy(user, desc, technique, player, this) {
    mFrame = new MenuFrame(MenuPoint(0, 0), this, &mStrategy, 0x14, 0);
    Show();
    HideStackMenus(mStack);
}

MenuTargetSelect::~MenuTargetSelect() {
    ShowStackMenus(mStack);
}
