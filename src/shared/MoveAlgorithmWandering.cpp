// Wandering around a home point (a monster's own home when it keeps one):
// picks a random spot within mRadius, walks there by way of a nearer
// waypoint, turns aside when blocked, now and then stops for a while (a
// monster), and optionally watches for creatures in mWatchRange. After
// 600 stuck frames, back to the script's "behave". Placeholder names.
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/HostMsg.h"
#include "game/Random.h"

extern "C" {
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);
void Vec2ToXZ(Vec3* out, const Vec2* in); // (x, 0, y)
s16 RandomRangeS16(Random* r, s16 lo, s16 hi);  // lo..hi
f32 RandomSpreadF32(Random* r, f32 range);       // a spread in -range..range
}
f32 NormalizeAngle(f32 angle);
bool IsAngleNear(f32 a, f32 b, f32 tolerance);
u8 FieldSpotFree(CameraField* field, Vec3* pos, s16* area, int a, f32 radius);
u8 WalkTo(SCreature* c, int a, const Vec2* from, const Vec2* to, int b); // alone 0x1FC54 (Creature_2.cpp; placeholder)
void SlideMoved(SCreature* creature);                         // alone 0xAD5D0 (placeholder)

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

class MoveAlgorithmWandering : public MoveAlgorithm {
public:
    MoveAlgorithmWandering(SCreature* owner, f32 radius);
    MoveAlgorithmWandering(SCreature* owner);
    MoveAlgorithmWandering(SCreature* owner, f32 radius, f32 watchRange, f32 lookRange);
    void SetHome();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    void Retarget();
    void GiveUp();
    virtual int V14();

    /* 0x18 */ Vec2 mHome;
    /* 0x20 */ Vec2 mTarget;
    /* 0x28 */ Vec2 mVia;
    /* 0x30 */ f32 mRadius;
    /* 0x34 */ f32 mWatchRange;
    /* 0x38 */ f32 mLookRange; // the monster's mWatchRange meanwhile
    /* 0x3C */ s16 mTimer;     // frames to the target
    /* 0x3E */ s16 mViaTimer;  // frames to the waypoint
    /* 0x40 */ u16 mStuck;     // frames without moving
    /* 0x42 */ s16 mRest;      // frames left standing still
    /* 0x44 */ s8 mRested;
    /* 0x45 */ s8 mWatch;
};

static inline u8 Blocked4(SZone* zone, Vec3* at, s16* area, f32 radius) {
    CameraField* field = ((Camera*)zone)->GetField();
    return FieldSpotFree(field, at, area, 4, radius);
}

static void FindOpenDir(Angle* out, MoveAlgorithmWandering* self, f32 step);

static inline f32 AngleTo(const Vec2* from, const Vec2* to) {
    f32 a;
    fn_800087E0(&a, from, to);
    return a;
}

// Tells the clients the owner walks on toward a point.
static inline void SendWalk(SCreature* self, f32* facing, Vec2* via) {
#ifdef MODULE_SERVER
    f32 y;
    f32 x;
    u16 id = self->mId;
    Angle a = *(Angle*)facing;
    x = via->x;
    y = via->y;
#else
    f32 y;
    f32 x;
    Angle a = *(Angle*)facing;
    x = via->x;
    y = via->y;
    u16 id = self->mId;
#endif
    if (BeginHostMsg(0x18A)) {
        HostWriteU16(id);
        HostWriteU8(0);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(a.value);
        EndHostMsg();
    }
}

static inline f32 OpenDir(MoveAlgorithmWandering* self, f32 step) {
    Angle a;
    FindOpenDir(&a, self, step);
    return a.value;
}

MoveAlgorithmWandering::MoveAlgorithmWandering(SCreature* owner, f32 radius) : MoveAlgorithm(owner) {
    SetHome();
    mRadius = radius;
    mLookRange = 0.0f;
    mWatch = 0;
}

// Stripped by the linker in the original; only its constant is left.
MoveAlgorithmWandering::MoveAlgorithmWandering(SCreature* owner) : MoveAlgorithm(owner) {
    SetHome();
    mRadius = 10.0f;
    mWatch = 0;
}

