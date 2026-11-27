// SPlayer (alone SPlayer, server SPlayer_2): the host side of a player
// creature. It holds its name, the techniques it knows (and the ones the
// players holding its hands lend it), its bag, its followers (two rings of
// four) and leader, and its turn wait; it announces itself with message
// 0x17E. Placeholder names.
// NONMATCHING: draft (in progress).
#include "types.h"
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Condition.h"
#include "game/SItem.h"
#include "game/Camera.h"
#include "game/ManualMsgSender.h"
#include "game/main/mpsStream.h"

#ifdef MODULE_SERVER
#define PLAYER_GRANTS 0x13
#else
#define PLAYER_GRANTS 0x13
#endif

#ifdef MODULE_SERVER
#define SameTeam fn_4_E3A70
#else
#define SameTeam fn_2_1D6DC
#endif

extern "C" {
u8 SameTeam(SCreature* a, SCreature* b);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
void* memcpy(void* dst, const void* src, u32 n);
void fn_8001B72C(char* dst, const char* src, int size); // a bounded copy (main.dol)
void qsort(void* base, u32 count, u32 size, int (*cmp)(const void*, const void*));
int fn_2_C9CD0(SPlayer* p);                 // its slot in the zone (placeholder)
void fn_2_22838(void* list);                // clears a technique list
void fn_2_2255C(void* list, int n, const u8* ids); // sets it
u8 fn_2_BBE74();
Vec3* fn_80008E84(Vec3* out, const Vec2* pos);
int fn_2_476BC(int id); // the equipment stats (CMyPlayer_2.cpp)
int fn_2_47714(int id);
int fn_2_4776C(int id);
int fn_2_477C4(int id);
int fn_2_4781C(int id);
int fn_2_47874(int id);
int fn_2_478C8(int id);
int fn_2_4791C(int id);
void fn_2_BC208(SPlayer* p);
void fn_2_B98EC(SPlayer* p);
void fn_2_B993C(SPlayer* p);
void fn_2_B9EAC(SPlayer* p);
void fn_2_BA184(SPlayer* p);
void fn_2_B86F8(SPlayer* p);
}
void HostBD28(void* p, u16 a);
u8 WorldQuery1();
u8 WorldQuery2();
SItem* PlayerEquipped(SAccountPlayer* player, int slot);
void PlayerCallBBFA0(SAccountPlayer* player, int a);
SCreature* ResolveFirst(SCreature* c);
u8 FieldBlocked(CameraField* field, Vec3* at, s16* cells, int flags, f32 radius);
extern s8 lbl_804D6DA4;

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

// A walk along a hand-holding chain (as AppearanceCCreature.cpp has it).
struct SlotA {
    void Set(void* p);
    SCreature* Get();
    void* mPtr;
};
struct CreatureRef {
    void Refresh();
    SCreature* mCreature;
};

// The facing, copied as a word.
struct Facing {
    f32 v;
};

// Seven flags packed into a byte, in order.
struct PackedFlags7 {
    PackedFlags7() {
        mBits[0] = 0;
        mCount = 0;
    }
    void Clear() {
        mBits[0] = 0;
        mCount = 0;
    }
    void Push(bool on) {
        if ((u32)mCount >= 7) {
            HANG();
        }
        if (on) {
            mBits[mCount / 8] |= 1 << (mCount % 8);
        } else {
            mBits[mCount / 8] &= ~(1 << (mCount % 8));
        }
        mCount++;
    }
    u8 mBits[1];
    s8 mCount;
};

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

// A walk over both follower rings (8 slots).
struct RingPairIter {
    RingPairIter(SCreatureRing4* a, SCreatureRing4* b);
    SCreature* Get();
    void Next();
    u8 m0;
    int mIndex;
    SCreatureRing4* mRings;
};

f32 CreatureDistance(CCreature* a, CCreature* b);

// Its followers sorted by agility, fastest first.
struct SortedFollowers {
    SortedFollowers(SPlayer* p);
    SCreature** mCur;
    int mIndex;
    SCreatureRing4 mRing;
};

static int CompareAgility(const void* a, const void* b);

SortedFollowers::SortedFollowers(SPlayer* p) {
    mRing.mHead = 0;
    mRing.mCount = 0;
    mRing = p->mFollowers;
    qsort(&mRing.mItems[mRing.mHead], mRing.mCount, 4, CompareAgility);
    mCur = mRing.mItems;
    mIndex = 0;
}

