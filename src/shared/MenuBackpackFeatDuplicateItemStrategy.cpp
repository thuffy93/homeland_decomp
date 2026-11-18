// The backpack menu of the "duplicate item" feat (alone and client): only
// items with kind flag 8 can be chosen.
#include "game/MenuBackpack.h"

int DuplicateItem(BackpackOwner* owner, Item* item, Menu* menu); // CMyPlayer (placeholder)

class MenuBackpackFeatDuplicateItemStrategy : public MenuBackpackStrategy {
public:
    MenuBackpackFeatDuplicateItemStrategy(Menu* menu, BackpackOwner* owner) : MenuBackpackStrategy(menu, owner) {}
    virtual ~MenuBackpackFeatDuplicateItemStrategy() {}
    virtual bool CanChoose(int index) const;
    virtual int Choose(int index);
};

class MenuBackpackFeatDuplicateItem : public Menu {
public:
    MenuBackpackFeatDuplicateItem(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid);
    virtual ~MenuBackpackFeatDuplicateItem();

    /* 0x10 */ MenuBackpackFeatDuplicateItemStrategy mStrategy;
};

bool MenuBackpackFeatDuplicateItemStrategy::CanChoose(int index) const {
    Item* item = GetItem(index);
    if (!item) {
        while (true) {
        }
    }
    return (item->mFlags >> 3) & 1;
}

int MenuBackpackFeatDuplicateItemStrategy::Choose(int index) {
    Item* item = GetItem(index);
    if (!item) {
        while (true) {
        }
    }
    return DuplicateItem(mOwner, item, mMenu);
}

MenuBackpackFeatDuplicateItem::MenuBackpackFeatDuplicateItem(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack,
                                                       const MenuGrid* grid)
    : Menu(stack), mStrategy(this, owner) {
    mFrame = new MenuFrameScroll(pos, grid, this, &mStrategy);
    Show();
    mFrame->mOpenTimer = 4;
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0x104, height);
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

MenuBackpackFeatDuplicateItem::~MenuBackpackFeatDuplicateItem() {}
