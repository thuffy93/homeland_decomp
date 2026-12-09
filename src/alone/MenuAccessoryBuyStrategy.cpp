// The accessory shop's buy menu (alone): the accessories for sale that the
// player does not own yet, greyed out when unaffordable. The focused one's
// description and the money (minus its price once chosen) are shown;
// buying asks for confirmation. Placeholder names.
// NONMATCHING: draft.
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/main/Pad.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
int fn_8002DFF0(s16 x, s16 y, int value); // draw a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void fn_8001B56C(int value, char* out);         // a number's text
void fn_8001B600(int value, char* out, int width);
u8 fn_80006CA8(int accessory); // the accessory is for sale
u8 fn_80006C40(int accessory); // the accessory is owned
void fn_80006C78(int accessory); // owns the accessory
void fn_80006A80(int amount); // adds money
extern int lbl_804D6DB0;      // the money
extern s16 lbl_804D7CDC;      // text layout (main.dol), placeholder
extern s16 lbl_804D7CE6;
extern TextColor lbl_804D919C; // item colour
extern TextColor lbl_804D91A0; // greyed-out item colour
extern const char* const lbl_2_rodata_3A9E8; // "buy"
}

class BackpackOwner;
void BackOutOfShop(BackpackOwner* owner);
extern "C" void fn_2_4B4FC(BackpackOwner* owner, int accessory); // wears the bought accessory (placeholder)

// An accessory's shop data (16 bytes).
struct AccessoryInfo {
    /* 0x0 */ const char* mName;
    /* 0x4 */ const char* mDesc;
    /* 0x8 */ u8 _8[4];
    /* 0xC */ int mPrice;
};
extern "C" const AccessoryInfo lbl_2_rodata_3AE8[60];

static inline const AccessoryInfo& Accessory(u32 id) {
    if (id >= 60) {
        while (true) {
        }
    }
    return lbl_2_rodata_3AE8[id];
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

static inline bool IsBuyable(int id) {
    return fn_80006CA8(id) && !fn_80006C40(id);
}

static char sEmpty[4] = "";
static char sMoneyLabel[] = "\x83\x4E\x83\x8A\x83\x41\x83\x7C\x83\x43\x83\x93\x83\x67\x81\x46";
static char sMinus[] = " \x81\x7C ";
static const u8 sClosed = 0x40;
static const u8 sHidden = 0x20;

class MenuAccessoryBuyStrategy : public MenuStrategy {
public:
    MenuAccessoryBuyStrategy(Menu* menu, BackpackOwner* owner);
    virtual ~MenuAccessoryBuyStrategy();
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    void MoneyText(char* out, int cost);
    void Confirm();

    /* 0x08 */ u8 mAccessories[60];
    /* 0x44 */ Menu* mMenu;
    /* 0x48 */ BackpackOwner* mOwner;
    /* 0x4C */ FrameText* mDesc;
    /* 0x50 */ FrameText* mMoney;
};

class MenuAccessoryBuy : public Menu {
public:
    MenuAccessoryBuy(MenuStack* stack, BackpackOwner* owner);
    virtual ~MenuAccessoryBuy() {}

    /* 0x10 */ MenuAccessoryBuyStrategy mStrategy;
};

MenuAccessoryBuy::MenuAccessoryBuy(MenuStack* stack, BackpackOwner* owner) : Menu(stack), mStrategy(this, owner) {
    MenuPoint pos(0x14, 0x8C);
    u16 count = 0;
    for (int i = 0; i < 60; i++) {
        if (IsBuyable(i)) {
            count++;
        }
    }
    if (count == 0) {
        count = 1;
    }
    MenuGrid grid;
    grid.Set(count, 8, 1, 8, 0x14);
    grid.mWidth = 0x140;
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

MenuAccessoryBuyStrategy::MenuAccessoryBuyStrategy(Menu* menu, BackpackOwner* owner) {
    mOwner = owner;
    mMenu = menu;
    for (int i = 0; i < 60; i++) {
        mAccessories[i] = 0xFF;
    }
    int count = 0;
    for (int i = 0; i < 60; i++) {
        if (IsBuyable(i)) {
            mAccessories[count++] = i;
        }
    }
    mResult = 0;
    mDesc = new FrameText(0x24, 0x184, sEmpty);
    mMoney = new FrameText(0x62, 0x5A, sEmpty);
}

MenuAccessoryBuyStrategy::~MenuAccessoryBuyStrategy() {
    if (mDesc) {
        mDesc->mFlags |= sClosed;
        mDesc = 0;
    }
    if (mMoney) {
        mMoney->mFlags |= sClosed;
        mMoney = 0;
    }
}

void MenuAccessoryBuyStrategy::MoneyText(char* out, int cost) {
    char num[100];
    fn_8001B56C(lbl_804D6DB0, num);
    strcpy(out, sMoneyLabel);
    strcat(out, num);
    if (cost) {
        fn_8001B600(cost, num, 10);
        strcat(out, sMinus);
        strcat(out, num);
    }
}

void MenuAccessoryBuyStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index == -1) {
        return;
    }
    u32 id = mAccessories[index];
    if (id == 0xFF) {
        return;
    }
    const AccessoryInfo& f = Accessory(id);
    lbl_804D7CDC = 0x140;
    lbl_804D7CE6 = 2;
    if (lbl_804D6DB0 >= f.mPrice && (mMenu->mFlags & 1)) {
        SetColor(lbl_804D919C);
    } else {
        SetColor(lbl_804D91A0);
    }
    fn_8002DF28(pos.x, pos.y, 0, Accessory(id).mName);
    fn_8002DFF0(pos.x + 0x103, pos.y, Accessory(id).mPrice);
}

