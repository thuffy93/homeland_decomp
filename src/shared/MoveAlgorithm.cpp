// The base of the host creatures' move algorithms (a TState2 state of the
// creature): stepping, the moves of a blocked or confused creature, the
// clients' move messages, and the searches the algorithms share.
// Placeholder names.
//
// NONMATCHING (alone and server alike): FindWatched allocates its saved
// registers in another order (batch 58: autowrap.py over member reads and
// call arguments found nothing). The original numbers `zone` among the
// compiler temporaries (reading owner->mZone through an identity template
// gives 98.2%, not landed) and also colours the inner loop's near[] base
// early, which takes one more interference neighbour than ours has (29 of
// the 30 needed). declorder.py and tricks.py found nothing else.
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Random.h"
#include "game/TargetFilter.h"

extern "C" {
f32 Vec2Distance(const Vec2* from, const Vec2* to); // distance
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);
void Vec2ToXZ(Vec3* out, const Vec2* in); // (x, 0, y)
f32 DistanceToSegment(const Vec2* p, const Vec2* a, const Vec2* b); // distance from a segment (placeholder)
}
f32 NormalizeAngle(f32 angle);
bool IsAngleNear(f32 a, f32 b, f32 tolerance);
u8 CanWalkTo(SCreature* c, SZone* zone, Vec2* to, int a); // alone 0x200B4 (Creature_2.cpp; placeholder)
u8 IsBlockedAt(SCreature* c, Vec2* pos);                  // alone 0x1EB54 (Creature_2.cpp; placeholder)
u8 FieldBlocked(CameraField* field, Vec3* pos, s16* area, int a, f32 radius);
u8 SameSide(CCreature* a, CCreature* b);
f32 ReachDistance(CCreature* a, CCreature* b);
f32 CreatureDistance(CCreature* a, CCreature* b);
f32 SlideStep(SCreature* creature, f32 distance); // alone 0xAF3B8 (placeholder)
void SlideMoved(SCreature* creature);             // alone 0xAD5D0 (placeholder)
int BrainKind(void* brain);                       // alone 0xC7B7C (placeholder)
#ifdef MODULE_SERVER
#define TeamMates OnSameTeam
#define CreatureAt IsCreatureWayBlocked
#else
#define TeamMates OnSameTeam
#define CreatureAt IsCreatureWayBlocked
#endif
// Creature_2.cpp's OnSameTeam (same team) and IsCreatureWayBlocked (a creature there).
extern "C" u8 TeamMates(CCreature* a, CCreature* b);
extern "C" u8 CreatureAt(CCreature* c, const Vec2* to);
extern s8 gWorldFlagA;

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    int ToInt() const;
};

// The creatures near a point / within reach (ObjectIters00B71C.cpp).
struct NearIter {
    NearIter(const Vec2* center, f32 radius, void* table);
    void Next();

    Vec2 mCenter;
    f32 mRadius;
    void** mBegin;
    void** mEnd;
    void** mCur;
};

struct ReachIter {
    ReachIter(CCreature* center, f32 range, void* table);
    void Next();

    CCreature* mCenter;
    f32 mRange;
    void** mBegin;
    void** mEnd;
    void** mCur;
};

// The size of the creature lists (SortByReach).
#ifdef MODULE_SERVER
#define NEAR_MAX 0x41 // the zone's object slots
#else
#define NEAR_MAX 48
#endif

class MoveAlgorithmNull : public MoveAlgorithm {
public:
    MoveAlgorithmNull(SCreature* owner) : MoveAlgorithm(owner) {}
    virtual void Enter();
    virtual void Update();
    virtual int V14();
};

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

// Sets the owner's facing (unless it is locked).
static inline void FaceAngle(SCreature* owner, f32 angle) {
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = angle;
    }
}

// One of 16 directions at random.
static inline void TurnRandom(MoveAlgorithm* m) {
    u8 n = RandomRangeU8(&lbl_801ACAA4, 0, 15);
    f32 a = 6.2831855f * n;
    a *= 0.0625f;
    f32 angle = NormalizeAngle(a);
    FaceAngle(m->mOwner, angle);
}

// Turns the owner toward a point (unless its facing is locked).
static inline void FacePoint(SCreature* owner, Vec2* to) {
    if (owner->mPos != *to) {
        f32 angle;
        fn_800087E0(&angle, &owner->mPos, to);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
    }
}

