// The shop menus' common strategy (alone and client).
// NONMATCHING: Input (95.6%) and Confirm (87.8%): the original loads the menu
// stack before building the position argument (as in StateCCPHPZero).
#include "game/MenuShop.h"
#include "game/main/Pad.h"

extern "C" {
void fn_3_2FEB8(BackpackOwner* owner); // leave the shop (CMyPlayer)
void fn_3_2FE6C(BackpackOwner* owner); // back out of the shop (CMyPlayer)
extern int lbl_804D6DA4;               // menus time out (main.dol), placeholder
}
const char* ItemDescription(int id); // (Item.cpp)

extern const char* const gMsgShopConfirm;

extern const u8 kShopFrameClosed;
const u8 kShopFrameClosed = 0x40;
extern const u8 kShopFrameHidden;
const u8 kShopFrameHidden = 0x20;

static int OnCommit(void* user, MenuScrollVariable* menu);
static int OnMore(void* user, MenuScrollVariable* menu);
static int OnConfirmCancel(void* user, MenuScrollVariable* menu);
static int OnYesNo(void* user, int result);

static MenuScrollVariableStrategy::Item sConfirmItems[2] = {
    {0, 0, OnCommit},
    {0, 0, OnMore},
};
static const MenuScrollVariableStrategy::Desc sConfirmDesc = {
    {2, 0x14, 0x9C, 0x3E, 2, 1}, sConfirmItems, OnConfirmCancel};
static const char* sLines[11];

void MenuShopVariable::Update() {
    MenuScrollVariable::Update();
}

MenuShopVariable::MenuShopVariable(const MenuPoint& pos, MenuShopStrategy* shop, MenuStack* stack, const Desc* desc)
    : MenuScrollVariable(pos, shop, stack, desc) {
    mShop = shop;
}

MenuShopStrategy::MenuShopStrategy(Menu* menu, BackpackOwner* owner) {
    mMenu = menu;
    mOwner = owner;
    mShowCaption = 0;
    mConfirmed = 0;
}

void MenuShopStrategy::Init() {
    Setup();
    mMoney = new FrameMenuShopMoney();
    if (!mMoney) {
        while (true) {
        }
    }
    UpdateMoney();
    mLines = new FrameTextArray(0x158, 0x8C, 0, 0);
    if (!mLines) {
        while (true) {
        }
    }
    UpdateLines();
    if (mShowCaption) {
        mCaption = new FrameText(0x24, 0x184, "");
        if (!mCaption) {
            while (true) {
            }
        }
    } else {
        mCaption = 0;
    }
}

MenuShopStrategy::~MenuShopStrategy() {
    if (mMoney) {
        mMoney->mFlags |= kShopFrameClosed;
        mMoney = 0;
    }
    if (mLines) {
        mLines->mFlags |= kShopFrameClosed;
        mLines = 0;
    }
    if (mCaption) {
        mCaption->mFlags |= kShopFrameClosed;
        mCaption = 0;
    }
}

int MenuShopStrategy::Close() {
    fn_3_2FEB8(mOwner);
    return 3;
}

int MenuShopStrategy::Input(int sel, PlayerPad* pad) {
    if (mShowCaption) {
        ShowCaption(sel);
    }
    if (PadConfirmHeld(pad)) {
        if (sel == EndIndex()) {
            if (!mConfirmed) {
                while (true) {
                }
            }
            if (!PickedCount()) {
                fn_80029D18(0x12);
                return 0;
            }
            fn_80029D18(0x10);
            MenuYesNo* question = new MenuYesNo(MenuPoint(0xDC, 0xFA), this, mMenu->mStack, OnYesNo, 1, 1);
            question->SetText(gMsgShopConfirm);
            if (lbl_804D6DA4) {
                question->SetTimeout(300, 0);
            }
            return 0;
        }
        if (IsSpecial(sel)) {
            fn_80029D18(0x10);
            OnSpecial(sel);
            return 0;
        }
        if (PickedCount() >= MaxPicked()) {
            OnFull();
            return 0;
        }
        if (CanPick(sel)) {
            fn_80029D18(0x10);
            Pick(sel);
            if (!mConfirmed) {
                Confirm();
            }
            return 0;
        }
        fn_80029D18(0x12);
        return 0;
    } else if (PadCancelHeld(pad)) {
        if (PickedCount()) {
            fn_80029D18(3);
            Unpick();
            return 0;
        }
        fn_80029D18(3);
        fn_3_2FE6C(mOwner);
        return 1;
    }
    return 0;
}

bool MenuShopStrategy::CanPick(int index) {
    return 1;
}

u8 MenuShopStrategy::MaxPicked() {
    return 10;
}

bool MenuShopStrategy::IsSpecial(int index) {
    return 0;
}

void MenuShopStrategy::UpdateLines() {
    for (int i = 0; i < PickedCount(); i++) {
        sLines[i] = PickedLine(i);
    }
    mLines->SetLines(sLines, PickedCount());
    mLines->SetSize(0x118, mLines->mBottom - mLines->mY);
    if (!PickedCount()) {
        mLines->mFlags |= kShopFrameHidden;
    } else {
        mLines->mFlags &= ~0x20;
    }
}

void MenuShopStrategy::ShowCaption(int sel) {
    if (sel != EndIndex()) {
        mCaption->SetCode((int)ItemDescription(ItemIdAt(sel)));
        mCaption->mFlags &= ~0x20;
    } else {
        mCaption->mFlags |= kShopFrameHidden;
    }
}

void MenuShopStrategy::Confirm() {
    for (int i = 0; i < 2; i++) {
        sConfirmItems[i].mLabel = ConfirmLabel(i);
    }
    s16 y = mLines->mBottom + 6;
    MenuShopVariable* menu = new MenuShopVariable(MenuPoint(0x158, y), this, mMenu->mStack, &sConfirmDesc);
    if (lbl_804D6DA4) {
        menu->SetTimeout(300, 0);
    }
}

static int OnConfirmCancel(void* user, MenuScrollVariable* menu) {
    MenuShopStrategy* shop = (MenuShopStrategy*)user;
    if (!shop->PickedCount()) {
        while (true) {
        }
    }
    shop->Unpick();
    if (menu->GetResult() == -3) {
        fn_3_2FEB8(shop->mOwner);
        return 3;
    }
    return 1;
}

static int OnCommit(void* user, MenuScrollVariable* menu) {
    ((MenuShopStrategy*)user)->Commit();
    return 3;
}

static int OnMore(void* user, MenuScrollVariable* menu) {
    ((MenuShopStrategy*)user)->SetConfirmed();
    return 1;
}

void MenuShopStrategy::SetConfirmed() {
    mConfirmed = 1;
}

static int OnYesNo(void* user, int result) {
    MenuShopStrategy* shop = (MenuShopStrategy*)user;
    switch (result) {
    case 1:
        shop->Commit();
        return 3;
    case 0:
    case 2:
        return 1;
    case 3:
        fn_3_2FEB8(shop->mOwner);
        return 3;
    }
    return 1;
}

void MenuShopStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {}
