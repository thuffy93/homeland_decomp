#ifndef GAME_MENUBACKPACK_H
#define GAME_MENUBACKPACK_H

// The backpack menus (MenuBackpackStrategy.cpp and the
// MenuBackpack*Strategy subclasses). Placeholder names.

#include "game/RelMenu.h"
#include "game/Item.h"

extern "C" long labs(long n);

class MyBackpackObserver;

// The items in a backpack (main list at Backpack+0x18).
struct ItemList {
    /* 0x0 */ u8 _0[5];
    /* 0x5 */ u8 mCount;
};

Item* ItemAt(const ItemList* list, int index); // item by list position (Item.cpp)
const char* ItemDescription(int id);            // (Item.cpp)

struct Backpack {
    /* 0x00 */ u8 _0[0x18];
    /* 0x18 */ ItemList mList;
};

// The player as the backpack menus see it (CMyPlayer).
struct BackpackOwner {
    /* 0x000 */ u16 mId;
    /* 0x002 */ u8 _2[0x6F0 - 2];
    /* 0x6F0 */ Backpack* mBackpack;
    /* 0x6F4 */ u8 _6F4[0x718 - 0x6F4];
    /* 0x718 */ MyBackpackObserver* mObserver; // told when the backpack changes

    void SetObserver(MyBackpackObserver* observer) {
        if (observer && mObserver) {
            while (true) {
            }
        }
        mObserver = observer;
    }
};

// Told when the player's backpack changes.
class MyBackpackObserver {
public:
    virtual ~MyBackpackObserver() = 0;
    virtual void OnChanged() = 0;
};

inline MyBackpackObserver::~MyBackpackObserver() {}


// The pad handling and drawing of a backpack menu: one line per item (the
// money entry hidden while it is shown elsewhere), the selected item's
// description in a caption, and an "equipped" mark.
class MenuBackpackStrategy : public MenuStrategy, public MyBackpackObserver {
public:
    MenuBackpackStrategy(Menu* menu, BackpackOwner* owner);

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    virtual ~MenuBackpackStrategy();               // slot 0x24
    virtual void OnChanged();                      // slot 0x28
    virtual bool CanChoose(int index) const;       // slot 0x2C
    virtual int Choose(int index);                 // slot 0x30
    virtual int Cancel();                          // slot 0x34
    virtual Item* GetItem(int index) const;        // slot 0x38
    virtual int Count() const;                     // slot 0x3C
    virtual int IndexOf(Item* item) const;         // slot 0x40

    void ShowCaption(Item* item);
    bool Reselect(u16 index);
    int MoneyIndex() const;

    /* 0x0C */ Menu* mMenu;
    /* 0x10 */ BackpackOwner* mOwner;
    /* 0x14 */ Backpack* mBackpack;
    /* 0x18 */ u16 mSelected; // item pool index, 0xFFFF: none
    /* 0x1C */ FrameAttachmentCaption* mCaption;
    /* 0x20 */ FrameXButtonCaption* mButtonCaption;
};

// The backpack menu.
class MenuBackpack : public Menu {
public:
    MenuBackpack(const MenuPoint& pos, BackpackOwner* owner, MenuStack* stack, const MenuGrid* grid);
    virtual ~MenuBackpack();

    /* 0x10 */ MenuBackpackStrategy mStrategy;
};

#endif
