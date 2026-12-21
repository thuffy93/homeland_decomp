// Running away from the nearest enemies within mRange (between the two
// nearest, away from both); when the way is blocked it tries a quarter turn
// either side. The script is told "onSafe" once nobody is near or time is
// up; citizen 0x249 calls "onCornered" when a player reaches it. Placeholder
// names.
// NONMATCHING: Update (99.99%): AwayFromBoth's out/a/b stack slots come out in
// the reverse order (original out 0x10, a 0xC, b 0x8). Tried: a function-scope or
// block `Angle out`, Away taking pointers/const refs/returning Angle, an
// AngleR (with ctor) return, AwayFromBoth returning Angle.
// Batch 57: a standalone harness of the AngleTo/Away/AwayFromBoth tail
// reproduces the slot order; decomp-permuter with --stack-diffs (15 min) found
// only ties.
// Batch 59: within one inline expansion the first-created slot is the lowest
// (ours: out 0x8, then the call's a/b copies 0xC/0x10); the call's by-value
// copies always come out a below b. Tried: Away(f32, f32) with Angle locals,
// explicit copies, reversed/nested inline params, out as an Away param or a
// block local in Update, AwayFromBoth called directly, AngleTo inside Away.
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/Angle.h"

extern "C" f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
f32 NormalizeAngle(f32 angle);
bool IsAngleNear(f32 a, f32 b, f32 tolerance);
void AngleBetween(f32* angle, CCreature* from, CCreature* to);
void* WorldKeyA(void* p);
void CitizenReset(void* citizen);       // SCitizen.cpp (placeholder)
void* CitizenNearPlayer(void* citizen); // SCitizen.cpp: a player that reached it (placeholder)

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    static ScriptValue Make(int raw);
};
int ScriptRawOf(void* p);

// The creatures near a point (ObjectIters00B71C.cpp).
struct NearIter {
    NearIter(const Vec2* center, f32 radius, void* table);
    void Next();

    Vec2 mCenter;
    f32 mRadius;
    void** mBegin;
    void** mEnd;
    void** mCur;
};

static void AwayFromBoth(Angle* out, Angle a, Angle b);
static inline f32 AngleTo(SCreature* from, SCreature* to) {
    f32 a;
    AngleBetween(&a, from->Base(), to->Base());
    return a;
}
static inline f32 Away(Angle a, Angle b) {
    Angle out;
    AwayFromBoth(&out, a, b);
    return out.value;
}
static inline f32 Reverse(f32 a) {
    return NormalizeAngle(a + NormalizeAngle(3.1415927f));
}

static inline void* SelfOf(SCreature* c) {
    void* self = c->ScriptSelf();
    if (!self) {
        HANG();
    }
    return self;
}

MoveAlgorithmRunAway::MoveAlgorithmRunAway(SCreature* owner, s16 range) : MoveAlgorithm(owner) {
    mRange = range;
    mSide = 0;
}

void MoveAlgorithmRunAway::Enter() {
    m1C = 0;
    mTimer = 0x5A;
    if ((int)mOwner->unk2 == 0x249) {
        CitizenReset(WorldKeyA(mOwner));
    }
}

void MoveAlgorithmRunAway::Exit() {
    if ((int)mOwner->unk2 == 0x249) {
        CitizenReset(WorldKeyA(mOwner));
    }
}

void MoveAlgorithmRunAway::Update() {
    SZone* zone = mOwner->mZone;
    SCreature* c;
    SCreature* nearest = 0;
    SCreature* second = 0;
    f32 d1 = mRange;
    f32 d2 = mRange;
    NearIter it = NearIter(&mOwner->mPos, mRange, zone);
    Angle dir;
    ScriptValue arg;
    Angle from1;
    Angle from2;
    f32 dist;
    f32 angle;
    while (it.mCur < it.mEnd) {
        c = (SCreature*)*it.mCur;
        if (mOwner->IsEnemyOf(c)) {
            f32 d = Vec2Distance(&mOwner->mPos, &c->mPos);
            if (d1 > d) {
                if (d2 > d1) {
                    d2 = d1;
                    second = nearest;
                }
                d1 = d;
                nearest = c;
            } else if (d2 > d) {
                d2 = d;
                second = c;
            }
        }
        it.Next();
    }
    if ((int)mOwner->unk2 == 0x249) {
        void* player = CitizenNearPlayer(WorldKeyA(mOwner));
        if (player) {
            arg = ScriptValue::Make(ScriptRawOf(SelfOf((SCreature*)player)));
            ToNull();
            mOwner->StartScript(mOwner->ScriptSelf(), "onCornered", 1, &arg);
            return;
        }
    }
    if (mTimer < 0) {
        ToNull();
        mOwner->CallMethod("onSafe", 0, 0);
        return;
    }
    if (!nearest) {
        ToNull();
        mOwner->CallMethod("onSafe", 0, 0);
        return;
    }
    if (!second) {
        dir.value = Reverse(AngleTo(mOwner, nearest));
    } else {
        from1.value = AngleTo(mOwner, nearest);
        from2.value = AngleTo(mOwner, second);
        dir.value = Away(from1, from2);
    }
    u32 frames = zone->mFrames;
    mTimer -= frames;
    f32 step = (f32)frames * mOwner->Base()->WalkSpeed(0);
    if (mOwner->V54(zone, step, &dir.value, &angle, &dist, 2, 0)) {
        MoveBy(&angle, dist);
        mSide = 0;
        return;
    }
    if (mSide) {
        if (mOwner->V54(zone, step, &mSideDir, &angle, &dist, 2, 0)) {
            MoveBy(&angle, dist);
            return;
        }
        mSide = 0;
    }
    dir.value = NormalizeAngle(dir.value + NormalizeAngle(1.5707964f));
    if (mOwner->V54(zone, step, &dir.value, &angle, &dist, 2, 0)) {
        MoveBy(&angle, dist);
        mSideDir = dir.value;
        mSide = 1;
        return;
    }
    dir.value = NormalizeAngle(dir.value - NormalizeAngle(3.1415927f));
    if (mOwner->V54(zone, step, &dir.value, &angle, &dist, 2, 0)) {
        MoveBy(&angle, dist);
        mSideDir = dir.value;
        mSide = 1;
        return;
    }
    mSide = 0;
}

// Stripped by the linker in the original; only its constant is left.
f32 RunAwayUnused(f32 x) {
    return 3.0f * x;
}

// Away from two directions: opposite their middle (or opposite a when they
// are nearly the same).
static void AwayFromBoth(Angle* out, Angle a, Angle b) {
    if (IsAngleNear(a.value, b.value, 0.34906587f)) {
        out->value = NormalizeAngle(a.value + NormalizeAngle(3.1415927f));
        return;
    }
    f32 half = a.Distance(b);
    half *= 0.5f;
    if (a.Direction(b) > 0.0f) {
        Angle t;
        t.value = a.value;
        t += half;
        out->value = NormalizeAngle(t.value + NormalizeAngle(3.1415927f));
    } else {
        Angle t;
        t.value = a.value;
        t -= half;
        out->value = NormalizeAngle(t.value + NormalizeAngle(3.1415927f));
    }
}

int MoveAlgorithmRunAway::V14() {
    return 0xA;
}
