// The shop's sell menu (alone and client): the player's backpack items;
// sellable ones (kind flag 8) can be picked, a picked item can be put back,
// and their prices add up to the money gained. Selling sends the picked
// items' network IDs and the total. The list follows backpack changes.
#include "game/MenuShop.h"
#include "game/MenuBackpack.h"
#include "game/main/Pad.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
int DrawFullWidthNumber(s16 x, s16 y, int value); // draw a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EmitTexQuadCropped(u8* texture, s16 x, s16 y, int w, int h, int flags);
void EndPrims2D();
Item* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gItemPool[];
extern s16 gFontGlyphSize; // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern u8 kRectEquippedTag[];      // the "equipped" mark
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
extern TextColor gUnfocusedWindowColor; // mark colour, unfocused
extern TextColor gFocusedWindowColor; // mark colour, focused
extern TextColor gTextColorOrange; // picked item colour
extern TextColor gTextColorRoyalBlue; // "end" colour with a basket
}

Item* FindItem(u16 netId);                                         // (CItem)
void SortItems(ItemList* list);                              // (Item.cpp)
void SellItems(BackpackOwner* owner, u8 count, u16* netIds, int total); // CMyPlayer (placeholder)

class CMyPlayer {
public:
    int GetMoney();
};

// An item kind's static data (6 bytes; gItemKind in StateCC.h).
struct ItemPrice {
    /* 0x0 */ u16 mPrice;
    /* 0x2 */ u8 _2[4];
};
extern const ItemPrice gItemKind[];

extern const char* const gMsgBackpackEmpty;
extern const char* const gMsgShopSell;
extern const char* const gMsgShopSellBulk;
extern const char* const gMsgShopExplain;

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// The item text colour: normal while the frame has focus, greyed out
// otherwise.
static inline void SetItemColor(const MenuFrame* frame) {
    SetColor((frame->mFrameFlags & 1) ? gItemTextColor : gItemTextColorDim);
}

static inline u8 PadButton10Held(PlayerPad* pad) {
    return IsPadUsable(pad) ? (gPads[pad->mPort].mButtons >> 10) & 1 : 0;
}

class MenuShopSellStrategy : public MenuShopStrategy, public MyBackpackObserver {
public:
    MenuShopSellStrategy(Menu* menu, BackpackOwner* owner);

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual void UpdateMoney();
    virtual int ItemIdAt(int index) const;
    virtual void SetConfirmed();
    virtual u8 EndIndex();
    virtual void Setup();
    virtual void Pick(u8 index);
    virtual void Unpick();
    virtual int LastPickedId();
    virtual u8 PickedCount();
    virtual const char* PickedLine(u8 index);
    virtual bool CanPick(int index);
    virtual bool IsSpecial(int index);
    virtual void OnSpecial(int index);
    virtual void OnFull();
    virtual const char* ConfirmLabel(int index);
    virtual void Commit();

    virtual ~MenuShopSellStrategy();
    virtual void OnChanged();

    bool IsPicked(u8 index) const;
    bool Reselect(u16 index);

    /* 0x24 */ // MyBackpackObserver
    /* 0x28 */ Backpack* mBackpack;
    /* 0x2C */ s8 mPicked;
    /* 0x2E */ u16 mPickIds[10]; // network IDs
    /* 0x44 */ int mTotal;
    /* 0x48 */ u16 mSelected;    // item pool index, 0xFFFF: none
};

class MenuShopSell : public Menu {
public:
    MenuShopSell(BackpackOwner* owner, MenuStack* stack);
    virtual ~MenuShopSell() {}

    /* 0x10 */ MenuShopSellStrategy mStrategy;
};

MenuShopSell::MenuShopSell(BackpackOwner* owner, MenuStack* stack) : Menu(stack), mStrategy(this, owner) {
    MenuPoint pos(0x14, 0x8C);
    MenuGrid grid;
    grid.Set(owner->mBackpack->mList.mCount, 0xC, 1, 8, 0x14);
    grid.mWidth = 0x134;
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
    mStrategy.Init();
}

MenuShopSellStrategy::MenuShopSellStrategy(Menu* menu, BackpackOwner* owner) : MenuShopStrategy(menu, owner) {
    mSelected = 0xFFFF;
    mBackpack = owner->mBackpack;
    mOwner->SetObserver(this);
}

MenuShopSellStrategy::~MenuShopSellStrategy() {
    mOwner->mObserver = 0;
}

// The list size read through a getter (the add takes it second).
static inline u8 ItemCount(const ItemList& list) {
    return list.mCount;
}

void MenuShopSellStrategy::OnChanged() {
    ((MenuFrameRowCol*)mMenu->mFrame)->SetCount(ItemCount(mBackpack->mList) + (mConfirmed ? 1 : 0));
    if (mSelected != 0xFFFF) {
        Reselect(mSelected);
    }
}

int MenuShopSellStrategy::Input(int sel, PlayerPad* pad) {
    if (sel == EndIndex()) {
        mSelected = 0xFFFF;
    } else {
        mSelected = ((CItem*)ItemAt(&mBackpack->mList, sel))->mIndex;
    }
    if (PadButton10Held(pad)) {
        PlaySystemSound(0x10);
        SortItems(&mBackpack->mList);
        Reselect(mSelected);
    }
    return MenuShopStrategy::Input(sel, pad);
}

void MenuShopSellStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    frame->BeginText();
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    if (index < 0) {
        SetItemColor(frame);
        PrintfFontText(pos.x, pos.y, 0, gMsgBackpackEmpty);
        return;
    }
    if (index == ((MenuShopSellStrategy*)this)->EndIndex()) {
        if (!mConfirmed) {
            while (true) {
            }
        }
        if (((MenuShopSellStrategy*)this)->PickedCount()) {
            SetColor(gTextColorRoyalBlue);
        } else {
            SetColor(gItemTextColorDim);
        }
        PrintfFontText(pos.x, pos.y, 0, gMsgShopSellBulk);
        return;
    }
    Item* item = ItemAt(&mBackpack->mList, index);
    if (!item) {
        return;
    }
    if ((frame->mFrameFlags & 1) && ((MenuShopSellStrategy*)this)->CanPick(index)) {
        SetColor(gItemTextColor);
    } else {
        SetColor(gItemTextColorDim);
    }
    if (((MenuShopSellStrategy*)this)->IsPicked(index)) {
        SetColor(gTextColorOrange);
    }
    const char* name = item->GetName();
    int width = PrintfFontText(pos.x, pos.y, 0, name);
    u16 fontSize = frame->mFontSize;
    int priceWidth = 0;
    if (item->mFlags & 8) {
        priceWidth = DrawFullWidthNumber(pos.x + 0xFD, pos.y, gItemKind[item->mId].mPrice);
    }
    if (item->mState & 1) {
        s16 x = pos.x + width;
        s16 y = pos.y - (0x18 - fontSize) / 2;
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        int room = pos.x + 0xFD - priceWidth - x;
        EmitTexQuadCropped(kRectEquippedTag, x, y, (s16)(room > 0x38 ? 0x38 : room), 0x18, 0);
        EndPrims2D();
    }
}

u8 MenuShopSellStrategy::PickedCount() {
    return mPicked;
}

void MenuShopSellStrategy::UpdateMoney() {
    mMoney->Set(((CMyPlayer*)mOwner)->GetMoney(), ((CMyPlayer*)mOwner)->GetMoney() + mTotal);
}

int MenuShopSellStrategy::ItemIdAt(int index) const {
    Item* item = ItemAt(&mBackpack->mList, index);
    if (!item) {
        while (true) {
        }
    }
    return item->mId;
}

void MenuShopSellStrategy::SetConfirmed() {
    mConfirmed = 1;
    ((MenuFrameRowCol*)mMenu->mFrame)->SetCount(mBackpack->mList.mCount + 1);
}

u8 MenuShopSellStrategy::EndIndex() {
    return mBackpack->mList.mCount;
}

void MenuShopSellStrategy::Setup() {
    mPicked = 0;
    mTotal = 0;
}

void MenuShopSellStrategy::Pick(u8 index) {
    if (mPicked + 1 > 10) {
        while (true) {
        }
    }
    Item* item = ItemAt(&mBackpack->mList, index);
    mPickIds[mPicked] = item->mNetId;
    mTotal += gItemKind[item->mId].mPrice;
    mPicked++;
    UpdateMoney();
    UpdateLines();
}

void MenuShopSellStrategy::Unpick() {
    if (mPicked <= 0) {
        while (true) {
        }
    }
    mTotal -= gItemKind[FindItem(mPickIds[mPicked - 1])->mId].mPrice;
    mPicked--;
    UpdateMoney();
    UpdateLines();
}

int MenuShopSellStrategy::LastPickedId() {
    return FindItem(mPickIds[mPicked - 1])->mId;
}

void MenuShopSellStrategy::OnSpecial(int index) {
    if (mPicked <= 0) {
        while (true) {
        }
    }
    Item* item = ItemAt(&mBackpack->mList, index);
    int i;
    for (i = 0; i < mPicked; i++) {
        if (mPickIds[i] == item->mNetId) {
            break;
        }
    }
    if (i >= mPicked) {
        while (true) {
        }
    }
    for (int j = i; j < mPicked - 1; j++) {
        mPickIds[j] = mPickIds[j + 1];
    }
    mTotal -= gItemKind[item->mId].mPrice;
    mPicked--;
    UpdateMoney();
    UpdateLines();
}

void MenuShopSellStrategy::OnFull() {
    PlaySystemSound(0x11);
}

const char* MenuShopSellStrategy::PickedLine(u8 index) {
    return FindItem(mPickIds[index])->GetName();
}

bool MenuShopSellStrategy::IsPicked(u8 index) const {
    const u16 netId = ItemAt(&mBackpack->mList, index)->mNetId;
    for (int i = 0; i < mPicked; i++) {
        if (mPickIds[i] == netId) {
            return 1;
        }
    }
    return 0;
}

bool MenuShopSellStrategy::CanPick(int index) {
    Item* item = ItemAt(&mBackpack->mList, index);
    if (!item) {
        while (true) {
        }
    }
    if ((item->mFlags & 8) == 0) {
        return 0;
    }
    return IsPicked(index) == 0;
}

const char* MenuShopSellStrategy::ConfirmLabel(int index) {
    static const char* sLabels[3] = {gMsgShopSell, gMsgShopSellBulk, gMsgShopExplain};
    return sLabels[index];
}

void MenuShopSellStrategy::Commit() {
    SellItems(mOwner, mPicked, mPickIds, mTotal);
}

bool MenuShopSellStrategy::Reselect(u16 index) {
    Item* item = ObjArrayFindById(gItemPool, index);
    if (item) {
        MenuFrame* frame = mMenu->mFrame;
        frame->SetCursor(ItemListIndexOf(&mBackpack->mList, item));
        return 1;
    }
    return 0;
}

bool MenuShopSellStrategy::IsSpecial(int index) {
    return IsPicked(index);
}
