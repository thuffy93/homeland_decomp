// A spiral menu (alone and client): its items sit on a spiral drawn by a
// MenuFrameSpiral.
#include "game/RelMenu.h"

class MenuFrameSpiral : public MenuFrame {
public:
    MenuFrameSpiral(const void* center, void* user, void* layout, Menu* menu, int a, int b) {
        Init(center, user, layout, menu, a, b);
    }
    void Init(const void* center, void* user, void* layout, Menu* menu, int a, int b);
    virtual ~MenuFrameSpiral();

    /* 0x44 */ u8 unk44[0x90];
};

class MenuSpiral : public Menu {
public:
    MenuSpiral(const void* center, void* user, MenuStack* stack, void* layout, int a, int b);
    virtual ~MenuSpiral();
};

MenuSpiral::MenuSpiral(const void* center, void* user, MenuStack* stack, void* layout, int a, int b)
    : Menu(stack) {
    mFrame = new MenuFrameSpiral(center, user, layout, this, a, b);
    Show();
}

MenuSpiral::~MenuSpiral() {}
