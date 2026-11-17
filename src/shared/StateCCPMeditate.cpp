// The local player meditates; the host ends it (alone and client).
// The cancel button sends 0x136 (once, then waits 30 frames); the other
// face buttons start typing a chat line.
// NONMATCHING: Update (88%): the original keeps &owner->mPad in a saved
// register across fn_80022DE0 and loads the port through it; ours folds
// owner+0x418 into each load (tried pointer, reference, local, member forms).
#include "game/StateCCP.h"

class StateCCPMeditate : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();

    /* 0x4 */ s16 mWait;
};

void StateCCPMeditate::Enter(CControllablePlayer* owner) {}

void StateCCPMeditate::Update(CControllablePlayer* owner) {
    if (mWait > 0) {
        mWait--;
        return;
    }
    fn_80021EEC(1, &owner->mPad);
    if (PadCancelHeld(&owner->mPad)) {
        u16 id = owner->mId;
        if (NetMsgBegin(0x136)) {
            NetMsgWriteU16(id);
            NetMsgEnd();
        }
        mWait = 30;
        return;
    }
    if (PadAnyFaceHeld(&owner->mPad) && owner->mType == 0x4011 && owner->CanStartTalk()) {
        owner->StartTalk();
    }
}

void StateCCPMeditate::Exit(CControllablePlayer* owner) {}

int StateCCPMeditate::GetId() {
    return 13;
}
