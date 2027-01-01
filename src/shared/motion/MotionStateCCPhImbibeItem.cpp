// A creature drinks an item (alone and client): shows the item's message
// over it.
#include "game/StateCC.h"

extern "C" {
int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
extern const char* const gMsgImbibeItem;
}

class MotionStateCCPhImbibeItem : public MotionStateCCreature {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x4 */ u16 mItem;
};

void MotionStateCCPhImbibeItem::Enter(CCreature* owner) {
    ShowMessage(owner);
}

void MotionStateCCPhImbibeItem::ShowMessage(CCreature* owner) {
    char text[0x40];
    ItemFormat(text, 0x40, gMsgImbibeItem, mItem);
    FloatText* ft = &owner->mFloatText;
    ft->ShowColored(text, gFloatTextColor);
}

int MotionStateCCPhImbibeItem::GetId() {
    return 0x67;
}