static int CompareAgility(const void* a, const void* b) {
    CCreature* x = *(CCreature**)b;
    CCreature* y = *(CCreature**)a;
    if ((u8)y->GetAgility() > (u8)x->GetAgility()) {
        return -1;
    }
    return (u8)y->GetAgility() < (u8)x->GetAgility();
}

SPlayer::SPlayer(int type, int a, const char* name) : SCreature(type, a) {
    f32 unused;
    *(int*)m490 = 0;
    m4C4 = 0;
    m4CC = 0;
    m4D0 = 0;
    m4D4 = 0;
    for (int i = 0; i < 3; i++) {
        m4D8[i] = 0;
    }
    m4E0 = 0;
    mFollowers.mHead = 0;
    mFollowers.mCount = 0;
    mFollowers2.mHead = 0;
    mFollowers2.mCount = 0;
    mBinders.mCount = 0;
    m5B4[0] = 0;
    *(u16*)&m5B4[2] = 0;
    m4C8 = new SBackpack(this);
    if (!m4C8) {
        HANG();
    }
    mPlayerIndex = fn_2_C9CD0(this);
    fn_8001B72C(mName, name, 0xD);
    m4EC = 0;
    mLeader = 0;
    SetAction(0);
    SetAliveState(0);
    if (a == 0x1D) {
        mResistFlags |= 0x40;
    }
    mHandsReady = 0;
    mWaitingTurn = 0;
    m4F0.x = VEC3_ZERO.x;
    m4F0.y = VEC3_ZERO.y;
    m4F8 = unused;
    m4FC = 0;
    m59C = 0;
    m59E = 0xFFFF;
    mIdleTime = 0;
    m5A4 = 0;
    m5A8 = 0;
    mTurnFlag = 0;
    m5B0 = 0;
    m48D = 0;
    HostBD28(m5B4, 0);
}

SPlayer::~SPlayer() {
    if (mZone) {
        OnEscaped();
    }
    if (mFollowers.mCount > 0) {
        fn_2_B98EC(this);
    } else if (mLeader) {
        fn_2_B993C(this);
    }
    fn_2_B9EAC(this);
    if (m4C8) {
        delete m4C8;
        m4C8 = 0;
    }
}

static void SendPlayer(s16 id, const Vec2* pos, const f32* facing, s16 kind, u32 look, u8 m44, s8 m161, s8 m162,
                       f32 m58, f32 m5C, u8 noWarp, s16 hp, s16 power, u8 m14, u32 exp, const char* name,
                       const u16* items, u32 charge, const u8* look4, u32 mask, u8 m40, s16 m24, u8 m160, s8 m20,
                       u8 m48, u8 flags);

// Tells the clients about it (0x17E; with a leader, 0x1FD; its team, 0x1F4).
void SPlayer::V90(int noWarp) {
    SPlayer* p = this;
    u32 look = 0;
    memcpy(&look, &p->unk21, 3);
    u16 items[3];
    for (int i = 0; i < 3; i++) {
        SItem* item = PlayerEquipped((SAccountPlayer*)p, i);
        if (item) {
            items[i] = item->mId;
        } else {
            items[i] = 0;
        }
    }
    u8 look4[4];
    p->V154(look4);
    PackedFlags7 flags;
    flags.Clear();
    flags.Push(p->m4EC == 0);
    flags.Push(p->mType == 0x8014);
    flags.Push(p->mHandsReady != 0);
    flags.Push(p->unk4A != 0);
    flags.Push(p->m165 != 0);
    flags.Push(ActionId(p) == 3);
    flags.Push(p->mActive49 != 0);
    SendPlayer(p->mId, &p->mPos, &p->mFacing, p->unk2, look, p->m44, p->m161, p->m162, p->m58, p->m5C, noWarp,
               p->mHp, p->mPower, p->unk14, p->mExp, p->GetName(), items, *p->GetCharge(), look4,
               p->mParams.GetMask(), p->mState40, p->m24, p->m160, p->mSkill20, p->mFlags48, flags.mBits[0]);
    if (lbl_804D6DA4 && p->mType == 0x8011 && p->mLeader) {
        u16 id = p->mId;
        if (BeginHostMsg(0x1FD)) {
            HostWriteS16(id);
            HostWriteS8(1);
            EndHostMsg();
        }
    }
    if (WorldQuery1()) {
        s8 team = p->mTeam4C;
        u16 id = p->mId;
        if (BeginHostMsg(0x1F4)) {
            HostWriteS16(id);
            HostWriteS8(team);
            EndHostMsg();
        }
    }
    fn_2_BC208(p);
}

