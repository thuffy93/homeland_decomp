// The local player waits for the host's answer to a request (alone and
// client). It does nothing itself; a host message replaces it (0x268 and
// others, see docs/PROTOCOL_PS.md "Player requests").
#include "game/StateCCP.h"

class StateCCPWaitMessage : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};

void StateCCPWaitMessage::Enter(CControllablePlayer* owner) {}

void StateCCPWaitMessage::Exit(CControllablePlayer* owner) {}

void StateCCPWaitMessage::Update(CControllablePlayer* owner) {}

int StateCCPWaitMessage::GetId() {
    return 8;
}
