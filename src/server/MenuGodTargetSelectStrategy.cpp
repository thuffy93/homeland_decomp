// Picking a miracle's target on the god's detail screen (server): an empty
// menu over the screen, which keeps scrolling; confirm casts the miracle
// and cancel gives it up (moving the god menu back to the cursor). The
// creature balloons are hidden meanwhile. Names are placeholders.
// The frame's zero size is built inside the MenuFrame constructor (so it
// sits below the position on the stack), and the state is read once.
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/RelMenu.h"
#include "game/main/Pad.h"

// Picking a miracle's target on the detail screen.
class MenuGodTargetSelect;
class MenuGodTargetSelectStrategy : public MenuStrategy {
public:
    MenuGodTargetSelectStrategy(MenuGodTargetSelect* menu);
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    /* 0x08 */ MenuGodTargetSelect* mMenu;
};

class MenuGodTargetSelect : public Menu {
public:
    MenuGodTargetSelect(MenuStack* stack, const char* text);
    virtual ~MenuGodTargetSelect();

    /* 0x10 */ MenuGodTargetSelectStrategy mStrategy;
};

#define HANG() while (true) {}

extern s8 sShowBalloons; // GodPanelManager
extern "C" {
void HideStackMenus(MenuStack* stack);
void ShowStackMenus(MenuStack* stack);
void SetPadMode(int a, PlayerPad* pad);
Menu* MenuAtOffset(MenuStack* stack, Menu* menu, s16 offset); // a menu below this one on the stack
}
// The god menu (main.dol's MenuRing; only this here).
class MenuRing : public Menu {
public:
    void SetCenter(const MenuPoint& center);
};
MenuPoint RingCenter(GodState* s); // MenuRing.cpp
void CancelMiracle(Menu* menu);  // GodMiracles
int ConfirmMiracle(Menu* menu);

MenuGodTargetSelect::MenuGodTargetSelect(MenuStack* stack, const char* text) : Menu(stack), mStrategy(this) {
    MenuFrame* frame = new MenuFrame(MenuPoint(0, 0), this, &mStrategy, 0x14, 0);
    mFrame = frame;
    Show();
    HideStackMenus(mStack);
    if (((GodState*)gActingList.mHandler.mState)->GetId() != 3) {
        HANG();
    }
    GodStateDetailView* view = (GodStateDetailView*)gActingList.mHandler.mState;
    view->mFollowing = 1;
    view->ShowHint(text);
    sShowBalloons = 0;
}

MenuGodTargetSelect::~MenuGodTargetSelect() {
    sShowBalloons = 1;
    ShowStackMenus(mStack);
    GodStateHandler* h = &gActingList.mHandler;
    if (h != 0 && h->mState != 0 && ((GodState*)h->mState)->GetId() == 3) {
        ((GodStateDetailView*)gActingList.mHandler.mState)->mFollowing = 0;
        ((GodState*)gActingList.mHandler.mState)->HideHint();
    }
}

MenuGodTargetSelectStrategy::MenuGodTargetSelectStrategy(MenuGodTargetSelect* menu) {
    mMenu = menu;
}

int MenuGodTargetSelectStrategy::Input(int sel, PlayerPad* pad) {
    if (((GodState*)gActingList.mHandler.mState)->GetId() != 3) {
        return 0;
    }
    ((GodStateDetailView*)gActingList.mHandler.mState)->Scroll(&gActingList, pad);
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        MenuRing* ring = (MenuRing*)MenuAtOffset(mMenu->mStack, mMenu, -2);
        if (ring != 0 && gActingList.mHandler.mState != 0) {
            ring->SetCenter(RingCenter((GodState*)gActingList.mHandler.mState));
        }
        CancelMiracle(mMenu);
        return 1;
    }
    if (PadConfirmHeld(pad)) {
        return ConfirmMiracle(mMenu);
    }
    SetPadMode(0, pad);
    return 0;
}

void MenuGodTargetSelectStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {}