static void SendPlayer(s16 id, const Vec2* pos, const f32* facing, s16 kind, u32 look, u8 m44, s8 m161, s8 m162,
                       f32 m58, f32 m5C, u8 noWarp, s16 hp, s16 power, u8 m14, u32 exp, const char* name,
                       const u16* items, u32 charge, const u8* look4, u32 mask, u8 m40, s16 m24, u8 m160, s8 m20,
                       u8 m48, u8 flags) {
    if (BeginHostMsg(0x17E)) {
        HostWriteS16(id);
        HostWriteFloat(pos->x);
        HostWriteFloat(pos->y);
        HostWriteFloat(*facing);
        HostWriteS16(kind);
        HostWriteU32(look);
        HostWriteU8(m44);
        HostWriteS8(m161);
        HostWriteS8(m162);
        HostWriteFloat(m58);
        HostWriteFloat(m5C);
        HostWriteU8(noWarp);
        HostWriteS16(hp);
        HostWriteS16(power);
        HostWriteU8(m14);
        HostWriteU32(exp);
        HostWriteData((void*)name, 0xD);
        HostWriteData((void*)items, 6);
        HostWriteU32(charge);
        HostWriteData((void*)look4, 4);
        HostWriteU32(mask);
        HostWriteU8(m40);
        HostWriteS16(m24);
        HostWriteU8(m160);
        HostWriteS8(m20);
        HostWriteU8(m48);
        HostWriteU8(flags);
        EndHostMsg();
    }
}

int* SPlayer::GetCharge() {
    return &m4E0;
}

const char* SPlayer::GetName() {
    return mName;
}

// A hands request ends (0x210; while escaped, 0x268).
void PlayerStop(SCreature* c, int result) {
    SPlayer* p = (SPlayer*)c;
    if (p->mHandsReady) {
        if (ActionId(p) == 0xA) {
            *(int*)((u8*)p->mActionStates.Cur() + 4) = result;
        } else {
            p->mZone->Touch();
            u16 id = p->mId;
            if (BeginHostMsg(0x210)) {
                HostWriteS16(id);
                HostWriteU8(result);
                EndHostMsg();
            }
        }
        p->mHandsReady = 0;
        if (ActionId(p) == 0xC) {
            HostSendEscaped(p);
            u16 id = p->mId;
            if (BeginHostMsg(0x268)) {
                HostWriteS16(id);
                EndHostMsg();
            }
        }
        if (ActionId(p) == 0xC || ActionId(p) == 0xA) {
            p->Escape();
        }
    }
}

// Lets go of the hands it holds: the fallen in the chain are named (0x1DA),
// or the chain is rejoined in place (0x1D9).
extern "C" void fn_2_B3938(SCreature* c) {
    if (c->V74()) {
        HANG();
    }
    if (!c->V78()) {
        return;
    }
    if (c->CanGuard()) {
        return;
    }
    SCreature* chain[0x12];
    u16 fallen[0x30];
    u32 count = 0;
    u32 nFallen = 0;
    SlotA first;
    first.Set(c);
    CreatureRef it = *(CreatureRef*)&first;
    while (it.mCreature) {
        SCreature* m = ((SlotA*)&it)->Get();
        if (!m->V150()) {
            fallen[nFallen++] = m->mId;
        } else if (m->mHp <= 0) {
            fallen[nFallen++] = m->mId;
        }
        chain[count++] = m;
        it.Refresh();
    }
    if (nFallen) {
        c->mZone->Touch();
        u16 id = c->mId;
        if (BeginHostMsg(0x1DA)) {
            HostWriteS16(id);
            HostWriteU32(nFallen);
            HostWriteData(fallen, nFallen * 2);
            EndHostMsg();
        }
        return;
    }
    u32 last = count - 1;
    for (u32 i = 0; i < last; i++) {
        chain[i]->Leave(1, 0, 0);
    }
    for (; last; last--) {
        chain[last]->ConnectHands(chain[last - 1], 1.0f, 1, 1);
    }
    c->mZone->Touch();
    mpsStream* out = (mpsStream*)gSManualMsgSender.Begin(0x1D9);
    out->WriteS16(c->mId);
    out->WriteU32(count);
    for (u32 i = 0; i < count; i++) {
        out->WriteVec2(&chain[i]->mPos.x);
        out->WriteF32(&chain[i]->mFacing);
    }
    gSManualMsgSender.Send();
    chain[count - 1]->TellLeader(1);
}

