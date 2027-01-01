// The item keeper's valuables menu (alone and client): lists the valuables
// marked as kept in a copy of the keeper's table; the choice (or 0 when
// cancelled) goes to the host as message 0x12A.
#include "game/MenuBackpack.h"
#include "game/main/Pad.h"
#include "game/NetMsg.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
}

// An item kind's static data (6 bytes; gItemKind in StateCC.h).
struct ItemKindData {
    /* 0x0 */ u8 _0[4];
    /* 0x4 */ u16 mFlags; // 0x80: a valuable
};
extern const ItemKindData gItemKind[];

extern const char* const gMsgBackpackEmpty;

extern const u8 kKeeperCaptionHidden;
const u8 kKeeperCaptionHidden = 0x20;
extern const u8 kKeeperCaptionClosed;
const u8 kKeeperCaptionClosed = 0x40;

class MenuItemKeeperValuablesStrategy : public MenuStrategy, public MyBackpackObserver {
public:
    MenuItemKeeperValuablesStrategy(Menu* menu, BackpackOwner* owner, const u8* kept);

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();

    virtual ~MenuItemKeeperValuablesStrategy(); // slot 0x24
    virtual void OnChanged();                   // slot 0x28
    virtual int Choose(int index);              // slot 0x2C

    void ShowCaption(int index);
    u16 KeptId(int index) const;
    int Count();

    /* 0x00C */ u8 mKept[0xFB]; // per valuable (item IDs 0x77 on); 2: kept
    /* 0x108 */ Menu* mMenu;
    /* 0x10C */ BackpackOwner* mOwner;
    /* 0x110 */ u16 mSelected;
    /* 0x114 */ FrameAttachmentCaption* mCaption;
};

class MenuItemKeeperValuables : public Menu {
public:
    MenuItemKeeperValuables(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid,
                            const u8* kept);
    virtual ~MenuItemKeeperValuables() {}

    /* 0x010 */ MenuItemKeeperValuablesStrategy mStrategy;
};

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);

MenuItemKeeperValuables::MenuItemKeeperValuables(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack,
                                                 const MenuGrid* grid, const u8* kept)
    : Menu(stack), mStrategy(this, owner, kept) {
    mFrame = new MenuFrameScroll(pos, grid, this, &mStrategy);
    Show();
    mFrame->mOpenTimer = 4;
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0x104, height);
}

MenuItemKeeperValuablesStrategy::MenuItemKeeperValuablesStrategy(Menu* menu, BackpackOwner* owner, const u8* kept) {
    mMenu = menu;
    mOwner = owner;
    mOwner->SetObserver(this);
    mSelected = 0xFFFF;
    mCaption = new FrameAttachmentCaption(0x24, 0x184, "", menu);
    mCaption->mFlags |= kKeeperCaptionHidden;
    memcpy(mKept, kept, sizeof(mKept));
}

MenuItemKeeperValuablesStrategy::~MenuItemKeeperValuablesStrategy() {
    mOwner->mObserver = 0;
    mCaption->mFlags |= kKeeperCaptionClosed;
}

void MenuItemKeeperValuablesStrategy::OnChanged() {}

int MenuItemKeeperValuablesStrategy::Input(int sel, PlayerPad* pad) {
    MenuFrameRowCol* frame = (MenuFrameRowCol*)mMenu->mFrame;
    frame->SetCount(Count());
    if (frame->mOpenTimer == 0) {
        mCaption->mFlags &= ~0x20;
    }
    ShowCaption(sel);
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        PlaySystemSound(0x10);
        return Choose(sel);
    } else if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        return Choose(sel);
    }
    return 0;
}

void MenuItemKeeperValuablesStrategy::ShowCaption(int index) {
    u16 id = KeptId(index);
    if (!id) {
        mCaption->mFlags &= ~0x20;
        mCaption->SetCode((int)ItemDescription(id));
    } else {
        mCaption->mFlags |= kKeeperCaptionHidden;
    }
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

void MenuItemKeeperValuablesStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index < 0) {
        SetColor((frame->mFrameFlags & 1) ? gItemTextColor : gItemTextColorDim);
        PrintfFontText(pos.x, pos.y, 0, gMsgBackpackEmpty);
        return;
    }
    u16 id = KeptId(index);
    if (!id) {
        return;
    }
    if (frame->mFrameFlags & 1) {
        GXSetChanMatColor(4, gItemTextColor);
    } else {
        GXSetChanMatColor(4, gItemTextColorDim);
    }
    PrintfFontText(pos.x, pos.y, 0, gItemNames[id]);
}

// Tells the host which valuable to take back (0: none).
static inline void SendKept(u16 owner, u16 id) {
    if (NetMsgBegin(0x12A)) {
        NetMsgWriteU16(owner);
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
}

int MenuItemKeeperValuablesStrategy::Choose(int index) {
    u16 id = 0;
    if (mResult != -1) {
        id = KeptId(index);
    }
    SendKept(mOwner->mId, id);
    return 1;
}

u16 MenuItemKeeperValuablesStrategy::KeptId(int index) const {
    int id;
    int n = 0;
    for (int i = 0; i < 0xFB; i++) {
        id = 0x77 + i;
        if ((gItemKind[id].mFlags & 0x80) && (mKept[i] & 2)) {
            if (n == index) {
                return id;
            }
            n++;
        }
    }
    return 0;
}

int MenuItemKeeperValuablesStrategy::Count() {
    int n = 0;
    for (int i = 0; i < 0xFB; i++) {
        int id = 0x77 + i;
        if ((gItemKind[id].mFlags & 0x80) && (mKept[i] & 2)) {
            n++;
        }
    }
    return n;
}

int MenuItemKeeperValuablesStrategy::Close() {
    mResult = -1;
    return Choose(-1);
}

