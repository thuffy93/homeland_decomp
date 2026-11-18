// A menu listing the lines of a ChargeSheet (alone, client and server),
// each in the colour of its tag; cancel closes it.
#include "game/RelMenu.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"

extern "C" {
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
void fn_8002E798(u16 tag); // sets the text colour of a sheet line's tag (main.dol)
}

// The charge sheet's frame (MenuFrameChargeSheet.cpp).
class MenuFrameChargeSheet : public MenuFrameScroll {
public:
    MenuFrameChargeSheet(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy) {
        Init(pos, grid, menu, strategy);
    }
    void Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy);
    virtual ~MenuFrameChargeSheet();
};

class MenuChargeSheetStrategy : public MenuStrategy {
public:
    MenuChargeSheetStrategy(Menu* menu, ChargeSheet* sheet);
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    /* 0x08 */ ChargeSheet* mSheet;
    /* 0x0C */ Menu* mMenu;
};

class MenuChargeSheet : public Menu {
public:
    MenuChargeSheet(const MenuPoint& pos, MenuStack* stack, const MenuGrid* grid, ChargeSheet* sheet);
    virtual ~MenuChargeSheet() {}

    /* 0x10 */ MenuChargeSheetStrategy mStrategy;
};

MenuChargeSheet::MenuChargeSheet(const MenuPoint& pos, MenuStack* stack, const MenuGrid* grid, ChargeSheet* sheet)
    : Menu(stack), mStrategy(this, sheet) {
    mFrame = new MenuFrameChargeSheet(pos, grid, this, &mStrategy);
    Show();
}

// Opens a charge sheet menu of count lines (up to 10 shown), its cursor on
// the newest line.
void OpenChargeSheet(int count, MenuStack* stack, ChargeSheet* sheet) {
    int y = 0x5A;
    if (count < 10) {
        y = (9 - count) * 0x18 + 0x5A;
    }
    MenuGrid grid = {0, 0x14, 0x1F0, 0, 0, 1};
    grid.mCount = count;
    grid.mHeight = (count < 10 ? count : 10) * 0x17 + 0x10;
    grid.mRows = count < 10 ? count : 10;
    MenuChargeSheet* menu = new MenuChargeSheet(MenuPoint(0x48, y), stack, &grid, sheet);
    menu->mFrame->SetCursor(grid.mCount - 1);
}

#ifdef MODULE_SERVER
// The same, further left and wider (server only).
void OpenChargeSheetLeft(int count, MenuStack* stack, ChargeSheet* sheet) {
    int y = 0x5A;
    if (count < 10) {
        y = (9 - count) * 0x18 + 0x5A;
    }
    MenuGrid grid = {0, 0x14, 0x22C, 0, 0, 1};
    grid.mCount = count;
    grid.mHeight = (count < 10 ? count : 10) * 0x17 + 0x10;
    grid.mRows = count < 10 ? count : 10;
    MenuChargeSheet* menu = new MenuChargeSheet(MenuPoint(0x28, y), stack, &grid, sheet);
    menu->mFrame->SetCursor(grid.mCount - 1);
}
#endif

MenuChargeSheetStrategy::MenuChargeSheetStrategy(Menu* menu, ChargeSheet* sheet) {
    mSheet = sheet;
    mMenu = menu;
}

int MenuChargeSheetStrategy::Input(int sel, PlayerPad* pad) {
    ((MenuFrameRowCol*)mMenu->mFrame)->SetCount(mSheet->mHead);
    if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        return 1;
    }
    return 0;
}

void MenuChargeSheetStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    MenuPoint p = pos;
    p.x -= 10;
    fn_8002E798(mSheet->GetLine2(index));
    const char* text = mSheet->GetLine(index);
    fn_8002DF28(p.x, p.y, 0, text);
}