// Each technique a kind lends to the players holding its hands.
struct GrantedTechnique {
    int mSlot; // 0x9D-0xAF
    int mTechnique;
};
static GrantedTechnique sGranted[32][2] = {
    {{0, 0}, {0, 0}},       {{157, 12}, {0, 0}},    {{158, 43}, {159, 49}}, {{160, 52}, {0, 0}},
    {{161, 6}, {162, 11}},  {{163, 18}, {0, 0}},    {{164, 27}, {0, 0}},    {{0, 0}, {0, 0}},
    {{165, 65}, {166, 67}}, {{167, 38}, {0, 0}},    {{168, 25}, {169, 26}}, {{170, 42}, {0, 0}},
    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},
    {{175, 41}, {162, 11}}, {{175, 41}, {162, 11}}, {{170, 42}, {0, 0}},    {{168, 25}, {169, 26}},
    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{165, 65}, {166, 67}}, {{171, 27}, {0, 0}},
    {{173, 30}, {0, 0}},    {{172, 27}, {0, 0}},    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},
    {{160, 52}, {0, 0}},    {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},       {{0, 0}, {0, 0}},
};

static inline int FindTechnique(SPlayer* p, u8 id) {
    int n = *(int*)(p->m490 + 0x30);
    for (int i = 0; i < n; i++) {
        if (id == p->m490[i]) {
            return i;
        }
    }
    return -1;
}

// Works out the chain's shared resistances and the techniques its players
// lend each other, and tells each member (0x211).
void TellPlayer(SCreature* c, int cause) {
    if (c != ResolveFirst(c)) {
        HANG();
    }
    u32 lead = 0;
    u32 all = 0;
    u32 kept = 0;
    for (SCreature* m = c; m; m = m->GetLinked(1)) {
        if (m->mActive49) {
            continue;
        }
        switch (m->unk2) {
        case 0x1:
            kept |= (m->mResistFlags & 0x3F) << 7;
            break;
        case 0x14:
            lead |= 0x4000;
            break;
        case 0x1D:
            all |= 0x40000;
            break;
        case 0x16:
            all |= 0x10000;
            break;
        case 0x1F0:
            all |= 0x10000;
            break;
        case 0x1F1:
            all |= 0x1000;
            break;
        case 0x1F2:
            all |= 0x20000;
            break;
        }
    }
    s8 granted[PLAYER_GRANTS];
    for (int i = 0; i < PLAYER_GRANTS; i++) {
        granted[i] = 0;
    }
    int n = 0;
    for (SCreature* m = c->GetLinked(1); m; m = m->GetLinked(1)) {
        if (!m->mActive49 && (m->mType & 0x10)) {
            for (int j = 0; j < 2; j++) {
                GrantedTechnique* g = &sGranted[m->unk2 - 1][j];
                int slot = g->mSlot;
                if (slot) {
                    int tech = g->mTechnique;
                    if (FindTechnique((SPlayer*)c, tech) < 0) {
                        if (FindTechnique(WorldKeyB(m), tech) >= 0) {
                            granted[slot - 0x9D] = 1;
                        } else if (m->unk2 == 0x11 && j == 0) {
                            granted[slot - 0x9D] = 1;
                        }
                    }
                }
            }
        }
    }
    u8 ids[PLAYER_GRANTS];
    for (int i = 0; i < PLAYER_GRANTS; i++) {
        if (granted[i]) {
            ids[n++] = i + 0x9D;
        }
    }
    if (n > PLAYER_GRANTS) {
        HANG();
    }
    for (SCreature* m = c; m; m = m->GetLinked(1)) {
        SPlayer* p = (m->mType & 0x10) ? (SPlayer*)m : 0;
        if (p) {
            fn_2_22838(p->m490);
            if (c == p) {
                fn_2_2255C(p->m490, n, ids);
            }
            u32 flags = all;
            if (m == c) {
                flags = all | lead;
            }
            if (!p->mActive49) {
                u32 r = p->mResistFlags;
                flags = flags | (((r << 7) & 0x1F80) ^ kept) | (r & 0x7F);
            } else {
                flags = p->mResistFlags & 0x7F;
            }
            p->mResistFlags = flags;
            if (c == p) {
                HostSendEscaped(p);
                u16 id = p->mId;
                if (BeginHostMsg(0x211)) {
                    HostWriteS16(id);
                    HostWriteU32(flags);
                    HostWriteU32(n);
                    HostWriteData(ids, n);
                    HostWriteS8(cause);
                    EndHostMsg();
                }
            } else {
                HostSendEscaped(p);
                u16 id = p->mId;
                if (BeginHostMsg(0x211)) {
                    HostWriteS16(id);
                    HostWriteU32(flags);
                    HostWriteU32(0);
                    HostWriteData(granted, 0);
                    HostWriteS8(cause);
                    EndHostMsg();
                }
            }
        }
    }
}

