// A creature gains experience and/or money (alone and client): shows how
// much above it as it starts.
// NONMATCHING: ShowMessage (83%): the original tests a cached copy of mExp
// but reloads it for the format arguments; mwcc here keeps one register.
#include "game/StateCC.h"

extern "C" {
int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
extern const char* const gMsgAddExp;             // placeholder names
extern const char* const gMsgAddMoney;
extern const char* const gMsgAddExpMoney;
extern const char* const gMsgAddExpMoneyWide; // experience of 100 or more
}

class MotionStateCCPhAddExpMoney : public MotionStateCCMES {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x98 */ int mExp;
    /* 0x9C */ int mMoney;
};

void MotionStateCCPhAddExpMoney::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    ShowMessage(owner);
}

void MotionStateCCPhAddExpMoney::ShowMessage(CCreature* owner) {
    char text[0x40];
    text[0] = 0;
    int exp = mExp;
    if (exp != 0 || mMoney != 0) {
        if (exp > 0 && mMoney == 0) {
            ItemFormat(text, 0x40, gMsgAddExp, mExp);
        } else if (exp == 0 && mMoney > 0) {
            ItemFormat(text, 0x40, gMsgAddMoney, mMoney);
        } else if (exp > 0 && mMoney > 0) {
            if (exp < 100) {
                ItemFormat(text, 0x40, gMsgAddExpMoney, mMoney, mExp);
            } else {
                ItemFormat(text, 0x40, gMsgAddExpMoneyWide, mMoney, mExp);
            }
        }
    }
    if (text[0]) {
        FloatText* ft = &owner->mFloatText;
        ft->ShowColored(text, gFloatTextColor);
    }
}

int MotionStateCCPhAddExpMoney::GetId() {
    return 0x66;
}
