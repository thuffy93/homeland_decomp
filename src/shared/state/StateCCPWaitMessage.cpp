// The local player waits for the host's answer to a request (alone and
// client). It does nothing itself; a host message replaces it (0x268 and
// others, see docs/game/protocol_ps.md "Player requests").
#include "game/StateCCP.h"

void StateCCPWaitMessage::Enter(CControllablePlayer* owner) {}

void StateCCPWaitMessage::Exit(CControllablePlayer* owner) {}

void StateCCPWaitMessage::Update(CControllablePlayer* owner) {}

int StateCCPWaitMessage::GetId() {
    return 8;
}
