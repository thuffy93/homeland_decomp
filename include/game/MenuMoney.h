#ifndef GAME_MENUMONEY_H
#define GAME_MENUMONEY_H

#include "types.h"
#include "game/RelMenu.h"

class MenuMoney;
class CMyPlayer;

// How a money menu looks and what it calls back. Placeholder names.
struct MoneySpec {
    /* 0x0 */ u16 mDigitSize;  // the digits' size in pixels
    /* 0x2 */ u16 mDigitCount;
    /* 0x4 */ int (*mOnOk)(MenuMoney* menu, CMyPlayer* p);
    /* 0x8 */ int (*mOnCancel)();
};

// A number typed a digit at a time, kept in [mMin, mMax]
// (MenuNumber_Strategy.cpp).
struct NumberInput {
    /* 0x00 */ int mValue;
    /* 0x04 */ int mMin;
    /* 0x08 */ int mMax;
    /* 0x0C */ u32 mCount;  // digits
    /* 0x10 */ int mCursor; // the digit edited (0: the units)
};
extern "C" {
void InitNumberInput(NumberInput* in, int min, int max, int value, int count); // sets it up
void UpdateNumberInput(NumberInput* in, struct PlayerPad* pad);                  // a frame of input
}

// A menu for typing an amount of money, a digit at a time
// (MenuMoney_Strategy.cpp). Placeholder names.
class MenuMoney : public Menu {
public:
    class Strategy : public MenuStrategy {
    public:
        Strategy(void* user, const MoneySpec* spec, MenuMoney* menu, int a, int money); // fn_3_6F9BC
        virtual int Input(int sel, PlayerPad* pad);                                    // fn_3_6FA5C
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const; // fn_3_6FB80
        virtual int Close();                                                            // fn_3_6FD54

        /* 0x08 */ void* mUser;
        /* 0x0C */ MenuMoney* mMenu;
        /* 0x10 */ NumberInput mInput;
        /* 0x24 */ u16 mDigitSize;
        /* 0x26 */ u16 mDigitCount;
        /* 0x28 */ int (*mOnOk)(MenuMoney* menu, CMyPlayer* p);
        /* 0x2C */ int (*mOnCancel)(MenuMoney* menu, void* user);
    };

    MenuMoney(const MenuPoint& pos, void* user, void* stack, MoneySpec* spec, int a, int money);
    virtual ~MenuMoney();

    /* 0x10 */ Strategy mStrategy; // its mInput.mValue (+0x20) is the amount
};

#endif