static inline f32 AngleTo(const Vec2* from, const Vec2* to) {
    f32 a;
    fn_800087E0(&a, from, to);
    return a;
}

MoveAlgorithm::MoveAlgorithm(SCreature* owner) : TState2<SCreature>(owner) {
    mWalked = 0;
    mWalkMode = 2;
    mStopped = 0;
}

// Through an inline, the call result stays a temporary of its own: the
// original multiplies it, not the copied speed (f31).
static inline f32 SpeedOf(SCreature* c) {
    return c->Base()->WalkSpeed(0);
}

void MoveAlgorithm::Sidestep() {
    u32 frames = mOwner->mZone->mFrames;
    f32 speed = SpeedOf(mOwner);
    Vec2 to = mOwner->mPos;
    StepAlongAnglePtr(&to, &mOwner->mFacing, speed * frames);
    if (CanWalkTo(mOwner, mOwner->mZone, &to, 0) && !IsBlockedAt(mOwner, &to)) {
        mOwner->mPos = to;
        SendPos();
        return;
    }
    to = mOwner->mPos;
    Vec2 p = to;
    for (u32 i = 0; i < frames; i++) {
        StepAlongAnglePtr(&p, &mOwner->mFacing, speed);
        if (CanWalkTo(mOwner, mOwner->mZone, &p, 0) && !CreatureAt(mOwner->Base(), &p)) {
            to = p;
        } else {
            if (i == 0) {
                TurnRandom(this);
                return;
            }
            break;
        }
    }
    mOwner->mPos = to;
    SendMove();
}

void MoveAlgorithm::Walk() {
#ifdef MODULE_SERVER
    u32 frames = mOwner->mZone->mFrames;
    u16 id;
    f32 x;
    f32 y;
#else
    u16 id;
    f32 x;
    f32 y;
    u32 frames = mOwner->mZone->mFrames;
#endif
    f32 step = mOwner->Base()->WalkSpeed(0);
    step *= frames;
    Vec2 to = mOwner->mPos;
    StepAlongAnglePtr(&to, &mOwner->mFacing, step);
    mWalked += (u32)step;
    if ((u32)mWalked > 30) {
        int mode = 1;
        if (mWalkMode == 0) {
            mode = 2;
        }
        mWalkMode = mode;
        if (mWalkMode == 2) {
            TurnRandom(this);
        }
        mWalked = 0;
    }
    if (!CanWalkTo(mOwner, mOwner->mZone, &to, 0) || IsBlockedAt(mOwner, &to)) {
        TurnRandom(this);
        return;
    }
    if (mWalkMode == 2) {
        mOwner->mPos = to;
        SendMove();
        return;
    }
    if (mWalkMode == 1) {
        mWalkMode = 0;
        mOwner->mZone->Touch();
        SCreature* owner = mOwner;
        Angle facing = *(Angle*)&owner->mFacing;
#ifdef MODULE_SERVER
        id = owner->mId;
        x = owner->mPos.x;
        y = owner->mPos.y;
#else
        x = owner->mPos.x;
        y = owner->mPos.y;
        id = owner->mId;
#endif
        if (BeginHostMsg(0x188)) {
            HostWriteU16(id);
            HostWriteU8(0);
            HostWriteFloat(x);
            HostWriteFloat(y);
            HostWriteFloat(facing.value);
            EndHostMsg();
        }
    }
}

void MoveAlgorithm::OnConfused() {
    f32 best = 40.0f;
    Vec2 bestPos;
    Vec2 mark;
    CreatureIter it = CreatureIter((Camera*)mOwner->mZone);
    for (; it.mCur < it.mEnd; it.Next()) {
        SCreature* c = (SCreature*)*it.mCur;
        if (!TeamMates(mOwner->Base(), c->Base()) && SameSide(mOwner->Base(), c->Base()) && c->mHp > 0
            && c != mOwner && c->GetMark(&mark)) {
            f32 d = Vec2Distance(&mOwner->mPos, &mark);
            if (d < best) {
                best = d;
                bestPos = mark;
            }
        }
    }
    if (best < 40.0f) {
        FacePoint(mOwner, &bestPos);
        Sidestep();
    } else {
        Walk();
    }
}

