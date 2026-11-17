// The local player waits for the host's answer to a request (alone and
// client). It does nothing itself; a host message replaces it (0x268 and
// others, see docs/PROTOCOL_PS.md "Player requests").
#include "game/StateCCP.h"

class StateCCPWaitMessage : public ActionStateCCP {
public:
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual int GetId();
};

void StateCCPWaitMessage::Enter() {}

void StateCCPWaitMessage::Exit() {}

void StateCCPWaitMessage::Update() {}

int StateCCPWaitMessage::GetId() {
    return 8;
}
