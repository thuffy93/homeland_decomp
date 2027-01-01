// SMonster (server and alone; type 0x8020): a monster. It marks the players
// it has met (2 bits each), keeps the player it is fighting (mTarget) and
// faces it, and answers the players' turns through its script
// (onActionTurn, onHaveRemoteAction, onEscaped); a player's agility against
// its own decides whether it gets to act first. Its allies within
// mCallRange join its fights. When it falls it shares its exp (and money)
// among the players near it (message 0x26E) and may drop a box holding
// what it stole. Placeholder names.
// V10C, V114, V120, V128, CanGuard, V70 and GetWatchers are const methods: the
// original hoists the first load from this above the prologue stores, which
// MWCC only does for a const this.
#include "game/MaxPlayers.h"
#include "types.h"
#include "game/HostRodata.h"

#ifdef MODULE_SERVER
#define MARK_PLAYERS 0x23
#else
#define MARK_PLAYERS 0x12
#endif

// The 2-bit marks (MonsterList480.cpp).
struct MonsterList480 {
    MonsterList480();
    void Set(int i, int mark);
    int Get(int i);
    void Clear();

    u8 mBits[(MARK_PLAYERS * 2 + 7) / 8];
};
#define SMONSTER_MARKS
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Condition.h"
#include "game/Phenomenon.h"
#include "game/ManualMsgSender.h"
#include "game/Random.h"
#include "game/main/mpsStream.h"
#ifdef MODULE_SERVER
#include "game/GodState.h"
#endif

#ifdef MODULE_SERVER
#define SameTeam OnSameTeam
#define CreatureSpeed CreatureBaseSpeed
#else
#define SameTeam OnSameTeam
#define CreatureSpeed CreatureBaseSpeed
#endif

struct ScriptValue {
    ScriptValue() {}
    static ScriptValue Make(int raw);
    int mRaw;
};
int ScriptRawOf(void* p);
void GiftPrepare(SCreature* owner);
SCreature* ResolveFirst(SCreature* c);
u8 WorldQuery1();
int TeamCall1173DC(s16 map);
void ZoneOccupied(void* who, int team);
int MonsterStat28(int monster);
int MonsterStat29(int monster);
int BrainKind(void* brain);
void MonsterStop(SMonster* m, int cause);
void SMonsterLeft(SMonster* m, SCreature* player, int cause);
extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
CCreature* ObjArrayFindById(void* objects, u16 id);
u8 SameTeam(SCreature* a, SCreature* b);
f32 CreatureSpeed(SCreature* c);
IdPair* QueuedPairFor(SActionQueue* queue, u16 id); // the pair queued for a creature
bool IsPlayerBoundBy(const SCreature* player, const SCreature* monster);  // the player fights it (SPlayer.cpp)
void UnbindPlayerFrom(SCreature* player, SCreature* monster, int cause, int b); // the player stops fighting it
u8 AddPlayerPreBinder(SCreature* player, SCreature* monster);  // the player may fight it
void UnprebindPlayerFrom(SCreature* player, SCreature* monster, int cause); // the player leaves it
u8 MonsterPreBindPlayer(SMonster* m, SCreature* player, u8 force);
void MonsterUnprebindPlayer(SMonster* m, SCreature* player, int cause);
void MonsterMissSwing(SMonster* m, SCreature* target);
s16 MonsterCopyClass(SMonster* m);
}
extern u8 gNetObjects[];
extern "C" double floor(double x);
extern "C" double ceil(double x);

// The host's message sender (as STechnique.cpp declares it).
class SManualMsgSender : public ManualMsgSender {
public:
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};
extern SManualMsgSender gSManualMsgSender;

// Not moving (MoveAlgorithmNull.cpp).
class MoveAlgorithmNull : public MoveAlgorithm {
public:
    MoveAlgorithmNull(SCreature* owner) : MoveAlgorithm(owner) {}
    virtual void Enter();
    virtual void Update();
    virtual int V14();
};

// A walk over the creatures in the object table (ObjectIters00B71C.cpp).
struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
};

// The creatures near a point (ObjectIters00B71C.cpp).
struct NearIter {
    NearIter(const Vec2* center, f32 radius, void* table);
    void Next();

    Vec2 mCenter;
    f32 mRadius;
    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
};

