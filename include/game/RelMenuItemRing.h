#ifndef GAME_RELMENUITEMRING_H
#define GAME_RELMENUITEMRING_H

// The REL code's view of main.dol's ring menu items (Menu.h's MenuItemRing,
// which can't be included beside game/RelMenu.h), and the player's command
// ring items (CMyPlayer_2.cpp has the hand items and ring commands).
// Placeholder names.

#include "types.h"

class Menu;

// An entry of a ring menu.
class MenuItemRing {
public:
    MenuItemRing() : mButtonMask(0) {}
    MenuItemRing(int mask) : mButtonMask(mask) {} // a shortcut item with its button mask

    /* 0x0 */ int mButtonMask; // shortcuts: the button mask
    /* 0x4 */ // vtable (data members are declared first)

    virtual const char* GetLabel(void* user) const = 0;
    virtual void Update(void* user, Menu* menu) {}
    virtual bool IsEnabled(void* user) { return 1; }
    // Runs the item (menu is the ring menu); returns the menu code.
    virtual int Run(void* user, Menu* menu) const = 0;
    virtual const char* GetHelp(void* user) { return 0; }
};

#endif
