#ifndef GAME_MENUNUMBER_H
#define GAME_MENUNUMBER_H

#include "types.h"
#include "game/MenuMoney.h"

class MenuNumber;

// How a number menu looks, its range and what it calls back. Placeholder
// names.
struct NumberSpec {
    /* 0x00 */ u16 mFontSize;
    /* 0x02 */ u16 mWidth; // in digits
    /* 0x04 */ int mMin;
    /* 0x08 */ int mMax;
    /* 0x0C */ int mValue;
    /* 0x10 */ int mDigits;
    /* 0x14 */ int (*mOnOk)(MenuNumber* menu, CMyPlayer* p);
    /* 0x18 */ int (*mOnCancel)(Menu* menu, CMyPlayer* p);
};

// A menu for typing a signed number a digit at a time
// (MenuNumber_Strategy.cpp). Placeholder names.
class MenuNumber : public Menu {
public:
    class Strategy : public MenuStrategy {
    public:
        Strategy(void* user, const NumberSpec* spec, MenuNumber* menu);
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
        virtual int Close();

        /* 0x08 */ void* mUser;
        /* 0x0C */ MenuNumber* mMenu;
        /* 0x10 */ NumberInput mInput;
        /* 0x24 */ u16 mFontSize;
        /* 0x26 */ u16 mWidth;
        /* 0x28 */ int (*mOnOk)(MenuNumber* menu, CMyPlayer* p);
        /* 0x2C */ int (*mOnCancel)(Menu* menu, CMyPlayer* p);
    };

    MenuNumber(const MenuPoint& pos, void* user, MenuStack* stack, const NumberSpec* spec);
    virtual ~MenuNumber();

    /* 0x10 */ Strategy mStrategy; // its mInput.mValue (+0x20) is the number
};

#endif
