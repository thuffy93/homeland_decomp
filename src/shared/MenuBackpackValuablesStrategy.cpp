// The valuables page of the backpack (alone and client): the player's
// valuables instead of the items; choosing one (or cancelling, as -1) is
// sent to the host (message 0x129).
// NONMATCHING: Count and IndexOf (81.7%): the original loads the owner
// after saving the link register (prologue scheduling, as in CItem).
#include "game/MenuBackpack.h"
#include "game/NetMsg.h"

extern "C" {
Item* fn_3_1DFC(const ItemList* list, int index);  // valuable by position
int fn_3_2054(const ItemList* list);               // number of valuables
int fn_3_1F50(const ItemList* list, Item* item);   // position of a valuable
}

class MenuBackpackValuablesStrategy : public MenuBackpackStrategy {
public:
    MenuBackpackValuablesStrategy(Menu* menu, BackpackOwner* owner);
    virtual ~MenuBackpackValuablesStrategy() {}
    virtual bool CanChoose(int index) const;
    virtual int Choose(int index);
    virtual int Cancel();
    virtual Item* GetItem(int index) const;
    virtual int Count() const;
    virtual int IndexOf(Item* item) const;
    virtual int Close();
};

class MenuBackpackValuables : public Menu {
public:
    MenuBackpackValuables(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid);
    virtual ~MenuBackpackValuables();

    /* 0x10 */ MenuBackpackValuablesStrategy mStrategy;
};

MenuBackpackValuables::MenuBackpackValuables(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack,
                                             const MenuGrid* grid)
    : Menu(stack), mStrategy(this, owner) {
    mFrame = new MenuFrameScroll(pos, grid, this, &mStrategy);
    Show();
    mFrame->mOpenTimer = 4;
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0x104, height);
}

MenuBackpackValuablesStrategy::MenuBackpackValuablesStrategy(Menu* menu, BackpackOwner* owner)
    : MenuBackpackStrategy(menu, owner) {}

bool MenuBackpackValuablesStrategy::CanChoose(int index) const {
    return 1;
}

int MenuBackpackValuablesStrategy::Choose(int index) {
    if (mResult == -1) {
        index = -1;
    }
    u16 id = mOwner->mId;
    if (NetMsgBegin(0x129)) {
        NetMsgWriteU16(id);
        NetMsgWriteS32(index);
        NetMsgEnd();
    }
    return 1;
}

int MenuBackpackValuablesStrategy::Cancel() {
    return Choose(-1);
}

Item* MenuBackpackValuablesStrategy::GetItem(int index) const {
    return fn_3_1DFC(&mOwner->mBackpack->mList, index);
}

int MenuBackpackValuablesStrategy::Count() const {
    return fn_3_2054(&mOwner->mBackpack->mList);
}

int MenuBackpackValuablesStrategy::IndexOf(Item* item) const {
    return fn_3_1F50(&mOwner->mBackpack->mList, item);
}

int MenuBackpackValuablesStrategy::Close() {
    mResult = -1;
    return Cancel();
}

MenuBackpackValuables::~MenuBackpackValuables() {}
