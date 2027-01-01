// Escaping from a fight: the creature moves to a free spot in a direction
// (a monster tries all 16), then runs off. Placeholder names.
#include "game/StateS.h"
#include "game/HostMsg.h"

StateSCreatureEscape::StateSCreatureEscape(SCreature* owner, const Angle& dir) {
    mDir = dir;
    mEscaped = 0;
    mKey.mActorId = owner->mId;
    mKey.mTargetId = 0xFFFF;
    mKey.mKind = 6;
}

bool StateSCreatureEscape::IsBlocked(SCreature* owner) {
    if (StateSCreatureDoAction::IsBlocked(owner)) {
        return 1;
    }
    return !owner->CanGuard();
}

// The message's fields in its order.
static inline void SendEscape(u16 id, s8 escaped, f32 x, f32 y, Angle dir) {
    if (BeginHostMsg(0x1B8)) {
        HostWriteU16(id);
        HostWriteS8(escaped);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(dir.value);
        EndHostMsg();
    }
}

// A walk over a creature list (as in SPlayer.cpp).
struct ListIter {
    ListIter(SCreatureList& list) : mList(&list), mIndex(0) {}
    bool IsEnd() const { return mIndex >= mList->mCount; }
    SCreature* operator*() const { return (*mList)[mIndex]; }
    void operator++() { mIndex++; }
    SCreatureList* mList;
    int mIndex;
};

void StateSCreatureEscape::Act(SCreature* owner) {
    Vec2 pos;
    if (owner->mType & 0x20) {
        for (int i = 0; i < 16; i++) {
            if (owner->FindEscapePos(&mDir, &pos)) {
                mEscaped = 1;
                break;
            }
            mDir += 0.3926991f;
        }
    } else {
        mEscaped = owner->FindEscapePos(&mDir, &pos);
    }
    owner->mZone->Touch();
    f32 x = pos.x;
    f32 y = pos.y;
    SendEscape(owner->Base()->GetId(), mEscaped, x, y, mDir);
    if (!mEscaped) {
        pos = owner->mPos;
        mTimer = 30;
    } else {
        owner->mPos = pos;
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = mDir.value;
        }
        SCreatureList watchers = owner->GetWatchers(1);
        for (ListIter it(watchers); !it.IsEnd(); ++it) {
            (*it)->OnWatchedEscaped(owner);
        }
        mTimer = 14;
        owner->OnEscaped();
    }
}

void StateSCreatureEscape::Finish(SCreature* owner) {
    if (mEscaped) {
        if ((owner->mType & 0x10) && ToPlayer(owner)->mFollowers.mCount > 0) {
            ToPlayer(owner)->BA1E8();
        }
        if (owner->mType & 0x10) {
            SPlayer* player = ToPlayer(owner);
            player->OnIdle();
            if (player->mLeader) {
                player->SetMove(new (player) MoveAlgorithmTroubleStop(player, player->mLeader));
            }
        } else if (owner->mType & 0x20) {
            owner->SetMove(new (owner) MoveAlgorithmRunAway(owner, 0x46));
        }
        owner->Escape();
    } else {
        owner->Act(mKey.mTargetId, &mKey.mKind);
    }
}

int StateSCreatureEscape::GetId() {
    return 9;
}
