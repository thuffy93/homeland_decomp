// The local player has just escaped (e.g. from a bind); after a short delay
// it returns to normal (alone and client).
#include "game/StateCCP.h"

class StateCCPEscaped : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual int GetId();

    /* 0x4 */ s16 mTimer;
};

void StateCCPEscaped::Enter(CControllablePlayer* owner) {
    mTimer = 14;
}

void StateCCPEscaped::Update(CControllablePlayer* owner) {
    if (mTimer-- <= 0) {
        owner->ReturnToNormal();
    }
}

int StateCCPEscaped::GetId() {
    return 4;
}
