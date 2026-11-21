// The base of the host action states: waits for the creature's turn in the
// zone's action queue, acts, recovers, then finishes. Placeholder names.
#include "game/StateS.h"
#include "game/Condition.h"
#include "game/HostMsg.h"

StateSCreatureDoAction::StateSCreatureDoAction() {
    mTimer = 0;
    mWait = 0;
    mPhase = 0;
    mMsgMode = 8;
    mKey.mActorId = 0xFFFF;
}

void StateSCreatureDoAction::Enter(SCreature* owner) {
    if (mKey.mActorId != owner->mId) {
        HANG();
    }
    SMonster* monster = AsMonster(owner);
    if (monster && !(monster->mPair == gNoIdPair)) {
        monster->mLastId = monster->mPair.a;
        owner->mZone->Actions()->AddFor(&mKey, &monster->mPair);
        monster->mPair = gNoIdPair;
    } else {
        owner->mZone->Actions()->Add(&mKey);
    }
    owner->mTargeted.mCount = 0;
    owner->StartAction();
}

void StateSCreatureDoAction::Update(SCreature* owner) {
    switch (mPhase) {
    case 0:
        mWait -= owner->mZone->mFrames;
        if (mWait <= 0) {
            Start(owner);
            if (owner->mActionStates.Cur() == this && mPhase == 2) {
                return;
            }
        }
        break;
    case 2:
        UpdateAct(owner);
        break;
    case 3:
        UpdateRecover(owner);
        break;
    case 4:
        Finish(owner);
        owner->mActing = 0;
        break;
    }
}

void StateSCreatureDoAction::Exit(SCreature* owner) {
    owner->EndTarget(mKey.mTargetId);
    owner->mActing = 0;
    if (owner->mType & 0x10) {
        ToPlayer(owner)->mTurnFlag = 0;
    }
    owner->ClearB101C();
    owner->ClearB1058();
    owner->mZone->Touch();
    u16 id = owner->mId;
    if (BeginHostMsg(0x1AE)) {
        HostWriteU16(id);
        EndHostMsg();
    }
#ifdef MODULE_SERVER
    gActingList.Remove(owner->mId);
#endif
}

void StateSCreatureDoAction::Start(SCreature* owner) {
    SActionQueue* queue = owner->mZone->Actions();
    if (IsBlocked(owner)) {
        mPhase = 5;
        Fail(owner);
    } else if (queue->IsTurn(&mKey) && owner->mNoWarp <= 0 && owner->m45A <= 0) {
        mPhase = 2;
        owner->mActing = 1;
        if (owner->unk4A) {
            owner->StopGuard(0);
        }
        if (owner->mState40) {
            owner->StopState40(0);
        }
        if (*owner->Pending1() && owner->GetStatus()->mKind != 4 && owner->GetStatus()->mRank != 0xA) {
            owner->Run1(owner->Pending1());
        }
        if (*owner->Pending2()) {
            owner->Run2(owner->Pending2());
        }
        Act(owner);
    }
}

void StateSCreatureDoAction::UpdateAct(SCreature* owner) {
    mTimer -= owner->mZone->mFrames;
    if (mTimer <= 0) {
        s16 time;
#ifdef MODULE_SERVER
        SCreature* group[66];
#else
        SCreature* group[50];
#endif
        int count = owner->GetGroup(group);
        owner->mParams.Tick(&mTimer);
        if (owner == group[0]) {
            for (int i = 1; i < count; i++) {
                group[i]->mParams.Tick(&time);
            }
        }
        if (owner->HasCB4BC()) {
            owner->mParams.TickCB53C();
            if (owner == group[0]) {
                for (int i = 1; i < count; i++) {
                    group[i]->mParams.TickCB53C();
                }
            }
        }
        if (owner->mActionStates.Cur() != this) {
            return;
        }
        mPhase = 3;
    }
    if (mTimer <= 0) {
        mPhase = 4;
        Finish(owner);
        owner->mActing = 0;
    }
}

void StateSCreatureDoAction::UpdateRecover(SCreature* owner) {
    mTimer -= owner->mZone->mFrames;
    if (mTimer <= 0) {
        mPhase = 4;
        Finish(owner);
        owner->mActing = 0;
    }
}

bool StateSCreatureDoAction::IsBlocked(SCreature* owner) {
    if (((Condition*)(owner->V4C()))->IsActionLocked()) {
        return 1;
    }
    if (owner->GetStatus()->mKind == 3) {
        return 1;
    }
    SAccountPlayer* player = AsAccountPlayer(owner);
    if (player && player->mBusy >= 0) {
        return 1;
    }
    return 0;
}

void StateSCreatureDoAction::Fail(SCreature* owner) {
    if (mMsgMode == 0) {
        owner->mZone->Touch();
        u16 id = owner->mId;
        if (BeginHostMsg(0x1B7)) {
            HostWriteU16(id);
            HostWriteU8(0);
            EndHostMsg();
        }
    }
    owner->ActFailed(mKey.mTargetId);
}

void StateSCreatureDoAction::Finish(SCreature* owner) {
    owner->Act(mKey.mTargetId, &mKey.mKind);
}

void StateSCreatureDoAction::FaceTarget(SCreature* owner) {
    if (mKey.mTargetId != 0xFFFF && mKey.mTargetId != owner->mId) {
        if (owner->mZone->Find(mKey.mTargetId)) {
            ((Condition*)(owner->V4C()))->IsActionBlocked();
        }
    } else {
        SMonster* monster = AsMonster(owner);
        if (monster) {
            SCreature* target = owner->mZone->Find(monster->mLastId);
            if (target && !((Condition*)(owner->V4C()))->IsActionBlocked()) {
                owner->Face(target);
            }
        }
    }
}

bool StateSCreatureDoAction::IsTargetGone(SCreature* owner) {
    if (mKey.mTargetId == 0xFFFF) {
        return 1;
    }
    return owner->mZone->FindObject(mKey.mTargetId) == 0;
}

u8 StateSCreatureDoAction::V18() {
    return 1;
}
