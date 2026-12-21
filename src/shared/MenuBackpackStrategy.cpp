// The backpack menu and its strategy (alone and client).
// NONMATCHING: DrawItem (99.6%): this and index take r27/r31 the wrong way
// round (both have 19 neighbours, so index, the higher vreg, is coloured
// first), and the mark's room takes r28 instead of index's r27. Tried a
// self copy, an index copy, w/room declared earlier, autowrap --pairs.
#ifdef MODULE_ALONE
#define fn_3_2C5B0 fn_2_47C80 // link-all: the alone names
#define fn_3_2D0CC fn_2_4879C
#endif
#include "game/MenuBackpack.h"
#include "game/main/Pad.h"
#include "game/NetMsg.h"

extern "C" {

u8 fn_3_2C5B0(BackpackOwner* owner, int* slot, Item* item); // equipped in slot
u8 fn_3_2D0CC(BackpackOwner* owner);                 // money shown separately
int UseBackpackItem(BackpackOwner* owner, Menu* menu, Item* item);
Item* fn_8001983C(void* objects, u16 id);            // object by ID (main.dol)
Menu* MenuAtOffset(MenuStack* stack, Menu* menu, int offset); // (main.dol)
void CloseMenusFrom(MenuStack* stack, Menu* menu);              // (main.dol)
u8 fn_8000FA7C(MenuFrame* frame);                    // (main.dol)
void Setup2DTexturedTinted();
void fn_8002FAA4(int a, int b, TextColor color);
void EmitTexQuadCropped(u8* texture, s16 x, s16 y, int w, int h, int flags);
void EndPrims2D();
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
long labs(long n);
extern u8 gItemPool[];
extern u8 lbl_800F45A8[];         // the "equipped" mark
extern TextColor lbl_804D919C;    // item colour
extern TextColor lbl_804D91A0;    // greyed-out item colour
extern TextColor lbl_804D91A4;    // mark colour, unfocused
extern TextColor lbl_804D5400;    // mark colour, focused
}

extern const char* const gMsgBackpackButtons; // the X-button caption
extern const char* const gMsgBackpackEmpty;   // shown when there are no items

extern const u8 kBackpackCaptionHidden;
const u8 kBackpackCaptionHidden = 0x20;
extern const u8 kBackpackCaptionClosed;
const u8 kBackpackCaptionClosed = 0x40;

MenuBackpack::MenuBackpack(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid)
    : Menu(stack), mStrategy(this, owner) {
    mFrame = new MenuFrameScroll(pos, grid, this, &mStrategy);
    Show();
    mFrame->mOpenTimer = 4;
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0x104, height);
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

MenuBackpackStrategy::MenuBackpackStrategy(Menu* menu, BackpackOwner* owner) {
    mMenu = menu;
    mOwner = owner;
    mBackpack = owner->mBackpack;
    mOwner->SetObserver(this);
    mSelected = 0xFFFF;
    mCaption = new FrameAttachmentCaption(0x24, 0x184, "", menu);
    mCaption->mFlags |= kBackpackCaptionHidden;
    mButtonCaption = new FrameXButtonCaption(0, 0, gMsgBackpackButtons, menu);
    mButtonCaption->mFlags |= kBackpackCaptionHidden;
}

MenuBackpackStrategy::~MenuBackpackStrategy() {
    mOwner->mObserver = 0;
    mCaption->mFlags |= kBackpackCaptionClosed;
    mButtonCaption->mFlags |= kBackpackCaptionClosed;
}

void MenuBackpackStrategy::OnChanged() {
    MenuFrameRowCol* frame = (MenuFrameRowCol*)mMenu->mFrame;
    frame->SetCount(Count());
    if (mSelected != 0xFFFF && !Reselect(mSelected)) {
        Menu* next = MenuAtOffset(mMenu->mStack, mMenu, 1);
        if (next) {
            CloseMenusFrom(mMenu->mStack, next);
        }
    }
}

// Asks the host to sort the backpack.
static inline void SendSort(u16 id) {
    if (NetMsgBegin(0x10D)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
}

static inline u8 PadButton10Held(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> 10) & 1 : 0;
}

