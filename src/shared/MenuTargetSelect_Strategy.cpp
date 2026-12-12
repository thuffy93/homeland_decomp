// The target picker menu (client and alone): runs the technique targeting
// (unk_055370.cpp) in the player's data and calls back with the creature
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

// The technique targeting at PlayerData+0x820 (unk_055370.cpp).
struct TechniqueTargeting {
    /* 0x0000 */ u8 unk0[0xA800];
    /* 0xA800 */ CCreature* mTarget;
};

extern "C" {
void fn_3_553C4(TechniqueTargeting* t, CCreature* actor, const int* technique); // starts it
void fn_3_55784(TechniqueTargeting* t);                                       // ends it
int fn_3_5599C(TechniqueTargeting* t, PlayerPad* pad); // a frame: 0 chosen, 1 cancelled
void fn_8002200C(PlayerPad* pad);
void fn_80015CE0(MenuStack* stack);
void fn_80015D04(MenuStack* stack);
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
    fn_3_553C4((TechniqueTargeting*)(data + 0x820), mPlayer, technique);
}

MenuTargetSelect::Strategy::~Strategy() {
    fn_3_55784(Targeting());
}

int MenuTargetSelect::Strategy::Input(int sel, PlayerPad* pad) {
    TechniqueTargeting* t = Targeting();
    fn_8002200C(pad);
    switch (fn_3_5599C(t, pad)) {
    case 0:
        if (mOnOk && mOnOk(mUser, mMenu, t->mTarget)) {
            fn_80029D18(0x10);
            return 3;
        }
        break;
    case 1: {
        int result = 1;
        if (mOnCancel && !(result = mOnCancel(mUser, mMenu))) {
            break;
        }
        fn_80029D18(3);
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
    fn_80015CE0(mStack);
}

MenuTargetSelect::~MenuTargetSelect() {
    fn_80015D04(mStack);
}
