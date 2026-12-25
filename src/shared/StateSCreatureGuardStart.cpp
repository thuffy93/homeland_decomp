// Raising the guard. Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"

StateSCreatureGuardStart::StateSCreatureGuardStart(SCreature* owner) {
    mKey.mActorId = mKey.mTargetId = owner->mId;
    mKey.mKind = 6;
}

bool StateSCreatureGuardStart::IsBlocked(SCreature* owner) {
    if (owner->CanGuard()) {
        return StateSCreatureDoAction::IsBlocked(owner);
    }
    return 1;
}

void StateSCreatureGuardStart::Act(SCreature* owner) {
    owner->mGuarding = 1;
    owner->mZone->Touch();
    u16 id = owner->mId;
    if (BeginHostMsg(0x1B5)) {
        HostWriteU16(id);
        EndHostMsg();
    }
    mTimer = VariantB(0x9D, owner->mModelId);
}

int StateSCreatureGuardStart::GetId() {
    return 5;
}
