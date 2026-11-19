// A creature that cannot act this turn; the clients are told why.
// Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"

StateSCreatureCanNotAction::StateSCreatureCanNotAction(SCreature* owner, int reason, u16 target) {
    mReason = reason;
    mKey.mActorId = owner->mId;
    mKey.mTargetId = target;
    mKey.mKind = 6;
}

void StateSCreatureCanNotAction::Act(SCreature* owner) {
    owner->mZone->Touch();
#ifdef MODULE_SERVER
    u8 reason = mReason;
    u16 id = owner->mId;
#else
    u16 id = owner->mId;
    u8 reason = mReason;
#endif
    if (BeginHostMsg(0x1B7)) {
        HostWriteU16(id);
        HostWriteU8(reason);
        EndHostMsg();
    }
    mTimer = 0xF;
}

int StateSCreatureCanNotAction::GetId() {
    return 6;
}

bool StateSCreatureCanNotAction::IsBlocked(SCreature* owner) {
    return 0;
}