int MenuAccessoryBuyStrategy::Input(int sel, PlayerPad* pad) {
    char text[100];
    if (mMenu->mFlags & 1) {
        MoneyText(text, 0);
        mMoney->SetCode((int)text);
    }
    int id = mAccessories[sel];
    if (id != 0xFF) {
        if (mDesc) {
            mDesc->mFlags &= ~0x20;
            mDesc->SetCode((int)Accessory(id).mDesc);
        }
    } else if (mDesc) {
        mDesc->mFlags |= sHidden;
    }
    if (PadConfirmHeld(pad)) {
        if (id != 0xFF && lbl_804D6DB0 >= Accessory(id).mPrice) {
            fn_80029D18(0x10);
            mResult = sel;
            Confirm();
            MoneyText(text, Accessory(id).mPrice);
            mMoney->SetCode((int)text);
            return 0;
        }
        fn_80029D18(0x12);
    } else if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        mResult = -1;
        BackOutOfShop(mOwner);
        return 1;
    }
    return 0;
}

// Buys the chosen accessory.
static int BuyAccessory(void* user, MenuScrollVariable* menu) {
    MenuAccessoryBuyStrategy* s = (MenuAccessoryBuyStrategy*)user;
    u32 id = s->mAccessories[s->mResult];
    fn_80006C78(id);
    if (id >= 60) { // Accessory(id) inline here: a reference keeps the table last in the add
        while (true) {
        }
    }
    fn_80006A80(-lbl_2_rodata_3AE8[id].mPrice);
    fn_2_4B4FC(s->mOwner, id);
    return 3;
}

static int CancelAccessoryBuy(void* user, MenuScrollVariable* menu) {
    return 1;
}

void MenuAccessoryBuyStrategy::Confirm() {
    static MenuScrollVariableStrategy::Item sItems[1] = {{lbl_2_rodata_3A9E8, 0, BuyAccessory}};
    static const MenuScrollVariable::Desc sDesc = {{1, 0x14, 0x9C, 0x27, 1, 1}, sItems, CancelAccessoryBuy};
    new MenuScrollVariable(MenuPoint(0x140, 0x8C), this, mMenu->mStack, &sDesc);
}
