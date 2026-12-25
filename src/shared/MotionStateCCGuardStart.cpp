// A creature raises its guard (alone and client): plays the guard motion;
// on exit shows the guard message and, if flagged, a follow-up effect.
#include "game/StateCC.h"

extern "C" const char* const gMsgGuardStart;
void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp

class MotionStateCCGuardStart : public MotionStateCCMES {
public:
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

void MotionStateCCGuardStart::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
}

void MotionStateCCGuardStart::Exit(CCreature* owner) {
    FloatText* text = &owner->mFloatText;
    text->ShowColored(gMsgGuardStart, gFloatTextColor);
    if (owner->mGuarding) {
        CreatureEffect(owner, 4, 2, 1, 0, 0, 1);
    }
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCGuardStart::GetId() {
    return 0x17;
}
