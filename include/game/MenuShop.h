#ifndef GAME_MENUSHOP_H
#define GAME_MENUSHOP_H

// The shop menus (MenuShopStrategy.cpp and the buy/sell subclasses).
// Placeholder names for the virtuals the subclasses implement.

#include "game/RelMenu.h"

class BackpackOwner;

// The pad handling of a shop menu: items are picked into a basket (shown
// in a list window beside the money window); the "end" entry opens the
// buy/sell confirmation.
class MenuShopStrategy : public MenuStrategy {
public:
    MenuShopStrategy(Menu* menu, BackpackOwner* owner);
    ~MenuShopStrategy();
    void Init();

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();

    virtual void UpdateMoney() = 0;                 // slot 0x14
    virtual int ItemIdAt(int index) = 0;            // slot 0x18
    virtual void SetConfirmed();                    // slot 0x1C
    virtual u8 EndIndex() = 0;                      // slot 0x20
    virtual void Setup() = 0;                       // slot 0x24
    virtual u8 MaxPicked();                         // slot 0x28
    virtual void Pick(u8 index) = 0;                // slot 0x2C
    virtual void Unpick() = 0;                      // slot 0x30
    virtual int LastPickedId() = 0;                 // slot 0x34
    virtual u8 PickedCount() = 0;                   // slot 0x38
    virtual const char* PickedLine(u8 index) = 0;   // slot 0x3C
    virtual bool CanPick(int index);                // slot 0x40
    virtual bool IsSpecial(int index);              // slot 0x44
    virtual void OnSpecial(int index) = 0;          // slot 0x48
    virtual void OnFull() = 0;                      // slot 0x4C
    virtual const char* ConfirmLabel(int index) = 0; // slot 0x50
    virtual void Commit() = 0;                      // slot 0x54

    void UpdateLines();
    void ShowCaption(int sel);
    void Confirm();

    /* 0x08 */ Menu* mMenu;
    /* 0x0C */ BackpackOwner* mOwner;
    /* 0x10 */ FrameMenuShopMoney* mMoney;
    /* 0x14 */ FrameTextArray* mLines;
    /* 0x18 */ s8 mShowCaption;
    /* 0x1C */ FrameText* mCaption;
    /* 0x20 */ u8 _20[2];
    /* 0x22 */ u8 mConfirmed;
};

// The buy/sell confirmation menu.
class MenuShopVariable : public MenuScrollVariable {
public:
    MenuShopVariable(const MenuPoint& pos, MenuShopStrategy* shop, MenuStack* stack, const Desc* desc);
    virtual ~MenuShopVariable() {}
    virtual void Update();

    /* 0x28 */ MenuShopStrategy* mShop;
    /* 0x2C */ u8 _2C[4];
};

#endif