void MoveAlgorithm::OnBlocked() {
    TurnRandom(this);
    Sidestep();
}

void MoveAlgorithm::MoveBy(const f32* angle, f32 distance) {
    SCreature* owner = mOwner;
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = *angle;
    }
    StepAlongAnglePtr(&mOwner->mPos, angle, distance);
    SendPos();
}

void MoveAlgorithm::SendMove() {
    mOwner->mZone->Touch();
    SCreature* owner = mOwner;
    Angle facing = *(Angle*)&owner->mFacing;
#ifdef MODULE_SERVER
    u16 id = owner->mId;
    f32 x = owner->mPos.x;
    f32 y = owner->mPos.y;
#else
    f32 x = owner->mPos.x;
    f32 y = owner->mPos.y;
    u16 id = owner->mId;
#endif
    if (BeginHostMsg(0x18A)) {
        HostWriteU16(id);
        HostWriteU8(0);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(facing.value);
        EndHostMsg();
    }
    SlideMoved(mOwner);
}

void MoveAlgorithm::SendPos() {
    mOwner->mZone->Touch();
    SCreature* owner = mOwner;
#ifdef MODULE_SERVER
    u16 id = owner->mId;
    f32 x = owner->mPos.x;
    f32 y = owner->mPos.y;
#else
    f32 x = owner->mPos.x;
    f32 y = owner->mPos.y;
    u16 id = owner->mId;
#endif
    if (BeginHostMsg(0x18D)) {
        HostWriteU16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        EndHostMsg();
    }
    SlideMoved(mOwner);
}

void MoveAlgorithm::ToNull() {
    mOwner->SetMove(new (mOwner) MoveAlgorithmNull(mOwner));
}

SCreature* MoveAlgorithm::FindWatched(SCreature* owner, f32 range) {
    SCreature* near[NEAR_MAX];
    SCreature* found[NEAR_MAX];
    u8 hidden[NEAR_MAX];
    Vec2 pos;
    Vec3 at;
    Vec3 cat;
    Vec2 cp;
    int n = SortByReach(owner, near, range);
    pos = owner->mPos;
    int count = 0;
    f32 radius = owner->Base()->mRadius;
    SZone* zone = owner->mZone;
    Vec2ToXZ(&at, &owner->mPos);
    f32 ground = 0.0f;
    if (zone && ((Camera*)zone)->GetField()) {
        ground = ((Camera*)zone)->GetField()->GroundY(&at, 0.0f);
    }
    for (int i = 0; i < n; i++) {
        SCreature* c = near[i];
        if (ActionId(c) == 2) {
            continue;
        }
        if (c->mHp <= 0 && (int)owner->unk2 != 0x249) {
            continue;
        }
        if (!owner->IsEnemyOf(c)) {
            continue;
        }
        if (((u8*)c->GetStatus())[3] == 5) {
            SMonster* monster = AsMonster(owner);
            if (monster && BrainKind(monster) != 9) {
                continue;
            }
        }
        if (gWorldFlagA && zone->mMap != 0xFE && !(c->mFlags22 & 0x40)) {
            continue;
        }
        Vec2ToXZ(&cat, &c->mPos);
        if (zone && ((Camera*)zone)->GetField()
            && (f32)__fabs(((Camera*)zone)->GetField()->GroundY(&cat, 0.0f) - ground) > 5.0f) {
            continue;
        }
        cp = c->mPos;
        found[count] = c;
        hidden[count] = 0;
        for (int j = 0; j < i; j++) {
            f32 d = DistanceToSegment(&near[j]->mPos, &pos, &cp);
            if (d >= 0.0f && d < radius + near[j]->Base()->mRadius) {
                hidden[count] = 1;
                break;
            }
        }
        count++;
    }
    for (int k = 0; k < count; k++) {
        SCreature* c = found[k];
        if (!c->CanGuard() && !hidden[k]) {
            return c;
        }
    }
    for (int k = 0; k < count; k++) {
        SCreature* c = found[k];
        if (!hidden[k]) {
            return c;
        }
    }
    if (count > 0) {
        return found[0];
    }
    return 0;
}

