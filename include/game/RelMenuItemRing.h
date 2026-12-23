#ifndef GAME_RELMENUITEMRING_H
#define GAME_RELMENUITEMRING_H

// The REL code's view of main.dol's ring menu items (Menu.h's MenuItemRing,
// which can't be included beside game/RelMenu.h), and the player's command
// ring items (MIRingSingleCS.cpp; CMyPlayer_2.cpp builds the instances).
// Placeholder names.

#include "types.h"

class Menu;

// An entry of a ring menu.
class MenuItemRing {
public:
    MenuItemRing() : m0(0) {}
    MenuItemRing(int mask) : m0(mask) {} // a shortcut item with its button mask

    /* 0x0 */ int m0; // shortcuts: the button mask
    /* 0x4 */ // vtable (data members are declared first)

    virtual const char* GetLabel(void* user) = 0;
    virtual void Update(void* user, Menu* menu) {}
    virtual int IsEnabled(void* user) { return 1; }
    // Runs the item (menu is the ring menu); returns the menu code.
    virtual int Run(void* user, Menu* menu) const = 0;
    virtual const char* GetHelp(void* user) { return 0; }
};

// A ring command sent to the host (message 0x15C), with its label.
class MIRingSingleCS : public MenuItemRing {
public:
    MIRingSingleCS(int command, const char* label) : mCommand(command), mLabel(label) {}
    virtual const char* GetLabel(void* user);
    virtual int Run(void* user, Menu* menu) const;

    /* 0x8 */ int mCommand;
    /* 0xC */ const char* mLabel;
};

// Hands: turn (taking the lead), disconnect and connect.
class MIRingCHTurn : public MenuItemRing {
public:
    MIRingCHTurn() {}
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};
class MIRingCHDisconnect : public MenuItemRing {
public:
    MIRingCHDisconnect() {}
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};
class MIRingCHConnect : public MenuItemRing {
public:
    MIRingCHConnect() {}
    virtual const char* GetLabel(void* user);
    virtual int IsEnabled(void* user);
    virtual int Run(void* user, Menu* menu) const;
};

#endif
