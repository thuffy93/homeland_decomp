// A MenuSwitch in a scrolling frame (client).
// NONMATCHING: the constructor (97.4%, the 3.0 constant load is scheduled
// one instruction later).
#include "game/RelMenu.h"

class MenuSwitchScroll : public MenuSwitch {
public:
    MenuSwitchScroll(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc, u8 a, u8 showCursor,
                     f32 speed);
    virtual ~MenuSwitchScroll();
};

MenuSwitchScroll::MenuSwitchScroll(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc, u8 a,
                                   u8 showCursor, f32 speed)
    : MenuSwitch(stack) {
    mUser = user;
    mDesc = *desc;
    MenuFrameScroll* frame = new MenuFrameScroll(pos, &desc->mGrid, this, &mStrategy);
    frame->m60 = a;
    frame->mShowCursor = showCursor;
    frame->mScrollSpeed = speed / 3.0f;
    mFrame = frame;
    Show();
}

MenuSwitchScroll::~MenuSwitchScroll() {}
