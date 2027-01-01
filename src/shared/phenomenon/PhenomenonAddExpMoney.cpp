// Gives a player experience and money (15% more money with weapon 0x2A).
// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonAddExpMoney::PhenomenonAddExpMoney(int exp, int money) : PhenomenonAddExp(exp) {
    mMoney = money;
}

void PhenomenonAddExpMoney::Apply(PhenomenonResult* out) {
    if (!(mTarget->mType == 0x8011 || mTarget->mType == 0x8014)) {
        HANG();
    }
    int money = mMoney;
    if (mTarget->GetWeapon() && mTarget->GetWeapon()->mItem == 0x2A) {
        money *= 1.15f;
    }
    PhenomenonAddExp::Apply(out);
    AddExpResult* result = (AddExpResult*)out;
    SAccountPlayer* player = AsAccountPlayer(mTarget);
    if (player) {
        player->AddMoney(money, 0);
        result->mMoney = money;
        result->mTotalMoney = player->GetMoney();
    } else {
        result->mMoney = 0;
        result->mTotalMoney = 0;
    }
}

PHENOMENON_DEFINE(PhenomenonAddExpMoney, 0x14)

u8 PhenomenonAddExpMoney::V14() {
    return 1;
}