int MoveAlgorithm::SortByReach(SCreature* c, SCreature** out, f32 range) {
    f32 dists[NEAR_MAX];
    ReachIter it = ReachIter(c->Base(), range, c->mZone);
    int n = 0;
    while (it.mCur < it.mEnd) {
        SCreature* other = (SCreature*)*it.mCur;
        it.Next();
        if (c == other) {
            continue;
        }
        f32 d = ReachDistance(c->Base(), other->Base());
        int k;
        for (k = 0; k < n; k++) {
            if (d < dists[k]) {
                break;
            }
        }
        for (int j = n++; j >= k; j--) {
            out[j] = out[j - 1];
            dists[j] = dists[j - 1];
        }
        out[k] = other;
        dists[k] = d;
    }
    return n;
}

void MoveAlgorithm::MoveToward(const Vec2* to, f32 margin, int flag) {
    SZone* zone = mOwner->mZone;
    f32 distance = Vec2Distance(&mOwner->mPos, to) - margin;
    Angle dir;
    f32 d;
    fn_800087E0(&d, &mOwner->mPos, to);
    dir.value = d;
    f32 diff = dir.Distance(*(Angle*)&mOwner->mFacing);
    if (!IsAngleNear(dir.value, mOwner->mFacing, 0.17453294f)) {
        if (dir.Direction(*(Angle*)&mOwner->mFacing) > 0.0f) {
            dir += diff / 2.0f;
        } else {
            dir -= diff / 2.0f;
        }
    }
    int frames = zone->mFrames;
    f32 step = mOwner->Base()->WalkSpeed(0);
    step *= frames;
    if (step > distance) {
        step = distance;
    }
    if (HitWall(distance)) {
        return;
    }
    if (StopByCreature(flag, &dir)) {
        return;
    }
    u16 type = mOwner->mType;
    if (type == 0x8014 || type == 0x8011) {
        if ((u32)m8 > 60) {
            flag = 1;
        }
        if ((u32)mStopped > 60) {
            flag = 1;
        }
    }
    if (type == 0x8014 || type == 0x8011) {
        Vec2 t = *to;
        if (Steer(dir, flag, &t, step, distance)) {
            return;
        }
    } else {
        Vec2 t = *to;
        if (Straight(dir, flag, &t, step, distance)) {
            return;
        }
    }
    m8 += zone->mFrames;
    if ((u32)m8 >= 120) {
        mOwner->CallMethod("onStopByCreature", 0, 0);
    }
}

// The zone goes through a local before each V54 call: the original loads the
// first one before the wall test, and the later ones fix the register order.
u8 MoveAlgorithm::Steer(Angle dir, int flag, Vec2* to, f32 step, f32 distance) {
    SZone* zone = mOwner->mZone;
    int mode = 2;
    if (!(mWallFrames > 0)) {
        mode = 0;
    }
    if (mOwner->V54(zone, step, &dir.value, &dir.value, &distance, mode, flag)) {
        Vec2 p = mOwner->mPos;
        StepAlongAnglePtr(&p, &dir.value, distance);
        f32 now = Vec2Distance(&mOwner->mPos, to);
        if (Vec2Distance(&p, to) < now) {
            if ((distance > 1.0 && mode == 0) || mode == 2) {
                MoveBy(&dir.value, distance);
                m8 = 0;
                mA = 0;
                return 1;
            }
        }
    }
    if (mStopped <= 0) {
        return 0;
    }
    dir.value = AngleTo(&mOwner->mPos, to);
    if (dir.Direction(*(Angle*)&mOwner->mFacing) > 0.0f) {
        dir += 1.5707964f;
    } else {
        dir -= 1.5707964f;
    }
    zone = mOwner->mZone;
    if (mOwner->V54(zone, step, &dir.value, &dir.value, &distance, 2, 1)) {
        MoveBy(&dir.value, distance);
        m8 = 0;
        mA = 0;
        return 1;
    }
    dir.value = AngleTo(&mOwner->mPos, to);
    if (dir.Direction(*(Angle*)&mOwner->mFacing) > 0.0f) {
        dir -= 1.5707964f;
    } else {
        dir += 1.5707964f;
    }
    zone = mOwner->mZone;
    if (mOwner->V54(zone, step, &dir.value, &dir.value, &distance, 2, 1)) {
        MoveBy(&dir.value, distance);
        m8 = 0;
        mA = 0;
        return 1;
    }
    return 0;
}

