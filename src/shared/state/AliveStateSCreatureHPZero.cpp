// HP reached zero: after a delay the creature dies (an account player or a
// sub-player is sent back instead), then it is removed. Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"

AliveStateSCreatureHPZero::AliveStateSCreatureHPZero(s16 frames) {
    mTimer = FrameTimer(frames);
    mWait = 0;
    mPhase = 1;
}

void AliveStateSCreatureHPZero::Enter(SCreature* owner) {
}

void AliveStateSCreatureHPZero::Exit(SCreature* owner) {
}

void AliveStateSCreatureHPZero::Update(SCreature* owner) {
    switch (mPhase) {
    case 0:
        break;
    case 1:
        UpdateWait(owner);
        break;
    case 2:
        UpdateDying(owner);
        break;
    case 3:
        UpdateRemove(owner);
        break;
    default:
        HANG();
    }
}

void AliveStateSCreatureHPZero::Reset() {
    mPhase = 0;
}

void AliveStateSCreatureHPZero::UpdateWait(SCreature* owner) {
    if (mTimer.IsDone()) {
        owner->OnHpZero();
        if (mPhase != 0) {
            if (owner->mType == 0x8011) {
                mWait = 0;
                mPhase = 0;
            } else if (owner->mType == 0x8014) {
#ifndef MODULE_SERVER
                mWait = 0;
                mPhase = 0;
#endif
            } else if (owner->mType == 0x8012) {
                mWait = 0;
                UpdateDying(owner);
            } else {
                mWait = 0x5A;
                mPhase = 2;
            }
        }
    }
}

void AliveStateSCreatureHPZero::UpdateDying(SCreature* owner) {
    mWait -= owner->mZone->mFrames;
    if (mWait <= 0) {
        owner->OnDying();
        mWait = 0x3C;
        mPhase = 3;
        owner->mZone->Touch();
        if (owner->mType & 0x20) {
            u16 id = owner->mId;
            if (BeginHostMsg(0x26F)) {
                HostWriteU16(id);
                EndHostMsg();
            }
        } else if (owner->mType == 0x8012) {
            u16 id = owner->mId;
            if (BeginHostMsg(0x269)) {
                HostWriteU16(id);
                EndHostMsg();
            }
        }
    }
}

void AliveStateSCreatureHPZero::UpdateRemove(SCreature* owner) {
    mWait -= owner->mZone->mFrames;
    if (mWait <= 0) {
        mPhase = 0;
        owner->EndHpZero();
    }
}

int AliveStateSCreatureHPZero::GetId() {
    return 2;
}
