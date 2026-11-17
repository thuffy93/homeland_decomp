// A creature drinks an item (alone and client): shows the item's message
// over it.
// NONMATCHING: ShowMessage (98.8%): the original computes the FloatText
// pointer (owner+0x24C) for the call before loading the colour; ours
// computes the text pointer first. Same pattern in the 0x1B0 handler.
#include "game/StateCC.h"

extern "C" {
int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
extern const char* const gMsgImbibeItem;
extern const u32 gFloatTextColor;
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
    owner->unk2DC = 0;
    u32 color = gFloatTextColor;
    owner->mFloatText.Show(text, &color);
}

int MotionStateCCPhImbibeItem::GetId() {
    return 0x67;
}
