// A host creature standing ready; a player idling counts up to an idle
// event. Placeholder names.
#include "game/StateS.h"


void StateSCreatureNormal::Enter(SCreature* owner) {
    mTimer = 0;
    owner->mLastPos = owner->mPos;
    if (owner->mType & 0x10) {
        ToPlayer(owner)->mIdleTime = 0;
    }
}

void StateSCreatureNormal::Update(SCreature* owner) {
    if (owner->mType & 0x10) {
        if ((owner->GetStatus()->mKind == 4 || owner->mMeditating) && owner->V70() && !owner->CanGuard()) {
            mTimer += owner->mZone->mFrames;
            if (mTimer >= 150) {
                ToPlayer(owner)->OnIdle();
                mTimer = 0;
            }
        }
    }
    owner->UpdateMove();
    // Through the CCreature view: the original reloads mPos.x for the copy.
    if (owner->Base()->mPos != owner->mLastPos) {
        owner->mLastPos = owner->mPos;
        owner->VF8();
    }
}

int StateSCreatureNormal::GetId() {
    return 1;
}
