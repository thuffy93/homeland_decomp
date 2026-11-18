#ifndef GAME_RELMENU_H
#define GAME_RELMENU_H

// The REL code's view of main.dol's menu and frame classes, for REL menus
// built on them. It differs from main.dol's own headers
// (include/game/main/Menu.h, Frame.h) where the REL objects show it:
// Menu::GetResult is inline (its weak copy, GetResult__4MenuFv, fills that
// slot in about forty REL menu vtables) and Frame/MenuFrame have inline
// constructors. Do not include it together with game/main/Menu.h.

#include "types.h"

class MenuStack;
class Menu;

extern "C" void* fn_80013694(unsigned long size); // Menu's operator new (main.dol)

// A point or size in screen pixels.
struct MenuPoint {
    MenuPoint() {}
    MenuPoint(u16 ax, u16 ay) {
        x = ax;
        y = ay;
    }
    u16 x;
    u16 y;
};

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

#endif