MoveAlgorithmWandering::MoveAlgorithmWandering(SCreature* owner, f32 radius, f32 watchRange, f32 lookRange)
    : MoveAlgorithm(owner) {
    SetHome();
    mRadius = radius;
    mWatchRange = watchRange;
    mLookRange = lookRange;
    mWatch = 1;
}

void MoveAlgorithmWandering::SetHome() {
    SCreature* owner = mOwner;
    SMonster* monster = AsMonster(owner);
    if (monster && monster->mStayHome) {
        mHome = monster->mHome;
    } else {
        mHome = owner->mPos;
    }
    mTarget = mHome;
    mVia = mHome;
}

void MoveAlgorithmWandering::Enter() {
    mTimer = 0;
    mViaTimer = 0;
    mStuck = 0;
    mRested = 0;
    mRest = 0;
    SMonster* monster = AsMonster(mOwner);
    if (monster) {
        monster->mWatchRange = mLookRange;
    }
}

void MoveAlgorithmWandering::Exit() {}

void MoveAlgorithmWandering::Update() {
    if (((u8*)mOwner->V4C())[1] == 1) {
        OnBlocked();
        mStuck = 0;
        return;
    }
    if (((u8*)mOwner->V4C())[4] == 6) {
        OnConfused();
        mStuck = 0;
        return;
    }
    if (mWatch) {
        SCreature* target = FindWatched(mOwner, mWatchRange);
        if (target) {
            if (mOwner->mType & 0x40) {
                mOwner->Face(target);
            }
            mStuck = 0;
            if ((u8)mOwner->Watch(target)) {
                return;
            }
        }
    }
    SZone* zone;
    bool direct;
    bool moved;
    Vec3 at;
    Vec2 pos;
    Angle angle;
    f32 distance;
    f32 facing;
    direct = 0;
    moved = 0;
    zone = mOwner->mZone;
    u32 frames = zone->mFrames;
    mTimer -= frames;
    if (mRest > 0) {
        mRest -= frames;
        mRested = 1;
        mStuck = 0;
        if (mRest > 0) {
            return;
        }
        ToNull();
        mOwner->CallMethod("behave", 0, 0);
        return;
    }
    if (mTimer <= 0) {
        if ((mOwner->mType & 0x20) && RandomPercent(&lbl_801ACAA4, 0x16) && !mRested) {
            mRest = RandomRangeS16(&lbl_801ACAA4, 0x3C, 0x96);
            mOwner->StartAction();
            return;
        }
        mRested = 0;
        angle.value = AngleTo(&mOwner->mPos, &mHome);
        angle += RandomSpreadF32(&lbl_801ACAA4, 1.5707964f);
        mTarget = mHome;
        StepAlongAnglePtr(&mTarget, &angle.value, mRadius);
        Retarget();
        direct = 1;
        moved = 1;
    } else {
        mViaTimer -= frames;
        f32 viaDir = AngleTo(&mOwner->mPos, &mTarget);
        if (mViaTimer <= 0 || !IsAngleNear(viaDir, mOwner->mFacing, 0.08726647f)) {
            Retarget();
            direct = 1;
            moved = 1;
        }
    }
    pos = mOwner->mPos;
    f32 step = frames * mOwner->Base()->WalkSpeed(0);
    if (!((Camera*)zone)->GetField()) {
        HANG();
    }
    StepAlongAnglePtr(&pos, &mOwner->mFacing, step);
    Vec2ToXZ(&at, &pos);
    SCreature* owner = mOwner;
    if (!Blocked4(zone, &at, &owner->mArea, owner->Base()->mRadius)) {
        f32 open = OpenDir(this, step);
        if (open == mOwner->mFacing) {
            mStuck += frames;
            if (mStuck > 600) {
                mStuck = 0;
                GiveUp();
                return;
            }
            mOwner->StartAction();
            return;
        }
        if (!(mOwner->mFlags23 & 0x10)) {
            mOwner->mFacing = open;
        }
        mTimer = frames;
        direct = 0;
        moved = 1;
        mViaTimer = frames;
    }
    facing = mOwner->mFacing;
    if (mOwner->V54(mOwner->mZone, step, &facing, &facing, &distance, 2, 0)) {
        if (facing != mOwner->mFacing) {
            direct = 0;
            moved = 1;
        }
        mStuck = 0;
        if (moved) {
            if (direct) {
                StepAlongAnglePtr(&mOwner->mPos, &facing, distance);
                mOwner->mZone->Touch();
                SendWalk(mOwner, &facing, &mVia);
                SlideMoved(mOwner);
            } else {
                MoveBy(&facing, distance);
            }
        } else {
            StepAlongAnglePtr(&mOwner->mPos, &facing, distance);
        }
        return;
    }
    mStuck += frames;
    if (mStuck > 600) {
        mStuck = 0;
        GiveUp();
        return;
    }
    if (moved) {
        MoveBy(&mOwner->mFacing, 0.0f);
    }
}

