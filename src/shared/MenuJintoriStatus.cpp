// The territory-battle ("jintori") status menu (alone and client): its
// window is a MenuFrameJintoriStatus; the owner's callbacks run when it is
// closed or cancelled.
#include "game/RelMenu.h"

typedef void (*MenuCallback)(void* user);

class MenuFrameJintoriStatus : public MenuFrame {
public:
    MenuFrameJintoriStatus(const MenuPoint& pos, Menu* menu);
    void Open(int a, int b);

    /* 0x24 */ u8 unk24[0x18];
    /* 0x3C */ s16 m3C;
    /* 0x3E */ u8 unk3E[0x3E];
};

class MenuJintoriStatus : public Menu {
public:
    MenuJintoriStatus(void* user, void* stack, MenuCallback onClose, MenuCallback onCancel);
    void Open(int a, int b);
    virtual ~MenuJintoriStatus();

    /* 0x10 */ MenuCallback mOnClose;
    /* 0x14 */ MenuCallback mOnCancel;
    /* 0x18 */ void* mUser;
};

MenuJintoriStatus::MenuJintoriStatus(void* user, void* stack, MenuCallback onClose, MenuCallback onCancel)
    : Menu((MenuStack*)stack) {
    mUser = user;
    mOnClose = onClose;
    mOnCancel = onCancel;
    mFrame = new MenuFrameJintoriStatus(MenuPoint(0x84, 0x64), this);
    Show();
    ((MenuFrameJintoriStatus*)mFrame)->m3C = 4;
}

void MenuJintoriStatus::Open(int a, int b) {
    ((MenuFrameJintoriStatus*)mFrame)->Open(a, b);
}

MenuJintoriStatus::~MenuJintoriStatus() {}
