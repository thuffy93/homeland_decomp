// Escaping from a fight: the creature moves to a free spot in a direction
// (a monster tries all 16), then runs off. Placeholder names.
// NONMATCHING: Act (alone 99.87%, server 98.3%). Batch 57: `s8 e =
// mEscaped;` before SendEscape puts the id load where the original has it, and
// the up-front order pos/id/e/n/i is the best of 144 orders (alone); the rodata
// step pointer still gets r28 instead of r29.
// Batch 58: the step pointer is a backend temp numbered before the watchers
// loop's temps, so it is coloured after them. Tried: the step constant
// through inlines, a Turn(Angle&) helper, autowrap.py. Server also loads
// the id before x/y.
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

static inline void SendEscape(s8 escaped, u16 id, f32 x, f32 y, Angle dir) {
    if (BeginHostMsg(0x1B8)) {
        HostWriteU16(id);
        HostWriteS8(escaped);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(dir.value);
        EndHostMsg();
    }
}

void StateSCreatureEscape::Act(SCreature* owner) {
    Vec2 pos;
    u16 id;
    s8 e;
    int n;
    int i;
    if (owner->mType & 0x20) {
        for (i = 0; i < 16; i++) {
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
    e = mEscaped;
    id = owner->mId;
    SendEscape(e, id, x, y, mDir);
    if (!mEscaped) {
        pos = owner->mPos;
        mTimer = 30;
    } else {
        owner->mPos = pos;
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = mDir.value;
        }
        SCreatureList watchers = owner->GetWatchers(1);
        n = watchers.mCount;
        for (i = 0; i < n; i++) {
            watchers[i]->OnWatchedEscaped(owner);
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
