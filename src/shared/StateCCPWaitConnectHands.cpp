// The local player waits for another player to take its hand (alone and client).
// The cancel button sends 0x152 (once, then waits 30 frames); the other
// face buttons start typing a chat line.
#include "game/StateCCP.h"

// Taking the pad through a call keeps it in a register across the pad
// checks, as in the original.
static inline PlayerPad* PadOf(CControllablePlayer* p) { return &p->mPad; }

class StateCCPWaitConnectHands : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();

    /* 0x4 */ s16 mWait;
};

void StateCCPWaitConnectHands::Enter(CControllablePlayer* owner) {}

// Built at optimization level 1: the original reads mWait once into a
// local and still gives `this` r30 and the pad pointer r29.
#pragma push
#pragma optimization_level 1
void StateCCPWaitConnectHands::Update(CControllablePlayer* owner) {
    int wait = mWait;
    if (wait > 0) {
        mWait = wait - 1;
        return;
    }
    fn_80021EEC(1, &owner->mPad);
    if (PadCancelHeld(PadOf(owner))) {
        u16 id = owner->mId;
        if (NetMsgBegin(0x152)) {
            NetMsgWriteU16(id);
            NetMsgEnd();
        }
        mWait = 30;
        return;
    }
    if (PadAnyFaceHeld(PadOf(owner)) && owner->mType == 0x4011 && owner->CanStartTalk()) {
        owner->StartTalk();
    }
}

#pragma pop

void StateCCPWaitConnectHands::Exit(CControllablePlayer* owner) {}

int StateCCPWaitConnectHands::GetId() {
    return 9;
}
