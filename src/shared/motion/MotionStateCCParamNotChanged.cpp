// A parameter change had no effect (alone and client): shows the message
// over the creature and returns to the idle motion.
#include "game/StateCC.h"

class MotionStateCCParamNotChanged : public MotionStateCCreature {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x4 */ const char* mText;
};

void MotionStateCCParamNotChanged::Enter(CCreature* owner) {
    const char* text = mText;
    if (text) {
        FloatText* ft = &owner->mFloatText;
        ft->ShowDefault(text);
    }
}

void MotionStateCCParamNotChanged::Update(CCreature* owner) {
    owner->ToIdleMotion();
}

void MotionStateCCParamNotChanged::ShowMessage(CCreature* owner) {
    Enter(owner);
}

int MotionStateCCParamNotChanged::GetId() {
    return 0x64;
}
