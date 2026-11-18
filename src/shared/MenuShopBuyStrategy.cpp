// The shop's buy menu (alone and client): the shop's items with their
// prices; picked items go into the basket, and a mark shows items that
// would raise the player's attack or defence. Buying sends the basket's
// item IDs and total.
// NONMATCHING: DrawItem (91.3%), IsBetter (91.0%: the ID address) and
// OnFull (82.8%: the original copies the returned MenuPoint as one word).
#include "game/MenuShop.h"
#include "game/Item.h"
#include "game/main/Pad.h"

extern "C" {
char* strcpy(char* dst, const char* src);
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
void fn_8002F108();
void fn_8002FAA4(int a, int b, TextColor color);
void fn_8002FD0C(u8* texture, s16 x, s16 y, int w, int h, int flags);
void fn_8002FC38();
extern s16 lbl_804D7CDC;       // text layout (main.dol), placeholder
extern s16 lbl_804D7CE6;
extern int lbl_804D6DA4;       // menus time out (main.dol), placeholder
extern u8 lbl_800F4DB0[];      // the "better" mark
extern TextColor lbl_804D919C; // item colour
extern TextColor lbl_804D91A0; // greyed-out item colour
extern TextColor lbl_804D91A4; // mark colour, unfocused
extern TextColor lbl_804D5400; // mark colour, focused
extern TextColor lbl_804D5CA8; // picked item colour
extern TextColor lbl_804D5CAC; // "end" colour with a basket
}

int ItemSubtype(int item);                                  // fn_3_15B8
CItem* CreateItem(u16 netId, int id);                       // (CItem)
int AttackPower(BackpackOwner* owner, int a);               // CMyPlayer (placeholder)
int DefensePower(BackpackOwner* owner);                     // CMyPlayer (placeholder)
CItem* EquipItem(BackpackOwner* owner, CItem* item);        // CMyPlayer (placeholder)
void BuyItems(BackpackOwner* owner, u8 count, u16* ids, int total); // CMyPlayer (placeholder)

class CMyPlayer {
public:
    int GetMoney();
};

// A menu showing a message (MenuText_Strategy.cpp).
class MenuText : public Menu {
public:
    MenuText(const MenuPoint& pos, void* user, MenuStack* stack, int a, int b);
    static MenuPoint Place(MenuPoint pos, const char* text, int fontSize);
    static u16 TextHeight(const char* text, s16 fontSize);
    static u16 TextWidth(const char* text, s16 fontSize);

    /* 0x10 */ char mText[0xB8];
    /* 0xC8 */ u8 _C8[0xE0 - 0xC8];
};

extern const char* const gMsgShopEnd;
extern const char* const gMsgShopBuy;
extern const char* const gMsgShopMore;
extern const char* const gMsgShopFull;

static inline MenuStack* StackOf(Menu* menu) {
    return menu->mStack;
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

class MenuShopBuyStrategy : public MenuShopStrategy {
public:
    MenuShopBuyStrategy(Menu* menu, BackpackOwner* owner, s8 count, const u16* ids, const int* prices, int max);

    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual void UpdateMoney();
    virtual int ItemIdAt(int index);
    virtual void SetConfirmed();
    virtual u8 EndIndex();
    virtual void Setup();
    virtual u8 MaxPicked();
    virtual void Pick(u8 index);
    virtual void Unpick();
    virtual int LastPickedId();
    virtual u8 PickedCount();
    virtual const char* PickedLine(u8 index);
    virtual void OnSpecial(int index);
    virtual void OnFull();
    virtual const char* ConfirmLabel(int index);
    virtual void Commit();

    bool IsBetter(int index) const;
    bool IsPicked(u8 index);

    /* 0x24 */ s8 mCount;
    /* 0x26 */ u16 mIds[15];
    /* 0x44 */ int mPrices[15];
    /* 0x80 */ u8 mMax;
    /* 0x81 */ s8 mPicked;
    /* 0x82 */ u8 mPicks[10];
    /* 0x8C */ int mTotal;
};

class MenuShopBuy : public Menu {
public:
    MenuShopBuy(BackpackOwner* owner, MenuStack* stack, s8 count, const u16* ids, const int* prices, int max);
    virtual ~MenuShopBuy();

    /* 0x10 */ MenuShopBuyStrategy mStrategy;
};

MenuShopBuy::MenuShopBuy(BackpackOwner* owner, MenuStack* stack, s8 count, const u16* ids, const int* prices, int max)
    : Menu(stack), mStrategy(this, owner, count, ids, prices, max) {
    MenuPoint pos(0x14, 0x8C);
    MenuGrid grid;
    grid.Set(count, 8, 1, 8, 0x14);
    grid.mWidth = 0x13C;
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
    mStrategy.Init();
    mStrategy.mMax = (u8)max > 10 ? 10 : max;
}

MenuShopBuyStrategy::MenuShopBuyStrategy(Menu* menu, BackpackOwner* owner, s8 count, const u16* ids,
                                         const int* prices, int max)
    : MenuShopStrategy(menu, owner) {
    mShowCaption = 1;
    mCount = count;
    if (mCount > 15) {
        while (true) {
        }
    }
    for (int i = 0; i < count; i++) {
        mIds[i] = ids[i];
        mPrices[i] = prices[i];
    }
}

void MenuShopBuyStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    lbl_804D7CDC = 0x140;
    lbl_804D7CE6 = 2;
    if (index == ((MenuShopBuyStrategy*)this)->EndIndex()) {
        if (!mConfirmed) {
            while (true) {
            }
        }
        if (((MenuShopBuyStrategy*)this)->PickedCount()) {
            GXSetChanMatColor(4, lbl_804D5CAC);
        } else {
            GXSetChanMatColor(4, lbl_804D91A0);
        }
        fn_8002DF28(pos.x, pos.y, 0, gMsgShopEnd);
        return;
    }
    TextColor color;
    if (mMenu->mFlags & 1) {
        color = lbl_804D919C;
    } else {
        color = lbl_804D91A0;
    }
    if (((MenuShopBuyStrategy*)this)->IsPicked(index)) {
        color = lbl_804D5CA8;
    }
    GXSetChanMatColor(4, color);
    if ((u32)index >= (u32)mCount) {
        while (true) {
        }
    }
    u16 id = mIds[index];
    if (id >= 0x172) {
        while (true) {
        }
    }
    int width = fn_8002DF28(pos.x, pos.y, 0, gItemNames[id]);
    if (IsBetter(index)) {
        s16 x = pos.x + width;
        s16 y = pos.y - (0x18 - frame->mFontSize) / 2;
        fn_8002F108();
        fn_8002FAA4(1, 3, (frame->mFrameFlags & 1) ? lbl_804D5400 : lbl_804D91A4);
        fn_8002FD0C(lbl_800F4DB0, x, y, 0x20, 0x18, 0);
        fn_8002FC38();
        frame->BeginText();
    }
}

