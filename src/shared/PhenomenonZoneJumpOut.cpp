// A zone jump-out tool's jump: checks that the jump can be made from the
// target's zone, then sets the creature's pending zone change (or, to a
// player, warps next to that player). Placeholder names.
#include "game/HostRodata.h"
#include "game/Phenomenon.h"

f32 GetDirAngle(s8 dir); // game/angle.cpp

// Per map: which jumps leave it (0: return jumps, 1: jump-outs, 2: none;
// alone 0x5ECA8, placeholder).
extern const s8 gMapJumpKind[];
// The fixed destinations of the jumps of kinds 3 and 5 (alone 0x5EF10;
// placeholder).
extern const ZonePoint gJumpPoints[];

// Where a spot search stands (FindSpot's third argument; Creature_2.cpp).
struct JumpSpot {
    /* 0x00 */ Vec2 mPos;
    /* 0x08 */ u8 mOutside;
    /* 0x0C */ u32 mRing;
    /* 0x10 */ u32 mStep;
    /* 0x14 */ s8 mRestart;
    /* 0x15 */ s8 mOtherSide;
};

PhenomenonZoneJumpOut::PhenomenonZoneJumpOut(int kind, SToolZoneJumpOut* item, int arg) : Phenomenon(0x5A, 0x21) {
    mJumpKind = kind;
    mItem = item;
    mArg = arg;
}

void PhenomenonZoneJumpOut::Apply(PhenomenonResult* out) {
    if (!mTarget) {
        HANG();
    }
    Phenomenon::Apply(out);
    Check(out);
    switch (out->mSuccess) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return;
    }
    SAccountPlayer* player = ToAccountPlayer(mTarget);
    if (!player->mZone) {
        HANG();
    }
    ZonePoint pt;
    switch (mJumpKind) {
    case 3:
    case 5: {
        pt.mMap = gJumpPoints[mArg].mMap;
        pt.mEntry = gJumpPoints[mArg].mEntry;
        ZoneJump* jump = mSource->GetZoneJump();
        jump->mId = player->mId;
        jump->mMap = pt.mMap;
        jump->mEnterKind = 0;
        if (mJumpKind == 3) {
            jump->mKind = 3;
        } else {
            jump->mKind = 2;
        }
        jump->mEntry = pt.mEntry;
        break;
    }
    case 0: {
        player->mZone->GetJumpOutPoint(&pt);
        ZoneJump* jump = mSource->GetZoneJump();
        jump->mId = player->mId;
        jump->mMap = pt.mMap;
        jump->mEnterKind = 0;
        jump->mKind = 2;
        jump->mEntry = pt.mEntry;
        break;
    }
    case 2:
    case 6: {
        ZoneJump* jump = mSource->GetZoneJump();
        jump->mId = player->mId;
        jump->mMap = player->mHome.mMap;
        jump->mEnterKind = 0;
        jump->mKind = 2;
        jump->mEntry = player->mHome.mPoint;
        break;
    }
    case 4: {
        SAccountPlayer* other = FindPlayer(mArg);
        if (other) {
            SZone* zone = other->mZone;
            if (zone) {
                Vec2 pos;
                if (FindJumpSpot(other, &pos)) {
                    player->SetJumpCost(0x28);
                    f32 angle = GetDirAngle(0);
                    player->WarpTo(zone->MapId(), 0, 1, &pos, &angle);
                }
            }
        }
        break;
    }
    }
}

void PhenomenonZoneJumpOut::Check(PhenomenonResult* out) {
    if (!(mTarget->mType & 0x10)) {
        HANG();
    }
    if (!mTarget->mZone) {
        HANG();
    }
    int kind = gMapJumpKind[mTarget->mZone->MapId()];
    u8 ok = 1;
    if (kind == 2) {
        ok = 0;
    }
    switch (mJumpKind) {
    case 0:
        if (kind != 1) {
            ok = 0;
        }
        break;
    case 2:
    case 3:
    case 5:
        if (kind != 0) {
            ok = 0;
        }
        break;
    }
    if (!ok) {
        out->mSuccess = 1;
        out->mBytes[1] = kind;
        return;
    }
    if (mJumpKind != 6 && !mTarget->mZone->CanJumpOut()) {
        out->mSuccess = 2;
        return;
    }
    switch (mJumpKind) {
    case 0: {
        ZonePoint pt;
        mTarget->mZone->GetJumpOutPoint(&pt);
        if (pt.mMap == -1) {
            out->mSuccess = 7;
            return;
        }
        break;
    }
    case 2:
    case 6:
        if (ToAccountPlayer(mTarget)->mHome.mMap == -1) {
            out->mSuccess = 7;
        }
        break;
    case 4: {
        if (mTarget->mPower < 0x28) {
            out->mSuccess = 3;
            return;
        }
        SAccountPlayer* other = FindPlayer(mArg);
        if (!other) {
            out->mSuccess = 4;
            return;
        }
        if (!other->mZone) {
            out->mSuccess = 4;
            return;
        }
        if (!ToAccountPlayer(mTarget)->CanJumpTo(other)) {
            out->mSuccess = 4;
            return;
        }
        Vec2 pos;
        if (!FindJumpSpot(other, &pos)) {
            out->mSuccess = 4;
            return;
        }
        break;
    }
    }
    out->mSuccess = 0;
}

u8 PhenomenonZoneJumpOut::FindJumpSpot(SCreature* creature, Vec2* out) {
    SpotSearch q;
    JumpSpot st;
    q.mZone = creature->mZone;
    q.mPos = creature->mPos;
    q.mDistance = 4.0f;
    q.mAngle = 0.0f;
    q.mSpread = 4.0f;
    q.mStep = 0.17453294f;
    q.mTries = 2;
    q.mSteps = 0x12;
    q.mMode = 0;
    q.mCell = 0xFFFF;
    q.mAvoidCell = -1;
    st.mRestart = 1;
    if (!FindSpot(creature, &q, &st.mPos)) {
        return 0;
    }
    *out = st.mPos;
    return 1;
}

PHENOMENON_DEFINE(PhenomenonZoneJumpOut, 0x26)
