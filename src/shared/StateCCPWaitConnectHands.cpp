// The local player waits for another player to take its hand (alone and client).
// The cancel button sends 0x152 (once, then waits 30 frames); the other
// face buttons start typing a chat line.
// NONMATCHING: Update (99%): register swap only; the original gives `this`
// r30 and the pad pointer r29, ours the reverse.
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

void StateCCPWaitConnectHands::Update(CControllablePlayer* owner) {
    if (mWait > 0) {
        mWait--;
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

void StateCCPWaitConnectHands::Exit(CControllablePlayer* owner) {}

int StateCCPWaitConnectHands::GetId() {
    return 9;
}