// Picks a new target time and a waypoint on the way (a blocked way ends the
// waypoint early).
void MoveAlgorithmWandering::Retarget() {
    f32 distance = Vec2Distance(&mOwner->mPos, &mTarget);
    Angle angle;
    f32 dir;
    fn_800087E0(&dir, &mOwner->mPos, &mTarget);
    angle.value = dir;
    mTimer = distance / mOwner->Base()->WalkSpeed(0);
    if (mTimer >= 45) {
        distance = 45.0f * distance / mTimer;
        mViaTimer = distance / mOwner->Base()->WalkSpeed(0);
        mVia = mOwner->mPos;
        StepAlongAnglePtr(&mVia, &angle.value, distance);
    } else {
        mViaTimer = mTimer;
        mVia = mTarget;
    }
    int frames = mOwner->mZone->mFrames;
    f32 step = mOwner->Base()->WalkSpeed(0);
    step *= frames;
    f32 far = Vec2Distance(&mOwner->mPos, &mVia);
    if (far >= 2.0f * step) {
        Vec2 p = mOwner->mPos;
        Vec2 last = p;
        for (;;) {
            StepAlongAnglePtr(&p, &angle.value, step);
            if (!mOwner->V58(mOwner->mZone, &p)) {
                Vec2* pos = &mOwner->mPos;
                bool same = 0;
                if (last.x == pos->x && last.y == pos->y) {
                    same = 1;
                }
                if (same) {
                    mViaTimer = mTimer;
                    mVia = mTarget;
                } else {
                    mViaTimer = Vec2Distance(pos, &last) / step;
                    mVia = last;
                }
                break;
            }
            if (far < Vec2Distance(&mOwner->mPos, &p)) {
                break;
            }
            last = p;
        }
    }
    if (!(mOwner->mFlags23 & 0x10)) {
        mOwner->mFacing = angle.value;
    }
}

// A monster far from home makes where it is its new home; then back to the
// script's "behave".
void MoveAlgorithmWandering::GiveUp() {
    SMonster* monster = AsMonster(mOwner);
    if (monster && Vec2Distance(&monster->mPos, &monster->mHome) > 2.5f * mRadius) {
        monster->mHome = monster->mPos;
        monster->mStayHome = 1;
        SetHome();
    }
    ToNull();
    mOwner->CallMethod("behave", 0, 0);
}

// The first of 16 directions (20 degrees apart, alternating sides) that
// stays within the radius and can be walked; else the current facing.
static void FindOpenDir(Angle* out, MoveAlgorithmWandering* self, f32 step) {
    SZone* zone = self->mOwner->mZone;
    f32 facing = self->mOwner->mFacing;
    for (int i = 0; i < 16; i++) {
        Vec3 at;
        Vec2 p = self->mOwner->mPos;
        Angle angle;
        angle.value = facing;
        int sign = 1;
        if (i % 2 == 0) {
            sign = -1;
        }
        angle += 0.34906587f * (f32)((i / 2 + 1) * sign);
        StepAlongAnglePtr(&p, &angle.value, step);
        Vec2ToXZ(&at, &p);
        if (Vec2Distance(&p, &self->mHome) > self->mRadius) {
            continue;
        }
        if (!WalkTo(self->mOwner, (int)zone, &self->mOwner->mPos, &p, 0)) {
            continue;
        }
        NormalizeAngle(self->mOwner->mFacing - angle.value);
        *out = angle;
        return;
    }
    out->value = self->mOwner->mFacing;
}

int MoveAlgorithmWandering::V14() {
    return 4;
}
