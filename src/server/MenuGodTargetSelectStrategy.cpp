// Picking a miracle's target on the god's detail screen (server): an empty
// menu over the screen, which keeps scrolling; confirm casts the miracle
// and cancel gives it up (moving the god menu back to the cursor). The
// creature balloons are hidden meanwhile. Names are placeholders.
// NONMATCHING: the constructor (88%): the frame's two zero points are laid
// out on the stack in the other order.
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

extern s8 sShowBalloons; // unk_097D98
extern "C" {
void fn_80015CE0(MenuStack* stack);
void fn_80015D04(MenuStack* stack);
void fn_80021EEC(int a, PlayerPad* pad);
void fn_4_99910(GodState* s, const char* text); // shows the hint (MenuRing)
void fn_4_99990(GodState* s);                   // hides it
void fn_4_999C0(MenuPoint* out, GodState* s);   // the god menu's place (MenuRing)
Menu* fn_80015AAC(MenuStack* stack, Menu* menu, s16 offset); // a menu below this one on the stack
}
// The god menu (main.dol's MenuRing; only this here).
class MenuRing : public Menu {
public:
    void SetCenter(const MenuPoint& center);
};
void CancelMiracle(Menu* menu);  // unk_09E528
int ConfirmMiracle(Menu* menu);

MenuGodTargetSelect::MenuGodTargetSelect(MenuStack* stack, const char* text) : Menu(stack), mStrategy(this) {
    MenuFrame* frame = new MenuFrame(MenuPoint(0, 0), MenuPoint(0, 0), this, &mStrategy, 0x14, 0);
    mFrame = frame;
    Show();
    fn_80015CE0(mStack);
    if (((GodState*)gActingList.mState)->GetId() != 3) {
        HANG();
    }
    ((GodStateDetailView*)gActingList.mState)->mFollowing = 1;
    fn_4_99910((GodState*)gActingList.mState, text);
    sShowBalloons = 0;
}

MenuGodTargetSelect::~MenuGodTargetSelect() {
    sShowBalloons = 1;
    fn_80015D04(mStack);
    GodStateHandler* h = &gActingList;
    if (h != 0 && h->mState != 0 && ((GodState*)h->mState)->GetId() == 3) {
        ((GodStateDetailView*)gActingList.mState)->mFollowing = 0;
        fn_4_99990((GodState*)gActingList.mState);
    }
}

MenuGodTargetSelectStrategy::MenuGodTargetSelectStrategy(MenuGodTargetSelect* menu) {
    mMenu = menu;
}

int MenuGodTargetSelectStrategy::Input(int sel, PlayerPad* pad) {
    if (((GodState*)gActingList.mState)->GetId() != 3) {
        return 0;
    }
    ((GodStateDetailView*)gActingList.mState)->Scroll((GodSystem*)&gActingList, pad);
    if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        MenuRing* ring = (MenuRing*)fn_80015AAC(mMenu->mStack, mMenu, -2);
        if (ring != 0 && gActingList.mState != 0) {
            MenuPoint center;
            fn_4_999C0(&center, (GodState*)gActingList.mState);
            ring->SetCenter(center);
        }
        CancelMiracle(mMenu);
        return 1;
    }
    if (PadConfirmHeld(pad)) {
        return ConfirmMiracle(mMenu);
    }
    fn_80021EEC(0, pad);
    return 0;
}

void MenuGodTargetSelectStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {}
