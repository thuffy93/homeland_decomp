// The technique list opened from the main menu (alone and client): a
// MenuTechnique in a scrolling frame of five rows.
// MenuTechniqueSub has no key function (its destructor is inline), as in the
// original: its vtable is then emitted after MenuTechnique's weak one, which
// puts MenuTechnique's type info first in .data. The weak MenuTechnique copy
// is dropped at link (MenuTechnique_Strategy has the named original).
#include "game/MenuTechnique.h"

class MenuTechniqueSub : public MenuTechnique {
public:
    MenuTechniqueSub(const MenuPoint& pos, CControllablePlayer* player, MenuStack* stack, SelectHandler onSelect,
                     CancelHandler onCancel);
    virtual ~MenuTechniqueSub() {}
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

