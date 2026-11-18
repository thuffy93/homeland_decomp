// A spiral menu (alone and client): its items sit on a spiral drawn by a
// MenuFrameSpiral.
//
// The REL code's view of the menu classes: Menu::GetResult is inline here
// (its weak copy is shared by the REL menus' vtables), and Frame/MenuFrame
// have inline constructors. main.dol's own view is include/game/main/Menu.h.
#include "types.h"

class MenuStack;
class Menu;

extern "C" void* fn_80013694(unsigned long size); // Menu's operator new (main.dol)

class Frame {
public:
    /* 0x00 */ s16 m0;
    /* 0x02 */ u8 mFlags;
    /* 0x03 */ u8 _03;
    /* 0x04 */ int mX;
    /* 0x08 */ int mY;
    /* 0x0C */ int mRight;
    /* 0x10 */ int mBottom;
    /* 0x14 */ // vtable

    virtual ~Frame();
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual bool IsVisible() const;
};

class MenuFrame : public Frame {
public:
    static void* operator new(unsigned long size);

    MenuFrame() {
        mMenu = 0;
        mStrategy = 0;
        mCaption = 0;
    }
    virtual ~MenuFrame();
    virtual void Update();
    virtual void Draw();

    /* 0x18 */ Menu* mMenu;
    /* 0x1C */ void* mStrategy;
    /* 0x20 */ void* mCaption;
};

class MenuFrameSpiral : public MenuFrame {
public:
    MenuFrameSpiral(const void* center, void* user, void* layout, Menu* menu, int a, int b) {
        Init(center, user, layout, menu, a, b);
    }
    void Init(const void* center, void* user, void* layout, Menu* menu, int a, int b);
    virtual ~MenuFrameSpiral();

    /* 0x24 */ u8 unk24[0xB0];
};

class Menu {
public:
    static void* operator new(unsigned long size) { return fn_80013694(size); }
    static void operator delete(void* p);

    Menu(MenuStack* stack);
    void Show();

    /* 0x0 */ u32 mFlags;
    /* 0x4 */ MenuStack* mStack;
    /* 0x8 */ MenuFrame* mFrame;
    /* 0xC */ // vtable

    virtual ~Menu();
    virtual void Update();
    virtual int GetResult() { return 0; }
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