u8 MenuShopBuyStrategy::PickedCount() {
    return mPicked;
}

u8 MenuShopBuyStrategy::EndIndex() {
    return mCount;
}

bool MenuShopBuyStrategy::IsBetter(int index) const {
    const u16* id = &mIds[index];
    int subtype = ItemSubtype(*id);
    if (subtype == -1 || subtype == 2) {
        return 0;
    }
    CItem* item = CreateItem(0xFFFF, *id);
    if (!item) {
        while (true) {
        }
    }
    s16 before;
    if (subtype == 0) {
        before = AttackPower(mOwner, 1);
    } else {
        before = DefensePower(mOwner);
    }
    CItem* old = EquipItem(mOwner, item);
    s16 after;
    if (subtype == 0) {
        after = AttackPower(mOwner, 1);
    } else {
        after = DefensePower(mOwner);
    }
    if (old) {
        EquipItem(mOwner, old);
    } else {
        EquipItem(mOwner, item);
    }
    delete item;
    return before < after;
}

void MenuShopBuyStrategy::UpdateMoney() {
    mMoney->Set(((CMyPlayer*)mOwner)->GetMoney(), ((CMyPlayer*)mOwner)->GetMoney() - mTotal);
}

int MenuShopBuyStrategy::ItemIdAt(int index) {
    return mIds[index];
}

void MenuShopBuyStrategy::SetConfirmed() {
    mConfirmed = 1;
    ((MenuFrameRowCol*)mMenu->mFrame)->SetCount(mCount + 1);
}

void MenuShopBuyStrategy::Setup() {
    mPicked = 0;
    mTotal = 0;
}

void MenuShopBuyStrategy::Pick(u8 index) {
    if (mPicked + 1 > mMax) {
        while (true) {
        }
    }
    mPicks[mPicked] = index;
    mTotal += mPrices[index];
    mPicked++;
    UpdateMoney();
    UpdateLines();
}

void MenuShopBuyStrategy::Unpick() {
    if (mPicked <= 0) {
        while (true) {
        }
    }
    mTotal -= mPrices[mPicks[mPicked - 1]];
    mPicked--;
    UpdateMoney();
    UpdateLines();
}

int MenuShopBuyStrategy::LastPickedId() {
    return mIds[mPicks[mPicked - 1]];
}

const char* MenuShopBuyStrategy::PickedLine(u8 index) {
    return gItemNames[mIds[mPicks[index]]];
}

bool MenuShopBuyStrategy::IsPicked(u8 index) {
    for (int i = 0; i < PickedCount(); i++) {
        if (mPicks[i] == index) {
            return 1;
        }
    }
    return 0;
}

void MenuShopBuyStrategy::OnSpecial(int index) {}

void MenuShopBuyStrategy::OnFull() {
    MenuPoint pos = MenuText::Place(MenuPoint(0x140, 0xF0), gMsgShopFull, 0x14);
    MenuText* text = new MenuText(pos, this, StackOf(mMenu), 0, 0);
    strcpy(text->mText, gMsgShopFull);
    u16 height = MenuText::TextHeight(text->mText, text->mFrame->mFontSize);
    text->mFrame->SetSize(MenuText::TextWidth(text->mText, text->mFrame->mFontSize), height);
    if (lbl_804D6DA4) {
        text->SetTimeout(300, 0);
    }
    fn_80029D18(0x11);
}

void MenuShopBuyStrategy::Commit() {
    u16 ids[20];
    for (int i = 0; i < PickedCount(); i++) {
        ids[i] = mIds[mPicks[i]];
    }
    BuyItems(mOwner, mPicked, ids, mTotal);
}

const char* MenuShopBuyStrategy::ConfirmLabel(int index) {
    static const char* sLabels[3] = {gMsgShopBuy, gMsgShopEnd, gMsgShopMore};
    return sLabels[index];
}

u8 MenuShopBuyStrategy::MaxPicked() {
    return mMax;
}

MenuShopBuy::~MenuShopBuy() {}
