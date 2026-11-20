// Money: a tool item holding an amount of 0-99999. Placeholder names.
#include "game/SItem.h"

SMoneyItem::SMoneyItem(int id) : SToolItem(id) {
    mKind = 1;
    mAmount = 0;
}

SMoneyItem::~SMoneyItem() {}

int SMoneyItem::SetAmount(int amount) {
    mAmount = amount;
    int rest = 0;
    if (mAmount < 0) {
        rest = mAmount;
        mAmount = 0;
    } else if (mAmount > 99999) {
        rest = mAmount - 99999;
        mAmount = 99999;
    }
    return rest;
}

int SMoneyItem::AddAmount(int amount) {
    return SetAmount(mAmount + amount);
}
