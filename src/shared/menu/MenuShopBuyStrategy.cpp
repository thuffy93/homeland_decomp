// The shop's buy menu (alone and client): the shop's items with their
// prices; picked items go into the basket, and a mark shows items that
// would raise the player's attack or defence. Buying sends the basket's
// item IDs and total.
#include "game/MenuShop.h"
#include "game/Item.h"
#include "game/main/Pad.h"
#include "game/CCreature.h"

extern "C" {
char* strcpy(char* dst, const char* src);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
int DrawFullWidthNumber(s16 x, s16 y, int value); // draw a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EmitTexQuadCropped(u8* texture, s16 x, s16 y, int w, int h, int flags);
void EndPrims2D();
extern s16 gFontGlyphSize;       // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern int gNotFirstPlay;       // 0: the first-play adventure, 1: every other scene
extern u8 kRectUpMark[];      // the "better" mark
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
extern TextColor gUnfocusedWindowColor; // mark colour, unfocused
extern TextColor gFocusedWindowColor; // mark colour, focused
extern TextColor gTextColorOrange; // picked item colour
extern TextColor gTextColorRoyalBlue; // "end" colour with a basket
}

int ItemSubtype(int item);                                  // fn_3_15B8
#ifdef MODULE_ALONE
#endif
extern "C" CItem* MakeItemForId(u16 netId, int id);             // creates an item (CItemManager.cpp)
extern "C" CItem* ToggleEquip(BackpackOwner* owner, CItem* item); // equips it (CMyPlayer_2.cpp)
void BuyItems(BackpackOwner* owner, u8 count, u16* ids, int total); // CMyPlayer (placeholder)

class CMyPlayer {
public:
    int GetMoney();
};

extern const char* const gMsgShopBuyBulk;
extern const char* const gMsgShopBuy;
extern const char* const gMsgShopExplain;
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
    virtual int ItemIdAt(int index) const;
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
    virtual ~MenuShopBuy() {}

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

// An item's name, bounds-checked (the check by reference keeps the
// original's scheduling of the table address).
static inline const char* ItemNameOf(const u16& id) {
    if (id >= 0x172) {
        while (true) {
        }
    }
    return gItemNames[id];
}

void MenuShopBuyStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    if (index == ((MenuShopBuyStrategy*)this)->EndIndex()) {
        if (!mConfirmed) {
            while (true) {
            }
        }
        if (((MenuShopBuyStrategy*)this)->PickedCount()) {
            SetColor(gTextColorRoyalBlue);
        } else {
            SetColor(gItemTextColorDim);
        }
        PrintfFontText(pos.x, pos.y, 0, gMsgShopBuyBulk);
        return;
    }
    TextColor color;
    if (mMenu->mFlags & 1) {
        color = gItemTextColor;
    } else {
        color = gItemTextColorDim;
    }
    if (((MenuShopBuyStrategy*)this)->IsPicked(index)) {
        color = gTextColorOrange;
    }
    SetColor(color);
    if ((u32)index >= (u32)mCount) {
        while (true) {
        }
    }
    int width = PrintfFontText(pos.x, pos.y, 0, ItemNameOf(mIds[index]));
    if (IsBetter(index)) {
        s16 x = pos.x + width;
        s16 y = pos.y - (0x18 - frame->mFontSize) / 2;
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        EmitTexQuadCropped(kRectUpMark, x, y, 0x20, 0x18, 0);
        EndPrims2D();
        frame->BeginText();
    }
    SetColor(color);
    DrawFullWidthNumber(pos.x + 0x108, pos.y, mPrices[index]);
}

u8 MenuShopBuyStrategy::PickedCount() {
    return mPicked;
}

u8 MenuShopBuyStrategy::EndIndex() {
    return mCount;
}

bool MenuShopBuyStrategy::IsBetter(int index) const {
    const u16* ids = mIds;
    const u16* id = &ids[index];
    int subtype = ItemSubtype(*id);
    if (subtype == -1 || subtype == 2) {
        return 0;
    }
    CItem* item = MakeItemForId(0xFFFF, *id);
    if (!item) {
        while (true) {
        }
    }
    int before;
    if (subtype == 0) {
        before = (s16)((CCreature*)mOwner)->GetAttack(1);
    } else {
        before = (s16)((CCreature*)mOwner)->GetDefense();
    }
    CItem* old = ToggleEquip(mOwner, item);
    int after;
    if (subtype == 0) {
        after = (s16)((CCreature*)mOwner)->GetAttack(1);
    } else {
        after = (s16)((CCreature*)mOwner)->GetDefense();
    }
    if (old) {
        ToggleEquip(mOwner, old);
    } else {
        ToggleEquip(mOwner, item);
    }
    if (item) {
        delete item;
    }
    return before < after;
}

void MenuShopBuyStrategy::UpdateMoney() {
    mMoney->Set(((CMyPlayer*)mOwner)->GetMoney(), ((CMyPlayer*)mOwner)->GetMoney() - mTotal);
}

int MenuShopBuyStrategy::ItemIdAt(int index) const {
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
    // (the point is copied once more before the call, as in the original)
    MenuPoint pos = MenuText::Place(MenuPoint(MenuPoint(0x140, 0xF0)), gMsgShopFull, 0x14);
    MenuText* text = new MenuText(pos, this, StackOf(mMenu), 0, 0);
    strcpy(text->mText, gMsgShopFull);
    int height = MenuText::TextHeight(text->mText, text->mFrame->mFontSize);
    int width = MenuText::TextWidth(text->mText, text->mFrame->mFontSize);
    text->mFrame->SetSize(width, height);
    if (gNotFirstPlay) {
        text->SetTimeout(300, 0);
    }
    PlaySystemSound(0x11);
}

void MenuShopBuyStrategy::Commit() {
    u16 ids[20];
    for (int i = 0; i < PickedCount(); i++) {
        ids[i] = mIds[mPicks[i]];
    }
    BuyItems(mOwner, mPicked, ids, mTotal);
}

const char* MenuShopBuyStrategy::ConfirmLabel(int index) {
    static const char* sLabels[3] = {gMsgShopBuy, gMsgShopBuyBulk, gMsgShopExplain};
    return sLabels[index];
}

u8 MenuShopBuyStrategy::MaxPicked() {
    return mMax;
}