void SPlayer::V98() {
    while (true) {
    }
}

void SPlayer::OnKilled(s16 power) {
    mWaitingTurn = 0;
    SCreature::OnKilled(power);
}

void SPlayer::OnHpZero() {
    if (fn_2_BBE74() && WorldQuery2()) {
        PlayerCallBBFA0((SAccountPlayer*)this, 0);
    }
    OnEscaped();
    Halt(1, 0);
    SCreature::OnHpZero();
}

void SPlayer::Escape() {
    if (ActionId(this) != 1) {
        SetAction(new (this) StateSCreatureNormal);
    }
}

void SPlayer::UpdateMove() {
    u8 moved = 0;
    if (!m4EC || ActionId(this) == 2) {
        SCreature::UpdateMove();
        moved = 1;
    }
    if (!moved) {
        ShiftTrail();
    }
}

void SPlayer::VF8() {
    TickGround();
    if (mFollowers.mCount > 0) {
        fn_2_BA184(this);
    }
    if (V70()) {
        fn_2_B86F8(this);
    }
}

u8 SPlayer::V58(void* area, const Vec2* to) {
    f32 radius = Base()->mRadius;
    if (((Camera*)area)->GetField() && V5C()) {
        Vec3 at;
        fn_80008E84(&at, to);
        if (!FieldBlocked(((Camera*)area)->GetField(), &at, Base()->mCells, 0x20, radius)) {
            return 0;
        }
    }
    return 1;
}

// The group (its hands' chain, or it and its followers) walks after its head.
void SPlayer::MoveGroup() {
    u8 linked = 0;
    if (V74() || V78()) {
        linked = 1;
    }
    if (linked) {
        SCreature* group[0x12];
        int n = GetGroup(group);
        if (group[0] == this) {
            SCreature* ahead = group[n - 1];
            for (int i = 0; i < n; i++) {
                SPlayer* p = (group[i]->mType & 0x10) ? (SPlayer*)group[i] : 0;
                if (p) {
                    ahead = p->MoveFollowers(ahead);
                }
            }
        }
    } else if (mFollowers.mCount > 0) {
        MoveFollowers(this);
    }
}

SCreature* SPlayer::MoveFollowers(SCreature* ahead) {
    u8 still = 1;
    int n = CollectFollowers();
    for (int i = 0; i < n; i++) {
        m534[i]->RedirectMove(i, (int)ahead);
        if (m534[i]->mActionPending) {
            still = 0;
        }
        ahead = m534[i];
    }
    if (still) {
        m554 = 1;
    }
    return ahead;
}

