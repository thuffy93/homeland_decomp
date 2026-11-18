// The backpack menu of the "imbibe item" feat (alone and client): only
// items with kind flag 4 can be chosen.
#include "game/MenuBackpack.h"

int ImbibeItem(BackpackOwner* owner, Item* item); // CMyPlayer (placeholder)

class MenuBackpackFeatImbibeItemStrategy : public MenuBackpackStrategy {
public:
    MenuBackpackFeatImbibeItemStrategy(Menu* menu, BackpackOwner* owner) : MenuBackpackStrategy(menu, owner) {}
    virtual ~MenuBackpackFeatImbibeItemStrategy() {}
    virtual bool CanChoose(int index) const;
    virtual int Choose(int index);
};

class MenuBackpackFeatImbibeItem : public Menu {
public:
    MenuBackpackFeatImbibeItem(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid);
    virtual ~MenuBackpackFeatImbibeItem();

    /* 0x10 */ MenuBackpackFeatImbibeItemStrategy mStrategy;
};

bool MenuBackpackFeatImbibeItemStrategy::CanChoose(int index) const {
    Item* item = GetItem(index);
    if (!item) {
        while (true) {
        }
    }
    return (item->mFlags >> 2) & 1;
}

int MenuBackpackFeatImbibeItemStrategy::Choose(int index) {
    Item* item = GetItem(index);
    if (!item) {
        while (true) {
        }
    }
    return ImbibeItem(mOwner, item);
}

MenuBackpackFeatImbibeItem::MenuBackpackFeatImbibeItem(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack,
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

MenuBackpackFeatImbibeItem::~MenuBackpackFeatImbibeItem() {}
