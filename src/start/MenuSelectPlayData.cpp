// The first part of the play-data select menu (see
// MenuSelectPlayData_Strategy.cpp). Only Menu's weak GetResult copy (which
// the REL's menu vtables use) survives the link; the rest of this unit was
// unreferenced and dropped. Names are placeholders.
#include "game/RelMenu.h"

// Unreferenced (dropped at link); it makes this unit emit the weak
// GetResult__4MenuFv the REL keeps.
class MenuSelectPlayDataStub : public Menu {
public:
    MenuSelectPlayDataStub(MenuStack* stack);
};

MenuSelectPlayDataStub::MenuSelectPlayDataStub(MenuStack* stack) : Menu(stack) {}
