// A spiral menu (alone and client): its items sit on a spiral drawn by a
// MenuFrameSpiral.
#include "game/RelMenu.h"

struct SpiralLayout;

class MenuFrameSpiral : public MenuFrame {
public:
    MenuFrameSpiral(const void* center, void* user, const SpiralLayout* layout, Menu* menu, int a, const s16* help) {
        Init(center, user, layout, menu, a, help);
    }
    void Init(const void* center, void* user, const SpiralLayout* layout, Menu* menu, int a, const s16* help);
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
    mFrame = new MenuFrameSpiral(center, user, (const SpiralLayout*)layout, this, a, (const s16*)b);
    Show();
}

MenuSpiral::~MenuSpiral() {}
