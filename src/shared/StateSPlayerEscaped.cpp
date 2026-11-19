// A player that escaped from the zone: the clients are told, and the
// player is removed after 14 frames. Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"

void StateSPlayerEscaped::Enter(SCreature* owner) {
    mTimer = 0xE;
    HostSendEscaped(ToPlayer(owner));
    u16 id = owner->mId;
    if (BeginHostMsg(0x261)) {
        HostWriteU16(id);
        EndHostMsg();
    }
}

void StateSPlayerEscaped::Update(SCreature* owner) {
    mTimer -= owner->mZone->mFrames;
    if (mTimer <= 0) {
        owner->Escape();
    }
}

int StateSPlayerEscaped::GetId() {
    return 0xD;
}