static inline const MonsterStats& Stats(int kind) {
    if (kind < 0x27 || kind > 0x147) {
        HANG();
    }
    const MonsterStats* base = gMonsterStats - 0x27;
    return base[kind];
}

// The money a monster of a kind carries. By value: the original folds the
// field into the table's base (lwzx), which a MonsterStats& does not give.
static inline int MoneyOf(int kind) {
    if (kind < 0x27 || kind > 0x147) {
        HANG();
    }
    return (gMonsterStats - 0x27)[kind].mMoney;
}

static inline int ActionId(const SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

static inline f32 Interp(const f32* xs, const f32* ys, f32 x) {
    int i;
    for (i = 0; i < 4; i++) {
        if (x <= xs[i]) {
            break;
        }
    }
    if (i == 0) {
        return ys[i];
    }
    if (i == 4) {
        return ys[3];
    }
    f32 y1 = ys[i];
    f32 x1 = xs[i];
    f32 y0 = ys[i - 1];
    f32 x0 = xs[i - 1];
    return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
}

static inline f32 FloorF(f32 x) {
    return floor(x);
}

static inline f32 CeilF(f32 x) {
    return ceil(x);
}

// (as SCondition.cpp's RoundF)
static inline f32 RoundF(f32 x) {
    return x >= 0.0f ? FloorF(0.5f + x) : CeilF(x - 0.5f);
}

static inline f32 Sqrt(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

SMonster::SMonster(int kind) : SCreature(0x8020, kind) {
    mMoveOwner = this;
    mMove = 0;
    ChangeMove(new (this) MoveAlgorithmNull(this));
    mActionStates.Change(0);
    mAliveStates.Change(0);
    mLevel = Stats(kind).mLevel;
    mPair = gNoIdPair;
    mLastId = 0xFFFF;
    mTarget = 0xFFFF;
    mDropped = 0;
    mEvent = 0xFFFF;
    mStayHome = 0;
    mHasStolen = 0;
    mStolenItem = 0;
    switch ((u8)BrainKind(this)) {
    case 15:
        mHasStolen = 1;
        break;
    case 8:
        *(u8*)&mCopyClass = 0;
        break;
    case 27:
    case 28:
        mCopyClass = -1;
        mCopyKind = kind;
        break;
    case 6:
        mCopyClass = 0;
        mFlags23 |= 0x40;
        break;
    }
    mLastAttacker = 0xFFFF;
    mOccupyOnFall = 0;
    mCallRange = 12.0f;
}

SMonster::~SMonster() {
    if (mZone) {
        OnEscaped();
    }
    mActionStates.Change(0);
    ClearEvent();
}

void SMonster::ClearEvent() {
    mZone->RewindEvent(mEvent);
    mEvent = 0xFFFF;
    mStayHome = 0;
}

// What the senders are given, as in SCreature.cpp: by-value getters give both
// modules' load order from one source. KindOf returns a reference, as in
// SSubPlayer.cpp. Placeholder names.
static inline Vec2 PosOf(const SCreature* c) { return c->mPos; }
static inline Angle FacingOf(const SCreature* c) { return *(const Angle*)&c->mFacing; }
static inline s16 HpOf(const SCreature* c) { return c->mHp; }
static inline const u16& KindOf(const SCreature* c) { return c->mModelId; }

// Message 0x17F: a monster appears.
static inline void SendMonster(u16 id, const Vec2& pos, const Angle& facing, f32 speed, u16 kind, u32 look, u8 m44,
                               s8 m161, s8 m162, f32 m58, f32 m5C, u8 noWarp, s16 hp, u32 mask, s8 m4A, s8 m165,
                               u8 state, u16 m24, u8 m160, s8 active) {
    if (BeginHostMsg(0x17F)) {
        HostWriteU16(id);
        HostWriteFloat(pos.x);
        HostWriteFloat(pos.y);
        HostWriteFloat(facing.value);
        HostWriteFloat(speed);
        HostWriteU16(kind);
        HostWriteU32(look);
        HostWriteU8(m44);
        HostWriteS8(m161);
        HostWriteS8(m162);
        HostWriteFloat(m58);
        HostWriteFloat(m5C);
        HostWriteU8(noWarp);
        HostWriteS16(hp);
        HostWriteU32(mask);
        HostWriteS8(m4A);
        HostWriteS8(m165);
        HostWriteU8(state);
        HostWriteU16(m24);
        HostWriteU8(m160);
        HostWriteS8(active);
        EndHostMsg();
    }
}

// Message 0x1F4: a creature's team.
static inline void SendTeam(u16 id, s8 team) {
    if (BeginHostMsg(0x1F4)) {
        HostWriteU16(id);
        HostWriteS8(team);
        EndHostMsg();
    }
}

// Message 0x26B: the fight with a monster ends.
static inline void SendFightEnd(u16 id) {
    if (BeginHostMsg(0x26B)) {
        HostWriteU16(id);
        EndHostMsg();
    }
}

// Message 0x26C: a player challenges a monster.
static inline void SendChallenge(u16 id, u16 who) {
    if (BeginHostMsg(0x26C)) {
        HostWriteU16(id);
        HostWriteU16(who);
        EndHostMsg();
    }
}

// Message 0x26D: a player leaves a monster.
static inline void SendLeft(u16 id, u16 who) {
    if (BeginHostMsg(0x26D)) {
        HostWriteU16(id);
        HostWriteU16(who);
        EndHostMsg();
    }
}

// Tells the clients about it, and its team.
void SMonster::V90(int noWarp) {
    u32 look = 0;
    memcpy(&look, &unk21, 3);
    SendMonster(Base()->GetId(), PosOf(this), FacingOf(this), CreatureSpeed(this), KindOf(this), look, mAnimOverride, mExpression,
                mKnockback, mKnockbackDistance, mKnockbackPower, noWarp, HpOf(this), mParams.GetMask(), mGuarding, mMeditating, mState40, mForm, mTransformKind,
                mActive49);
    if (WorldQuery1()) {
        SendTeam(Base()->GetId(), mTeam);
    }
}

int SMonster::GetHitBonus() {
    return *(const s8*)&Stats(mModelId).unk14[4];
}

int SMonster::GetEvadeBonus() {
    return *(const s8*)&Stats(mModelId).unk14[5];
}

int SMonster::V30() {
    return MonsterStat14(Stats(mModelId));
}

int SMonster::V34() {
    return MonsterStat16(Stats(mModelId));
}

u8 SMonster::CanEscape(Angle* dir) {
    return RandomRangeF32(&gRandom, 0.0f, 1.0f) < 0.9f;
}

// A creature it watched escaped: its script may answer (onEscaped).
void SMonster::OnWatchedEscaped(SCreature* who) {
    SPlayer* player = WorldKeyB(who);
    if (ActionId(this) != 2 && mHp > 0 && VB8() && !V4C()->IsActionLocked()) {
        mPair = *QueuedPairFor(&mZone->mActions, player->mId);
        ScriptValue arg = ScriptValue::Make(ScriptRawOf(player->ScriptSelf()));
        CallMethod("onEscaped", 1, (int)&arg);
        if (!HasQueuedAction()) {
            mPair = gNoIdPair;
        }
    }
}

// Whether a creature is free to act (as MoveAlgorithmFollow.cpp has it).
static inline bool CanMove(SCreature* c) {
    bool ok = !c->V4C()->IsActionBlocked();
    if (ok) {
        ok = c->mHp > 0;
    }
    if (ok) {
        ok = !c->CanGuard();
    }
    if (ok) {
        u8 m = (c->mType >> 5) & 1;
        if (m) {
            m = c->V70();
        }
        ok = !m;
    }
    if (ok) {
        bool h = c->V74();
        if (!h) {
            h = c->V78();
        }
        ok = !h;
    }
    if (ok) {
        ok = !(c->mFlags23 & 8);
    }
    if (ok) {
        ok = c->mNoWarp <= 0;
    }
    if (ok) {
        ActionStateSCreature* state = c->mActionStates.Cur();
        bool busy = state != 0;
        if (busy) {
            busy = state->V18();
        }
        ok = !busy;
    }
    if (ok) {
        u16 kind = c->mModelId;
        bool big = kind == 0x10E;
        if (!big) {
            big = kind == 0x10F;
        }
        ok = !big;
    }
    return ok;
}

// Found an enemy: its allies near it that are free watch it too.
int SMonster::Watch(SCreature* target) {
    int result = SCreature::Watch(target);
    NearIter it = NearIter(&mPos, mCallRange, mZone);
    while (it.mCur < it.mEnd) {
        SCreature* ally = ((*it.mCur)->mType & 0x20) ? *it.mCur : 0;
        it.Next();
        if (ally && ally != this) {
            if (CanMove(ally) && ActionId(ally) != 2 && ally->mParams.mSlots[1] != 1 && ally->IsEnemyOf(target)) {
                ally->SCreature::Watch(target);
            }
        }
    }
    return result;
}

// A player's remote action (onHaveRemoteAction), unless it dodges first.
void SMonster::V134(SCreature* helper) {
    if (SameTeam(this, helper)) {
        return;
    }
    if (ActionId(this) == 2 || mHp <= 0) {
        return;
    }
    SPlayer* player = WorldKeyB(helper);
    if (player->mParams.mSlots[3] == 5) {
        Base()->GetAgility();
        if (RandomChanceF32(&gRandom, 0.4f)) {
            return;
        }
    }
    if (!VB8()) {
        return;
    }
    mPair = *QueuedPairFor(&mZone->mActions, player->mId);
    if (!CanGuard() && !V70() && mParams.mSlots[2] == 4) {
        mPair = gNoIdPair;
        return;
    }
    if (!ActConfused()) {
        ScriptValue arg = ScriptValue::Make(ScriptRawOf(player->ScriptSelf()));
        CallMethod("onHaveRemoteAction", 1, (int)&arg);
        if (!HasQueuedAction()) {
            mPair = gNoIdPair;
        }
    }
}

// A player's turn: the first time, its agility against the player's
// decides whether it acts (onActionTurn).
void SMonster::OnActionTurn(SCreature* player) {
    if (!player) {
        HANG();
    }
    if (ActionId(this) == 2 || mHp <= 0) {
        return;
    }
    if (!Fights(player) && !V130(player)) {
        HANG();
    }
    if (player->mParams.mSlots[3] == 5) {
        Base()->GetAgility();
        if (RandomChanceF32(&gRandom, 0.4f)) {
            return;
        }
    }
    IdPair pair = *QueuedPairFor(&mZone->mActions, player->mId);
    int index = ((SPlayer*)player)->mPlayerIndex;
    bool acts;
    if (mMarks.Get(index)) {
        acts = 1;
    } else {
        SCreature* target = 0;
        SCreature* c = mZone->Find(mTarget);
        if (c) {
            target = (c->mType & 0x10) ? c : 0;
        }
        if (target == player) {
            acts = 1;
        } else {
            f32 xs[4] = {-40.0f, -7.0f, 7.0f, 35.0f};
            f32 ys[4] = {0.4f, 0.69f, 0.71f, 0.95f};
            f32 diff = (u8)player->Base()->GetAgility() - (u8)Base()->GetAgility();
            acts = RandomChanceF32(&gRandom, 1.0f - Interp(xs, ys, diff));
        }
        mMarks.Set(index, 1);
    }
    if (acts && VB8()) {
        mPair = pair;
        if (!ActConfused()) {
            ScriptValue arg = ScriptValue::Make(ScriptRawOf(player->ScriptSelf()));
            CallMethod("onActionTurn", 1, (int)&arg);
            if (!HasQueuedAction()) {
                mPair = gNoIdPair;
                if (!CanGuard() && V70()) {
                    Face(player);
                }
            }
        }
    }
}

void SMonster::V94() {
    Tick();
    if (mActionStates.mCurrent) {
        mActionStates.mCurrent->Update(mActionStates.mOwner);
    }
    if (mAliveStates.mCurrent) {
        mAliveStates.mCurrent->Update(mAliveStates.mOwner);
    }
    TickTimers();
    NopC7B5C();
}

void SMonster::UpdateMove() {
    SCreature::UpdateMove();
}

void SMonster::OnAsk(SCreature* asker) {
}

void SMonster::Escape() {
    if (ActionId(this) != 1) {
        SetAction(new (this) StateSCreatureNormal);
    }
}

void SMonster::EnterZone(SZone* zone, const Vec2& pos) {
    SCreature::EnterZone(zone, pos);
    if (WorldQuery1()) {
        mTeam = TeamCall1173DC(zone->MapId());
    }
}

// It can be acted on (placeholder).
bool SMonster::V10C() const {
    if (mAbsentFlags != 0 || mHp <= 0 || mWarpCount != 0 || mNoWarp > 0 || ActionId(this) == 2 || ActionId(this) == 9) {
        return 0;
    }
    return 1;
}

bool SMonster::V110(const SCreature* other) const {
    if (other->mType & 0x10) {
        return other->V110(this);
    }
    return 0;
}

// The players fighting it.
u8 SMonster::V114() const {
    u8 count = 0;
    ObjectRange range = ObjectRange(mZone, 0, MARK_PLAYERS);
    while (range.mCur < range.mEnd) {
        if (IsPlayerBoundBy(*range.mCur, this)) {
            count++;
        }
        range.Next();
    }
    return count;
}

u8 SMonster::CanGuard() const {
    ObjectRange range = ObjectRange(mZone, 0, MARK_PLAYERS);
    while (range.mCur < range.mEnd) {
        if (IsPlayerBoundBy(*range.mCur, this)) {
            return 1;
        }
        range.Next();
    }
    return 0;
}

bool SMonster::Fights(const SCreature* player) const {
    if (player->mType & 0x10) {
        return IsPlayerBoundBy(player, this);
    }
    return 0;
}

// A player starts fighting it.
void SMonster::TakeTurn(SCreature* player) {
    if (!(player->mType & 0x10)) {
        HANG();
    }
    if (GetStatus()->mState == 0x10 || GetStatus()->mState == 0x12) {
        GiftPrepare(this);
    }
    if ((u8)V114() == 1) {
        SetSlot(6, 0);
        if (mMeditating) {
            EndActing(true);
        }
        if (!V4C()->IsActionBlocked()) {
            ActionStateSCreature* state = mActionStates.Cur();
            if (!(state ? state->V18() : false)) {
                mTarget = player->mId;
                if (player) {
                    Vec2* to = &player->mPos;
                    if (mPos != *to) {
                        f32 angle;
                        fn_800087E0(&angle, &mPos, to);
                        if (!(mFlags23 & 0x10)) {
                            mFacing = angle;
                        }
                    }
                }
                mMovesFirst = 1;
                f32 chance = EscapeChance(player);
                if (RandomChanceF32(&gRandom, chance)) {
                    OnActionTurn(player);
                }
                return;
            }
        }
        mMovesFirst = 0;
    }
}

// A player stopped fighting it.
void SMonster::Leave(SCreature* player, int cause) {
    if (!(player->mType & 0x10)) {
        HANG();
    }
    mMarks.Set(((SPlayer*)player)->mPlayerIndex, 0);
    if (!CanGuard()) {
        if (cause != 1) {
            MonsterStop(this, 5);
        }
        ClearSlot(6);
        if (mGuarding) {
            StopGuard(0);
        }
        if (!HasQueuedAction() && !V70()) {
            Behave();
        }
    }
    if (!HasQueuedAction()) {
        FaceTarget();
    }
}

void SMonster::OnEscaped() {
    V11C(1);
    MonsterStop(this, 7);
}

// The fight ends (0x26B): every player fighting it stops.
void SMonster::V11C(int cause) {
    if (!mZone) {
        HANG();
    }
    if (CanGuard()) {
        mZone->Touch();
        SendFightEnd(Base()->GetId());
    }
    ObjectRange range = ObjectRange(mZone, 0, MARK_PLAYERS);
    while (range.mCur < range.mEnd) {
        SCreature* player = *range.mCur;
        if (IsPlayerBoundBy(player, this)) {
            UnbindPlayerFrom(player, this, cause, 0);
        }
        range.Next();
    }
}

// Whether it has met the player (mark 1 or 2).
int RelationC6550(void* monster, const void* player) {
    int index = ((const SPlayer*)player)->mPlayerIndex;
    switch (((SMonster*)monster)->mMarks.Get(index)) {
    case 1:
    case 2:
        return 1;
    }
    return 0;
}

// Picks the player to fight from two candidates.
// (ChooseTarget, V120 and FaceTarget are built at optimization level 2.)
#pragma push
#pragma optimization_level 2
void SMonster::ChooseTarget(u16 a, u16 b) {
    if (!CanGuard() && !V70()) {
        HANG();
    }
    mMarks.Clear();
    SPlayer* target = 0;
    SCreature* c = mZone->Find(b);
    if (c && (Fights(c) || V130(c))) {
        target = WorldKeyB(c);
    }
    if (a != 0xFFFF) {
        c = mZone->Find(a);
        if (c && (c->mType & 0x10) && (Fights(c) || V130(c))) {
            target = WorldKeyB(c);
        }
    }
    if (target) {
        mTarget = target->mId;
    } else {
        mTarget = 0xFFFF;
    }
}

SCreature* SMonster::V120() const {
    SCreature* c = mZone->Find(mTarget);
    if (c && c->mHp > 0 && (Fights(c) || V130(c))) {
        return c;
    }
    return 0;
}

// Faces the player it fights, choosing another when that one is gone.
void SMonster::FaceTarget() {
    if (!(CanGuard() || V70()) || mHp <= 0 || V4C()->IsActionBlocked()) {
        return;
    }
    SCreature* c = mZone->Find(mTarget);
    if (!c || c->mHp <= 0) {
        mTarget = 0xFFFF;
        // Only the first watcher is ever looked at (the original is laid
        // out as a loop that always stops after it). The empty count is
        // stored before the copy, as in the original.
        SCreatureList list(0);
        list = GetWatchers(3);
        for (int i = 0; i < list.mCount; i++) {
            if (list[i]->mHp > 0) {
                mTarget = WorldKeyB(list[i])->mId;
            }
            break;
        }
    }
    SCreature* target = mZone->Find(mTarget);
    if (target) {
        Face(target);
    }
}
#pragma pop

// The chance a player who starts fighting it gets the first turn.
f32 SMonster::EscapeChance(SCreature* player) {
    f32 xs[4] = {-20.0f, -5.0f, 5.0f, 15.0f};
    f32 ys[4] = {0.05f, 0.12f, 0.13f, 0.6f};
    f32 diff = (u8)Base()->GetAgility() - (u8)player->Base()->GetAgility();
    return Interp(xs, ys, diff);
}

// The players fighting it (flag 1) and near it (flag 2).
SCreatureList SMonster::GetWatchers(int flags) const {
    SCreatureList list;
    list.mCount = 0;
    ObjectRange range = ObjectRange(mZone, 0, MARK_PLAYERS);
    int fighting = flags & 1;
    int near = flags & 2;
    while (range.mCur < range.mEnd) {
        if (fighting && IsPlayerBoundBy(*range.mCur, this)) {
            list.mItems[list.mCount++] = *range.mCur;
            if (list.mCount > SCreatureList::MAX) {
                HANG();
            }
        }
        if (near && (*range.mCur)->V130(this)) {
            list.mItems[list.mCount++] = *range.mCur;
            if (list.mCount > SCreatureList::MAX) {
                HANG();
            }
        }
        range.Next();
    }
    return list;
}

bool SMonster::V128() const {
    if (mAbsentFlags != 0 || mHp <= 0 || mNoWarp > 0 || ActionId(this) == 2 || ActionId(this) == 9) {
        return 0;
    }
    return 1;
}

bool SMonster::V12C(const SCreature* other) const {
    if (other->mType & 0x10) {
        return other->V110(this);
    }
    return 0;
}

u8 SMonster::V70() const {
    ObjectRange range = ObjectRange(mZone, 0, MARK_PLAYERS);
    while (range.mCur < range.mEnd) {
        if ((*range.mCur)->V130(this)) {
            return 1;
        }
        range.Next();
    }
    return 0;
}

bool SMonster::V130(const SCreature* other) const {
    if (other->mType & 0x10) {
        return other->V130(this);
    }
    return 0;
}

// A player challenges it (0x26C): they fight from now on.
static inline SPlayer* FirstPlayer(SCreature* c) { return WorldKeyB(ResolveFirst(c)); }
extern "C" u8 MonsterPreBindPlayer(SMonster* m, SCreature* player, u8 force) {
    if (m->HasQueuedAction()) {
        return 0;
    }
    if (!player) {
        HANG();
    }
    u8 near = m->V70();
    SPlayer* p = FirstPlayer(player);
    if (!m->InReach(p)) {
        return 0;
    }
    if (!AddPlayerPreBinder(p, m)) {
        return 0;
    }
    if (force || (!near && !m->CanGuard())) {
        m->mTarget = p->mId;
        m->FaceTarget();
    }
    m->StartAction();
    m->mMarks.Set(p->mPlayerIndex, 1);
    m->mZone->Touch();
    SendChallenge(m->Base()->GetId(), p->Base()->GetId());
    return 1;
}

// A player leaves it (0x26D).
void SMonsterLeft(SMonster* m, SCreature* player, int cause) {
    m->mMarks.Set(((SPlayer*)player)->mPlayerIndex, 0);
    if (cause != 1 && !m->HasQueuedAction()) {
        m->FaceTarget();
    }
    m->mZone->Touch();
    SendLeft(m->Base()->GetId(), player->Base()->GetId());
    if (cause != 0 && cause != 1 && !m->HasQueuedAction() && !m->CanGuard() && !m->V70()) {
        m->Behave();
    }
}

extern "C" void MonsterUnprebindPlayer(SMonster* m, SCreature* player, int cause) {
    if (!player) {
        HANG();
    }
    if (m->V130(player)) {
        UnprebindPlayerFrom(player, m, cause);
    }
}

// Every player near it leaves it.
void MonsterStop(SMonster* m, int cause) {
    ObjectRange range = ObjectRange(m->mZone, 0, MARK_PLAYERS);
    while (range.mCur < range.mEnd) {
        SCreature* player = *range.mCur;
        range.Next();
        if (player->V130(m)) {
            MonsterUnprebindPlayer(m, player, cause);
        }
    }
}

void SMonster::SwitchTarget(SCreature* from, SCreature* to) {
    if (!from) {
        HANG();
    }
    if (!to) {
        HANG();
    }
    u8 was = 0;
    if (mTarget == from->mId) {
        was = 1;
    }
    MonsterUnprebindPlayer(this, from, 1);
    if (was) {
        MonsterPreBindPlayer(this, to, 1);
    } else {
        MonsterPreBindPlayer(this, to, 0);
    }
    if (!HasQueuedAction() && !CanGuard() && !V70()) {
        Behave();
    }
}

void SMonster::OnTechniqueTarget(SCreature* target) {
    SCreature::OnTechniqueTarget(target);
}

void SMonster::Act(u16 target, int* kind) {
    if (CanGuard() || V70()) {
        ChooseTarget(target, mLastId);
    }
    FaceTarget();
    if (mLastId != 0xFFFF) {
        mLastId = 0xFFFF;
    }
    s8 count;
    SCreature* allies[CAMERA_SLOTS];
    CollectTargetedAllies(&count, allies);
    NotifyAllies(count, allies, (ActionKind*)kind);
    NopC7B58();
    Escape();
    if ((kind[0] != 1 || (u32)kind[1] != 0x94) && !CanGuard() && !V70()) {
        Behave();
    }
}

void SMonster::ActFailed(u16 target) {
    Escape();
    FaceTarget();
    if (!CanGuard() && !V70()) {
        Behave();
    }
}

bool SMonster::VB8() {
    return !HasQueuedAction();
}

// Fallen: shares its exp, maybe drops a box.
void SMonster::OnHpZero() {
    OnEscaped();
    ShareExp();
    if (mOccupyOnFall) {
        SPlayer* by = LastAttacker();
        int team = -1;
        if (by) {
            team = by->mTeam;
            if (team == -1) {
                HANG();
            }
        }
        ZoneOccupied(this, team);
        ((AliveStateSCreatureHPZero*)AliveStateSCreature::Expect(&mAliveStates, 2))->Reset();
        if (mFlags22 & 0x80) {
            HANG();
        }
    }
    if (!mDropped) {
        if (mStolenItem != 0 || RandomPercent(&gRandom, (u8)MonsterStat29(mModelId))) {
            int dir = (int)(0.19634955f + (mFacing * 16.0f) / 6.2831855f) % 16;
            SZone* zone = mZone;
            SAbioBoxUnstable* box = (SAbioBoxUnstable*)zone->CreateBox(dir, &mPos, MonsterStat28(mModelId));
            if (box) {
                mDropped = 1;
                u16 stolen = mStolenItem;
                if (stolen) {
                    box->mState = 1;
                    box->mPending = stolen;
                    mStolenItem = 0;
                }
            }
        }
    }
    SCreature::OnHpZero();
}

void SMonster::OnDamaged(SCreature* by, s16 amount, s16 power, u8* result, u8 show) {
    SCreature::OnDamaged(by, amount, power, result, show);
    if (by && (by->mType & 0x10) && !SameTeam(this, by)) {
        mLastAttacker = by->mId;
    }
}

extern "C" void MonsterMissSwing(SMonster* m, SCreature* target) {
    m->SetAction(new (m) StateSMonsterMissSwing(m, target->mId));
}

SPlayer* SMonster::LastAttacker() {
    CCreature* c = ObjArrayFindById(gNetObjects, mLastAttacker);
    if (c) {
        return WorldKeyB(c);
    }
    return 0;
}

// Shares its exp (and money, with the players of type 0x8011) among the
// players near it, by the square root of their number (0x26E).
void SMonster::ShareExp() {
    u32 count = 0;
    u16 ids[SCreatureList::MAX];
    NearIter it = NearIter(&mPos, 25.0f, mZone);
    while (it.mCur < it.mEnd) {
        SCreature* c = *it.mCur;
        if (c->mHp > 0 && !SameTeam(this, c) && (c->mType == 0x8011 || c->mType == 0x8014)) {
            ids[count++] = c->mId;
        }
        it.Next();
    }
    int exp = 0;
    int money = 0;
    if (count) {
        int base = (f32)MonsterExp(Stats(mModelId));
#ifdef MODULE_SERVER
        gActingList.mHandler.AddPoints(base / 3 + 1);
#endif
        if (base > 0) {
            f32 share = (f32)base / Sqrt((f32)count);
            exp = RoundF(share);
            if (exp == 0) {
                exp = 1;
            }
        }
        if (MoneyOf(mModelId) > 0.0f) {
            money = RoundF(MoneyOf(mModelId));
        }
    }
    if (mZone->PlayerAverage() >= 0x400) {
        // A 0x19-byte result for each player.
        mpsStream* out;
        u8 buffer[SCreatureList::MAX * 0x19];
        MsgWriter writer(buffer, SCreatureList::MAX * 0x19);
        for (u32 i = 0; i < count; i++) {
            SCreature* p = mZone->Find(ids[i]);
            int m = 0;
            if (p->mType == 0x8011) {
                m = money;
            }
            if (mZone->PlayerAverage() - 0x400 >= 0x34) {
                PhenomenonAddExpMoney add(exp, m);
                PhenomenonResult result;
                result.mFlags = 0;
                result.mDamageResult = 0;
                p->Receive(&add, &result, this);
                result.Write(&writer);
            }
        }
        mZone->Touch();
        out = (mpsStream*)gSManualMsgSender.Begin(0x26E);
        out->WriteS16(mId);
        out->WriteU32(writer.Size());
        out->WriteData(writer.Begin(), writer.Size());
        gSManualMsgSender.Send();
    }
}

void MonsterUnveil(SMonster* m, s16 n) {
    m->mCopyClass = (n - 1) * 3 + 1;
}

extern "C" s16 MonsterCopyClass(SMonster* m) {
    if (BrainKind(m) != 6) {
        return 0;
    }
    if (m->mFlags23 & 0x40) {
        return 0;
    }
    return m->mCopyClass;
}

void SMonster::NopC7B58() {
}

void SMonster::NopC7B5C() {
}

#pragma push
#pragma optimization_level 0
bool SMonster::CanBeVeiled() {
    if (!(mFlags23 & 0x40)) {
        return true;
    }
    return false;
}
#pragma pop

int BrainKind(void* brain) {
    return MonsterBrain(Stats(((SMonster*)brain)->mModelId));
}

SMonster* CreatureCallC7BAC(CCreature* c) {
    if (!(((SCreature*)c)->mType & 0x20)) {
        HANG();
    }
    return (SMonster*)c;
}


void SMonster::VF8() {
    TickGround();
}

bool SMonster::V64(Creature* other_) {
    SCreature* other = (SCreature*)other_;
    return Fights(other);
}