// The followers that can walk after it, nearest first (m534).
int SPlayer::CollectFollowers() {
    RingPairIter it = RingPairIter(&mFollowers, &mFollowers2);
    int n = 0;
    SCreature* found[8];
    while (it.mIndex < 8) {
        SCreature* c = it.Get();
        bool ok = !c->V4C()->IsActionBlocked();
        if (ok) {
            ok = c->mHp > 0;
        }
        if (ok) {
            ok = !c->CanGuard();
        }
        if (ok) {
            ok = !((c->mType & 0x20) && c->V70());
        }
        if (ok) {
            ok = !(c->V74() || c->V78());
        }
        if (ok) {
            ok = !(c->mFlags23 & 8);
        }
        if (ok) {
            ok = c->mNoWarp <= 0;
        }
        if (ok) {
            ActionStateSCreature* state = c->mActionStates.Cur();
            ok = !(state && state->V18());
        }
        if (ok) {
            ok = !(c->unk2 == 0x10E || c->unk2 == 0x10F);
        }
        if (ok) {
            found[n++] = c;
        }
        it.Next();
    }
    if (n == 0) {
        for (int i = 0; i < 8; i++) {
            m534[i] = 0;
        }
        return 0;
    }
    if (m554 == 1) {
        for (int i = 0; i < 8; i++) {
            m534[i] = 0;
        }
        m554 = 2;
    }
    int changed = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (found[i] == m534[j]) {
                changed--;
                break;
            }
        }
    }
    if (changed) {
        for (int i = 0; i < n; i++) {
            m534[i] = found[i];
        }
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                f32 d = CreatureDistance(m534[j]->Base(), Base());
                if (CreatureDistance(m534[i]->Base(), Base()) > d) {
                    SCreature* t = m534[i];
                    m534[i] = m534[j];
                    m534[j] = t;
                }
            }
        }
    }
    return n;
}

void SPlayer::ResetFollowers() {
    m554 = 0;
}

void SPlayer::TouchFollowers() {
    if (m554 == 0) {
        m554 = 1;
    }
}

void SAccountPlayer::Equip(SItem* item, int notify) {
    if (!item) {
        HANG();
    }
    int slot = ItemSubtype(item->mId);
    if (!(item->mState & 1)) {
        SItem* old = PlayerEquipped(this, slot);
        if (old) {
            ((SEquipment*)old)->OnEquip(this, 0, notify != 0);
        }
        ((SEquipment*)item)->OnEquip(this, 1, notify != 0);
        if (notify) {
            mZone->Touch();
            u16 kind = item->mId;
            u16 iid = item->mNetId;
            u16 id = mId;
            if (BeginHostMsg(0x20B)) {
                HostWriteS16(id);
                HostWriteS16(iid);
                HostWriteS16(kind);
                HostWriteS8(1);
                HostWriteS8(notify == 2);
                EndHostMsg();
            }
        }
    }
}

void SAccountPlayer::Unequip(SItem* item, int notify) {
    if (item->mState & 1) {
        ((SEquipment*)item)->OnEquip(this, 0, notify != 0);
        if (notify) {
            SZone* zone = mZone;
            if (zone) {
                zone->Touch();
                u16 kind = item->mId;
                u16 iid = item->mNetId;
                u16 id = mId;
                if (BeginHostMsg(0x20B)) {
                    HostWriteS16(id);
                    HostWriteS16(iid);
                    HostWriteS16(kind);
                    HostWriteS8(0);
                    HostWriteS8(notify == 2);
                    EndHostMsg();
                }
            }
        }
    }
}

int SPlayer::GetHitBonus() {
    return SumEquipped(fn_2_476BC);
}

int SPlayer::GetEvadeBonus() {
    return SumEquipped(fn_2_47714);
}

int SPlayer::V24() {
    return SumEquipped(fn_2_4776C);
}

int SPlayer::V28() {
    return SumEquipped(fn_2_477C4);
}

int SPlayer::V2C() {
    return SumEquipped(fn_2_4781C);
}

int SPlayer::V30() {
    return SumEquipped(fn_2_47874);
}

int SPlayer::V34() {
    return SumEquipped(fn_2_478C8);
}

int SPlayer::V38() {
    return SumEquipped(fn_2_4791C);
}

int SPlayer::SumEquipped(int (*stat)(int id)) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        SItem* item = PlayerEquipped((SAccountPlayer*)this, i);
        if (item) {
            sum += stat(item->mId);
        }
    }
    return sum;
}

void SPlayer::V154(u8* out) {
    for (int i = 0; i < 4; i++) {
        out[i] = 0xFF;
    }
}

void SPlayer::V158(const u8* look) {
}

void* SPlayer::V10C() {
    if (mFlags48 == 0 && mHp > 0 && !V74() && m3C == 0 && mNoWarp <= 0 && ActionId(this) != 2 && ActionId(this) != 9) {
        return (void*)(V114() != 8);
    }
    return 0;
}

