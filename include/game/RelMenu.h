#ifndef GAME_RELMENU_H
#define GAME_RELMENU_H

// The REL code's view of main.dol's menu and frame classes, for REL menus
// built on them. It differs from main.dol's own headers
// (include/game/main/Menu.h, Frame.h) where the REL objects show it:
// Menu::GetResult is inline (its weak copy, GetResult__4MenuFv, fills that
// slot in about forty REL menu vtables) and MenuFrame has an inline
// constructor. The frame classes are in game/RelFrame.h. Do not include it
// together with game/main/Menu.h.

#include "game/RelFrame.h"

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
