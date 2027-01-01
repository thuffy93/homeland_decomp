// A player waiting for another to take its hand (the clients are told on
// entering and leaving). Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Angle.h"


class StateSPlayerWaitConnectHands : public ActionStateSCreature {
public:
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual void Exit(SCreature* owner);
    virtual int GetId();
    /* 0x4 */ int mPartner; // (sent as a byte; placeholder)
};

void StateSPlayerWaitConnectHands::Update(SCreature* owner) {}

void StateSPlayerWaitConnectHands::Enter(SCreature* owner) {
    SPlayer* self = ToPlayer(owner);
    self->mZone->Touch();
#ifdef MODULE_SERVER
    u16 id = self->mId;
    Angle facing = *(Angle*)&self->mFacing;
#else
    Angle facing = *(Angle*)&self->mFacing;
    u16 id = self->mId;
#endif
    if (BeginHostMsg(0x20F)) {
        HostWriteU16(id);
        HostWriteFloat(facing.value);
        EndHostMsg();
    }
}

void StateSPlayerWaitConnectHands::Exit(SCreature* owner) {
    SPlayer* self = ToPlayer(owner);
    self->mZone->Touch();
#ifdef MODULE_SERVER
    u8 partner = mPartner;
    u16 id = self->mId;
#else
    u16 id = self->mId;
    u8 partner = mPartner;
#endif
    if (BeginHostMsg(0x210)) {
        HostWriteU16(id);
        HostWriteU8(partner);
        EndHostMsg();
    }
}

int StateSPlayerWaitConnectHands::GetId() {
    return 0xA;
}