int MenuBackpackStrategy::Input(int sel, PlayerPad* pad) {
    MenuFrameRowCol* frame = (MenuFrameRowCol*)mMenu->mFrame;
    frame->SetCount(Count());
    mButtonCaption->Move(mMenu->mFrame->mRight + 0x10, mMenu->mFrame->mBottom - 0x24);
    if (frame->mOpenTimer == 0) {
        mCaption->mFlags &= ~0x20;
        mButtonCaption->mFlags &= ~0x20;
    }
    Item* item = GetItem(sel);
    if (item) {
        mSelected = ((CItem*)item)->mIndex;
    } else {
        mSelected = 0xFFFF;
        mCaption->mFlags |= kBackpackCaptionHidden;
    }
    ShowCaption(item);
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        if (CanChoose(sel)) {
            fn_80029D18(0x10);
            return Choose(sel);
        }
        fn_80029D18(0x12);
        return 0;
    } else if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        mResult = -1;
        return Cancel();
    } else if (PadButton10Held(pad)) {
        fn_80029D18(0x10);
        SendSort(mOwner->mId);
    }
    return 0;
}

int MenuBackpackStrategy::Cancel() {
    return 1;
}

void MenuBackpackStrategy::ShowCaption(Item* item) {
    if (item) {
        mCaption->SetCode((int)ItemDescription(item->mId));
    } else {
        mCaption->SetCode((int)"");
    }
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// The item text colour, by focus. Nested one inline deeper than SetColor so
// its colour copy sits lowest on the stack, as in the original.
static inline void SetItemColor(const MenuFrame* frame) {
    SetColor((frame->mFrameFlags & 1) ? lbl_804D919C : lbl_804D91A0);
}

void MenuBackpackStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index < 0) {
        SetItemColor(frame);
        PrintfFontText(pos.x, pos.y, 0, gMsgBackpackEmpty);
        return;
    }
    Item* item = GetItem(index);
    if (!item) {
        return;
    }
    if ((frame->mFrameFlags & 1) && CanChoose(index)) {
        SetColor(lbl_804D919C);
    } else {
        SetColor(lbl_804D91A0);
    }
    const char* name = item->GetName();
    int width = PrintfFontText(pos.x, pos.y, 0, name);
    u16 fontSize = frame->mFontSize;
    if (item->mState & 1) {
        s16 x = pos.x + width;
        s16 y = pos.y - (0x18 - fontSize) / 2;
        s16 room = frame->mRight - 8 - x;
        if (fn_8000FA7C(frame)) {
            room -= 0x10;
        }
        int w = room > 0x38 ? 0x38 : room;
        Setup2DTexturedTinted();
        fn_8002FAA4(1, 3, (frame->mFrameFlags & 1) ? lbl_804D5400 : lbl_804D91A4);
        EmitTexQuadCropped(lbl_800F45A8, x, y, w, 0x18, 0);
        EndPrims2D();
        frame->BeginText();
    }
}

bool MenuBackpackStrategy::CanChoose(int index) const {
    Item* item = GetItem(index);
    if (!item) {
        return 0;
    }
    bool free = true;
    for (int i = 0; i < 7; i++) {
        int slot = i;
        if (fn_3_2C5B0(mOwner, &slot, item)) {
            free = false;
            break;
        }
    }
    return !free;
}

int MenuBackpackStrategy::Choose(int index) {
    Item* item = GetItem(index);
    if (!item) {
        while (true) {
        }
    }
    return UseBackpackItem(mOwner, mMenu, item);
}

bool MenuBackpackStrategy::Reselect(u16 index) {
    Item* item = fn_8001983C(gItemPool, index);
    MenuFrame* frame = mMenu->mFrame;
    if (item) {
        frame->SetCursor(IndexOf(item));
        return 1;
    }
    return 0;
}

Item* MenuBackpackStrategy::GetItem(int index) const {
    if (fn_3_2D0CC(mOwner) && index >= MoneyIndex()) {
        index++;
    }
    return ItemAt(&mOwner->mBackpack->mList, index);
}

int MenuBackpackStrategy::Count() {
    int count = mOwner->mBackpack->mList.mCount;
    if (fn_3_2D0CC(mOwner) && MoneyIndex() >= 0) {
        count = count > 0 ? count - 1 : 0;
    }
    return count;
}

// A tiny wrapper around the list lookup: the original's call result goes
// straight to r31 (found by decomp-permuter).
static inline int ListIndexOfItem(ItemList* list, Item* item) {
    return ItemListIndexOf(list, item);
}

int MenuBackpackStrategy::IndexOf(Item* item) {
    int index = ListIndexOfItem(&mOwner->mBackpack->mList, item);
    if (fn_3_2D0CC(mOwner)) {
        if (index > MoneyIndex()) {
            index--;
        } else if (index == MoneyIndex()) {
            return 0;
        }
    }
    return index;
}

int MenuBackpackStrategy::MoneyIndex() const {
    return ListIndexOf(&mOwner->mBackpack->mList, 0x77, 0);
}

MenuBackpack::~MenuBackpack() {}