u8 MoveAlgorithm::Straight(Angle dir, int flag, Vec2* to, f32 step, f32 distance) {
    if (mOwner->V54(mOwner->mZone, step, &dir.value, &dir.value, &distance, 2, flag)) {
        Vec2 p = mOwner->mPos;
        StepAlongAnglePtr(&p, &dir.value, distance);
        f32 now = Vec2Distance(&mOwner->mPos, to);
        if (Vec2Distance(&p, to) < now) {
            MoveBy(&dir.value, distance);
            m8 = 0;
            mA = 0;
            return 1;
        }
    }
    return 0;
}

static inline u8 Blocked(SZone* zone, Vec3* at, s16* area, f32 radius) {
    CameraField* field = ((Camera*)zone)->GetField();
    return FieldBlocked(field, at, area, 4, radius);
}

u8 MoveAlgorithm::HitWall(f32 distance) {
    if (!mOwner->V5C()) {
        return 0;
    }
    SZone* zone = mOwner->mZone;
    f32 step = SlideStep(mOwner, distance);
    Vec2 p = mOwner->mPos;
    StepAlongAnglePtr(&p, &mOwner->mFacing, step);
    Vec3 at;
    Vec2ToXZ(&at, &p);
    SCreature* owner = mOwner;
    if (!Blocked(zone, &at, &owner->mArea, owner->Base()->mRadius)) {
        mWallFrames += zone->mFrames;
        if ((u32)mWallFrames >= 30) {
            mWallFrames = 0;
            mOwner->CallMethod("onStopByWall", 0, 0);
            return 1;
        }
        ScriptValue r = mOwner->CallMethod("onHitByWall", 0, 0);
        if (r.ToInt() == 1) {
            return 1;
        }
    } else {
        mWallFrames = 0;
    }
    return 0;
}

// Read through an inline, the radius is numbered before the 5.0f constant
// and gets f1 (the constant f0), as in the original.
static inline f32 RadiusOf(SCreature* c) {
    return c->Base()->mRadius;
}

u8 MoveAlgorithm::StopByCreature(int flag, Angle* dir) {
    SZone* zone = mOwner->mZone;
    s16 stopped = mStopped;
    mStopped = 0;
    NearIter it = NearIter(&mOwner->mPos, 5.0f * RadiusOf(mOwner), mOwner->mZone);
    for (; it.mCur < it.mEnd; it.Next()) {
        SCreature* c = (SCreature*)*it.mCur;
        SCreature* owner = mOwner;
        if (owner == c) {
            continue;
        }
        switch (flag) {
        case 0:
            break;
        case 1:
            if (c->mType & 0x10) {
                continue;
            }
            break;
        case 2:
            break;
        case 3:
            continue;
        }
        if (CreatureDistance(owner->Base(), c->Base()) < 1.0 + (owner->Base()->mRadius + c->Base()->mRadius)) {
            f32 a;
            fn_800087E0(&a, &mOwner->mPos, &c->mPos);
            if (IsAngleNear(dir->value, a, 1.0471976f)) {
                mStopped = stopped + zone->mFrames;
                break;
            }
        }
    }
    if ((u32)mStopped >= 120) {
        mStopped = 0;
        mOwner->CallMethod("onStopByCreature", 0, 0);
        return 1;
    }
    return 0;
}

void MoveAlgorithm::Call(SCreature* caller, SCreature* called, s8 near, f32 range) {
    SCreature* list[NEAR_MAX];
    int n = SortByReach(caller, list, range);
    for (int i = 0; i < n; i++) {
        SCreature* c = list[i];
        if (c->mHp <= 0) {
            continue;
        }
        if (!(c->mType & 0x20) && !(c->mType & 0x40)) {
            continue;
        }
        if (c->CanGuard()) {
            continue;
        }
        if (c->V70()) {
            continue;
        }
        if (ActionId(c) != 1) {
            continue;
        }
        switch (c->mMove->V14()) {
        case 4:
        case 5:
        case 10:
            break;
        default:
            continue;
        }
        if (near) {
            c->OnCalledForEnemy(called);
            return;
        }
        c->OnHearHandbell(called);
    }
}
