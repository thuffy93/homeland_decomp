// The bond sub-menu (alone and client): three choices, each described in a
// caption above the menu; the second is unavailable while the creature's
// slot-0x6C check holds. The choice goes back to the bond menu.
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/main/Pad.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
extern s16 gFontGlyphSize; // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
}
// The choices' labels and descriptions (placeholder names).
extern const char* const gMsgBondSub0;
extern const char* const gMsgBondSub1;
extern const char* const gMsgBondSub2;
extern const char* const gMsgBondSubDesc0;
extern const char* const gMsgBondSubDesc1;
extern const char* const gMsgBondSubDesc2;
int OnBondSubChoice(void* bond, int choice); // MenuBondItem_Strategy.cpp (placeholder)

class MenuBondSubStrategy : public MenuStrategy {
public:
    MenuBondSubStrategy(Menu* menu, CCreature* owner, void* bond);
    ~MenuBondSubStrategy();
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    void CreateCaption();
    bool IsEnabled(int index) const;
    const char* Description(int index) const;

    /* 0x08 */ void* mBond;
    /* 0x0C */ FrameText* mCaption;
    /* 0x10 */ u8 unk10[4];
    /* 0x14 */ CCreature* mOwner;
};

class MenuBondSub : public Menu {
public:
    MenuBondSub(CCreature* owner, MenuStack* stack, void* bond);
    virtual ~MenuBondSub() {}

    /* 0x10 */ MenuBondSubStrategy mStrategy;
};

MenuBondSub::MenuBondSub(CCreature* owner, MenuStack* stack, void* bond) : Menu(stack), mStrategy(this, owner, bond) {
    MenuPoint pos(0x14, 0x8C);
    MenuGrid grid;
    grid.Set(3, 3, 1, 8, 0x14);
    mStrategy.CreateCaption();
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
}

MenuBondSubStrategy::MenuBondSubStrategy(Menu* menu, CCreature* owner, void* bond) {
    mOwner = owner;
    mCaption = 0;
    mBond = bond;
}

MenuBondSubStrategy::~MenuBondSubStrategy() {
    static const u8 kRemove = 0x40;
    if (mCaption) {
        mCaption->mFlags |= kRemove;
        mCaption = 0;
    }
}

void MenuBondSubStrategy::CreateCaption() {
    mCaption = new FrameText(0x24, 0x184, "");
    if (!mCaption) {
        while (true) {
        }
    }
}

void MenuBondSubStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    if (index >= 3) {
        while (true) {
        }
    }
    static const char* sLabels[3] = {gMsgBondSub0, gMsgBondSub1, gMsgBondSub2};
    if ((frame->mFrameFlags & 1) && IsEnabled(index)) {
        GXSetChanMatColor(4, gItemTextColor);
    } else {
        GXSetChanMatColor(4, gItemTextColorDim);
    }
    PrintfFontText(pos.x, pos.y, 0, sLabels[index]);
}

bool MenuBondSubStrategy::IsEnabled(int index) const {
    switch (index) {
    case 1:
        if (mOwner->CanGuard()) {
            return 0;
        }
    }
    return 1;
}

int MenuBondSubStrategy::Input(int sel, PlayerPad* pad) {
    mCaption->SetCode((int)Description(sel));
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        if (IsEnabled(sel)) {
            PlaySystemSound(0x10);
            return OnBondSubChoice(mBond, mResult);
        }
        PlaySystemSound(0x12);
        return 0;
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        return 1;
    }
    return 0;
}

const char* MenuBondSubStrategy::Description(int index) const {
    if (index >= 3) {
        while (true) {
        }
    }
    static const char* sDescs[3] = {gMsgBondSubDesc0, gMsgBondSubDesc1, gMsgBondSubDesc2};
    return sDescs[index];
}

