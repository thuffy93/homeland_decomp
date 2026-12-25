// The world charge sheet menu (client): the lines of the world's charge
// sheet; closing it (cancel, the sheet finishing, or the menu closing) tells
// the server with message 0x12C.
#include "game/RelMenu.h"
#include "game/NetMsg.h"
#include "game/main/Pad.h"
#include "game/main/Sheet.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
extern TextColor gTextColorBlack; // charge sheet text colour (main.dol)
}

// The world's charge sheet (WorldChargeSheet.cpp). Names are placeholders.
class WorldChargeSheet : public ChargeSheet {
public:
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, u16 tag);
    virtual u16 GetTag(int i);
    void Reset();
    u8 IsDone();
};
extern WorldChargeSheet gWorldChargeSheet;

class MenuWorldChargeSheetStrategy : public MenuStrategy {
public:
    MenuWorldChargeSheetStrategy(Menu* menu, ChargeSheet* sheet, const u16* id);
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();

    /* 0x08 */ ChargeSheet* mSheet;
    /* 0x0C */ Menu* mMenu;
    /* 0x10 */ const u16* mId;
};

class MenuWorldChargeSheet : public Menu {
public:
    MenuWorldChargeSheet(const MenuPoint& pos, MenuStack* stack, const MenuGrid* grid, ChargeSheet* sheet,
                         const u16* id);
    virtual ~MenuWorldChargeSheet() {}

    /* 0x10 */ MenuWorldChargeSheetStrategy mStrategy;
};

static inline void SendClosed(const u16* idp) {
    u16 id = *idp;
    if (NetMsgBegin(0x12C)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
}

MenuWorldChargeSheet::MenuWorldChargeSheet(const MenuPoint& pos, MenuStack* stack, const MenuGrid* grid,
                                           ChargeSheet* sheet, const u16* id)
    : Menu(stack), mStrategy(this, sheet, id) {
    gWorldChargeSheet.Reset();
    MenuFrame* frame = new MenuFrameChargeSheet(pos, grid, this, &mStrategy);
    mFrame = frame;
    Show();
    frame->SetTimeout(300, 0);
}

MenuWorldChargeSheetStrategy::MenuWorldChargeSheetStrategy(Menu* menu, ChargeSheet* sheet, const u16* id) {
    mSheet = sheet;
    mMenu = menu;
    mId = id;
}

int MenuWorldChargeSheetStrategy::Input(int sel, PlayerPad* pad) {
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        SendClosed(mId);
        return 1;
    }
    if (((WorldChargeSheet*)mSheet)->IsDone()) {
        SendClosed(mId);
        return 1;
    }
    return 0;
}

int MenuWorldChargeSheetStrategy::Close() {
    SendClosed(mId);
    return 3;
}

void MenuWorldChargeSheetStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    MenuPoint p = pos;
    p.x -= 10;
    GXSetChanMatColor(4, gTextColorBlack);
    const char* text = mSheet->GetLine(index);
    PrintfFontText(p.x, p.y, 0, text);
}