extern "C" u8 fn_2_B5118(SCreature* player, SCreature* monster);

// Whether it can bind the monster.
int SPlayer::V110(SCreature* other) {
    if (!(other->mType & 0x20)) {
        HANG();
    }
    if (!V10C() || !other->V10C()) {
        return 0;
    }
    if (fn_2_B5118(this, other)) {
        return 0;
    }
    return !SameTeam(this, other);
}

// The monsters binding it from near.
u8 SPlayer::V114() {
    u8 count = 0;
    for (BindCursor it(&mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (entry.mKind == 1) {
            count++;
        }
    }
    return count;
}

static u8 HasBinderKind(SPlayer* player, int mask);

u8 SPlayer::CanGuard() {
    return HasBinderKind(this, 1);
}

static u8 HasBinderKind(SPlayer* player, int mask) {
    for (BindCursor it(&player->mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (mask & entry.mKind) {
            return 1;
        }
    }
    return 0;
}

// The monsters binding it by any of the kinds in flags.
SCreatureList SPlayer::GetWatchers(int flags) {
    SCreatureList list;
    list.mCount = 0;
    for (BindCursor it(&mBinders); !it.IsEnd(); ++it) {
        BindEntry entry = *it;
        if (!mZone->Find(entry.mId)) {
            HANG();
        }
        BindEntry e = *it;
        if (flags & e.mKind) {
            BindEntry binder = *it;
            list.mItems[list.mCount++] = mZone->Find(binder.mId);
            if (list.mCount > SCreatureList::MAX) {
                HANG();
            }
        }
    }
    return list;
}

extern "C" u8 fn_2_B5118(SCreature* player, SCreature* monster) {
    BindEntry key = {0, 1};
    key.mId = monster->mId;
    return FindBinder(((SPlayer*)player)->mBinders, key) >= 0;
}

u8 SameSide(CCreature* a, CCreature* b);
extern "C" {
void fn_2_B7A34(SPlayer* p, SCreature* monster, int cause); // stops pre-binding it
void fn_2_B7CA0(SPlayer* p);
void fn_2_A01CC(int a);
void fn_2_B7F08(SPlayer* p, int cause);
u8 fn_2_B53A8(SPlayer* p, SMonster* monster, int cause, u8 notify);
}
void GiftPrepare(SCreature* owner);

void SPlayer::Bind(SCreature* monster) {
    if (!monster) {
        HANG();
    }
    if (!SameSide(Base(), monster->Base())) {
        HANG();
    }
    if (!V110(monster)) {
        HANG();
    }
    if (fn_2_B5118(this, monster)) {
        return;
    }
    if (V130(monster)) {
        fn_2_B7A34(this, monster, 4);
    }
    if (mBinders.mCount == 8) {
        if (V114() >= 8) {
            HANG();
        }
        fn_2_B7CA0(this);
    }
    BindEntry key = {0, 1};
    key.mId = monster->mId;
    if (AddBinder(mBinders, key)) {
        ((SMonster*)monster)->TakeTurn(this);
        OnBound(monster);
    }
}

// A monster binds it: its battle starts (0x260), waiting for its turn
// when the turn wait is over.
void SPlayer::OnBound(SCreature* monster) {
    if (!monster) {
        HANG();
    }
    if (GetStatus()->mState == 0x10) {
        GiftPrepare(this);
    }
    SlotA first;
    first.Set(this);
    CreatureRef it = *(CreatureRef*)&first;
    while (it.mCreature) {
        ((SlotA*)&it)->Get()->mActionPending = 0;
        it.Refresh();
    }
    if ((u8)V114() == 1) {
        SetSlot(6, 0);
        if (m165) {
            EndActing(true);
        }
        if (!lbl_804D6DA4 && mType == 0x8011 && monster->unk2 == 0x68) {
            fn_2_A01CC(0);
        }
        PlayerStop(this, 0);
        if (ActionId(this) == 3) {
            SetAction(new (this) StateSCreatureNormal);
        }
        s8 waiting = 0;
        if (IsTurnWaitDone()) {
            ActionStateSCreature* state = mActionStates.Cur();
            if (!(state ? state->V18() : 0) && ActionId(this) != 0xB) {
                SetAction(new (this) StateSPlayerWaitTurn);
                waiting = 1;
            }
        }
        HostSendEscaped(this);
        u16 id = mId;
        if (BeginHostMsg(0x260)) {
            HostWriteS16(id);
            HostWriteS8(waiting);
            EndHostMsg();
        }
        if (!V4C()->IsActionBlocked()) {
            ActionStateSCreature* state = mActionStates.Cur();
            if (!(state ? state->V18() : 0)) {
                m59E = monster->mId;
                if (monster) {
                    bool moved = 0;
                    if (mPos.x != monster->mPos.x || mPos.y != monster->mPos.y) {
                        moved = 1;
                    }
                    if (moved) {
                        f32 angle;
                        fn_800087E0(&angle, &mPos, &monster->mPos);
                        if (!(mFlags23 & 0x10)) {
                            mFacing = angle;
                        }
                    }
                }
                m5A0 = 1;
                return;
            }
        }
        m5A0 = 0;
    }
}

// A monster stops binding it (0x208).
extern "C" u8 fn_2_B53A8(SPlayer* p, SMonster* monster, int cause, u8 notify) {
    if (!monster) {
        HANG();
    }
    BindEntry key = {0, 1};
    key.mId = monster->mId;
    BindIter it = FindIter(&p->mBinders, key);
    if (it.IsEnd()) {
        return 0;
    }
    if (it.mIndex >= it.mList->mCount) {
        HANG();
    }
    p->mBinders.Erase(it.mIndex);
    p->Unbound(monster, cause);
    monster->Leave(p, cause);
    p->mZone->PlayerAverage();
    if (notify) {
        p->mZone->Touch();
        u16 who = monster->mId;
        u16 id = p->mId;
        if (BeginHostMsg(0x208)) {
            HostWriteS16(id);
            HostWriteS16(who);
            EndHostMsg();
        }
    }
    p->mZone->PlayerAverage();
    return 1;
}

void SPlayer::Unbound(SCreature* monster, int cause) {
    if (!monster) {
        HANG();
    }
    if (!CanGuard()) {
        EndBattle(cause);
    }
}

void SPlayer::OnEscaped() {
    V11C(0);
    fn_2_B7F08(this, 6);
}

SMonster* CreatureCallC7BAC(CCreature* c);

// Every monster binding it lets go (0x209).
void SPlayer::V11C(int cause) {
    BindList* list = &mBinders;
    u8 bound = V114() != 0;
    for (int i = 0; i < list->mCount;) {
        BindEntry entry = (*list)[i];
        if (entry.mKind == 1) {
            BindEntry binder = (*list)[i];
            mBinders.Erase(i);
            list = &mBinders;
            SCreature* c = mZone->Find(binder.mId);
            if (!c) {
                HANG();
            }
            CreatureCallC7BAC(c->Base())->Leave(this, cause);
        } else {
            if (i >= list->mCount) {
                HANG();
            }
            i++;
        }
    }
    if (bound) {
        EndBattle(cause);
        mZone->Touch();
        u16 id = mId;
        if (BeginHostMsg(0x209)) {
            HostWriteS16(id);
            EndHostMsg();
        }
    }
}

// Its battle is over.
void SPlayer::EndBattle(int cause) {
    ClearSlot(6);
    if (unk4A) {
        StopGuard(0);
    }
    if (mState40) {
        StopState40(0);
    }
    if (mWaitingTurn) {
        mWaitingTurn = 0;
    }
    if (m5AD) {
        m5AD = 0;
    }
    if (ActionId(this) == 0xB) {
        HostSendEscaped(this);
        u16 id = mId;
        if (BeginHostMsg(0x268)) {
            HostWriteS16(id);
            EndHostMsg();
        }
        Escape();
    }
    if (!m4EC && !HasQueuedAction()) {
        Behave();
    }
    if (ActionId(this) == 1) {
        SAccountPlayer* account = mType == 0x8011 ? (SAccountPlayer*)this : 0;
        if (account) {
            account->ShowGift();
        }
    }
}

SCreature* SPlayer::V120() {
    SCreature* c = mZone->Find(m59E);
    if (c && c->mHp > 0 && fn_2_B5118(this, c)) {
        return c;
    }
    return 0;
}

u8 SPlayer::GetLookKind() {
    return m48D;
}

extern "C" void fn_2_B5D0C(SPlayer* p, u8 kind) {
    if (kind <= 2) {
        p->m48D = kind;
    }
}
