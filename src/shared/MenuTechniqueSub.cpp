// The technique list opened from the main menu (alone and client): a
// MenuTechnique in a scrolling frame of five rows.
// NONMATCHING: all functions match, but .data does not: the original emits
// MenuTechnique's type info before MenuTechniqueSub's and has no copy of
// MenuTechnique's vtable, while this source emits MenuTechniqueSub's name
// first and a weak MenuTechnique vtable (the inlined base destructor needs it).
// (The weak vtable itself is dropped at link. Defining the destructor before
// the constructor gives the original .data order but swaps their .text; the
// original also has GetStrategy2/GetStrategy out of line, after the destructor.)
#include "game/MenuTechnique.h"

class MenuTechniqueSub : public MenuTechnique {
public:
    MenuTechniqueSub(const MenuPoint& pos, CControllablePlayer* player, MenuStack* stack, SelectHandler onSelect,
                     CancelHandler onCancel);
    virtual ~MenuTechniqueSub();
    virtual Strategy* GetStrategy2() { return &mStrategy; }
    virtual Strategy* GetStrategy() { return &mStrategy; }

    /* 0x1C */ Strategy mStrategy;
};

MenuTechniqueSub::MenuTechniqueSub(const MenuPoint& pos, CControllablePlayer* player, MenuStack* stack,
                                   SelectHandler onSelect, CancelHandler onCancel)
    : MenuTechnique(player, stack, onSelect, onCancel), mStrategy(this) {
    int count = mStrategy.Count();
    MenuGrid grid = {0, 0x14, 0xEC, 0x83, 5, 1};
    grid.mCount = count;
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mFrame->mStyle = 1;
    mFrame->mWrap = 1;
    ((MenuFrameScroll*)mFrame)->mPaging = 0;
    mStrategy.Init();
}

MenuTechniqueSub::~MenuTechniqueSub() {}
