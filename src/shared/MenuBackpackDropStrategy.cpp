// The backpack menu for dropping an item (alone and client): only items
// with kind flag 4 can be chosen; the choice (or -1 when cancelled, if the
// menu allows cancelling) goes to the host as message 0x12B.
// NONMATCHING: Choose (94.7%): the original sets the -1 item ID before the
// test, with a single if/else.
#include "game/MenuBackpack.h"
#include "game/NetMsg.h"

extern "C" Item* fn_3_1DD8(const ItemList* list, int index); // item by list position

class MenuBackpackDropStrategy : public MenuBackpackStrategy {
public:
    MenuBackpackDropStrategy(Menu* menu, BackpackOwner* owner, s8 canCancel);
    virtual ~MenuBackpackDropStrategy() {}
    virtual bool CanChoose(int index) const;
    virtual int Choose(int index);
    virtual int Cancel();
    virtual int Close();

    /* 0x24 */ s8 mCanCancel;
};

class MenuBackpackDrop : public Menu {
public:
    MenuBackpackDrop(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid,
                     s8 canCancel);
    virtual ~MenuBackpackDrop();

    /* 0x10 */ MenuBackpackDropStrategy mStrategy;
};

MenuBackpackDrop::MenuBackpackDrop(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack,
                                   const MenuGrid* grid, s8 canCancel)
    : Menu(stack), mStrategy(this, owner, canCancel) {
    mFrame = new MenuFrameScroll(pos, grid, this, &mStrategy);
    Show();
    mFrame->mOpenTimer = 4;
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0x104, height);
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

MenuBackpackDropStrategy::MenuBackpackDropStrategy(Menu* menu, BackpackOwner* owner, s8 canCancel)
    : MenuBackpackStrategy(menu, owner) {
    mCanCancel = canCancel;
}

bool MenuBackpackDropStrategy::CanChoose(int index) const {
    return (fn_3_1DD8(&mOwner->mBackpack->mList, index)->mFlags >> 2) & 1;
}

// Tells the host which item to drop (-1: none).
static inline void SendDrop(u16 id, int index, u16 netId) {
    if (NetMsgBegin(0x12B)) {
        NetMsgWriteU16(id);
        NetMsgWriteS32(index);
        NetMsgWriteU16(netId);
        NetMsgEnd();
    }
}

int MenuBackpackDropStrategy::Choose(int index) {
    int netId;
    if (mResult == -1) {
        index = -1;
        netId = -1;
    } else {
        netId = fn_3_1DD8(&mOwner->mBackpack->mList, index)->mNetId;
    }
    SendDrop(mOwner->mId, index, netId);
    return 1;
}

int MenuBackpackDropStrategy::Cancel() {
    if (mCanCancel) {
        return Choose(-1);
    }
    return 0;
}

int MenuBackpackDropStrategy::Close() {
    mResult = -1;
    return Cancel();
}

MenuBackpackDrop::~MenuBackpackDrop() {}
