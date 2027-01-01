// Money (alone and client).
#include "game/Item.h"
#include "game/R3Text.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" void FormatFullWidthNumber(int value, char* out); // number with separators (main.dol), placeholder

static char sName[256];

CMoneyItem::CMoneyItem(u16 netId, int id) : CToolItem(netId, id) {
    mKind = 1;
    mAmount = 0;
    mShown = mAmount;
    mDelay = 0;
}

CMoneyItem::~CMoneyItem() {}

void CMoneyItem::SetAmount(int amount) {
    mAmount = amount;
    if (mAmount < 0) {
        mAmount = 0;
    } else if (mAmount > 99999) {
        mAmount = 99999;
    }
}

void CMoneyItem::Set(int amount, s16 delay) {
    SetAmount(amount);
    mDelay = delay;
}

int CMoneyItem::GetAmount() {
    return mAmount;
}

void CMoneyItem::Tick() {
    if (mDelay <= 0) {
        mShown = mAmount;
    }
    if (mDelay > 0) {
        mDelay--;
    }
}

const char* CMoneyItem::GetName() {
    char number[32];
    FormatFullWidthNumber(mShown, number);
    sprintf(sName, R3_TEXT("%s：%sボル", "%s: %s boru"), gItemNames[mId], number);
    return sName;
}
